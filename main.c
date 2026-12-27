#include <stdint.h>
#include "ch552.h"
#include "usb_audio.h"

#define AUDIO_DMA_ADDR 64
#define AUDIO_DMA_SIZE 64
#define SYS_CLOCK 24000000UL
#define TIMER_RELOAD (65536UL - SYS_CLOCK / SAMPLE_RATE)
#define TIMER_TRIM 16
#define RING_SIZE (4 * FRAME_SAMPLES)
#define RING_MASK (RING_SIZE - 1)
#define PREFILL (2 * FRAME_SAMPLES)
#define PWM_SILENCE 128
#define PWM_RAMP_STEP 2
#define FIXED_GAIN_Q8 128 /* 128/256 is half amplitude. */

typedef char audio_packet_fits_dma[(PACKET_BYTES <= AUDIO_DMA_SIZE) ? 1 : -1];
typedef char timer_trim_fits_low_byte[
  ((TIMER_RELOAD & 0xff) >= TIMER_TRIM &&
   (TIMER_RELOAD & 0xff) + TIMER_TRIM <= 0xff) ? 1 : -1];
typedef char ring_index_fits[(RING_SIZE < 256 && !(RING_SIZE & RING_MASK)) ? 1 : -1];

enum { PWM_ENABLE = 0x0c, PWM_END_FLAG = 0x10, PWM_END_IE = 0x80 };

enum {
  RX_DATA1 = 0x80, TX_DATA1 = 0x40,
  RX_NO_RESPONSE = 0x04, RX_STALL = 0x0c,
  TX_NAK = 0x02, TX_STALL = 0x03,
  USB_RESET = 0x01, USB_TRANSFER = 0x02,
  TOKEN_OUT = 0x00, TOKEN_IN = 0x20, TOKEN_SETUP = 0x30,
  TOKEN_MASK = 0x3f, TOGGLE_OK = 0x40
};

enum { CONTROL_IDLE, CONTROL_DATA_IN, CONTROL_STATUS_OUT, CONTROL_STATUS_IN };

static volatile __xdata __at (0) uint8_t control_buffer[64];
static volatile __xdata __at (AUDIO_DMA_ADDR) uint8_t audio_buffer[AUDIO_DMA_SIZE];
#ifdef PCM16_NOISE_SHAPING
typedef uint16_t audio_sample;
#else
typedef uint8_t audio_sample;
#endif

typedef struct {
  audio_sample left;
  audio_sample right;
} stereo_frame;

static volatile __xdata stereo_frame samples[RING_SIZE];
static volatile uint8_t read_pos;
static volatile uint8_t write_pos;
static volatile uint8_t left_duty;
static volatile uint8_t right_duty;
static volatile __bit playing;

#ifdef PCM16_NOISE_SHAPING
#define PWM_FRACTION_BITS 9
#define PWM_FRACTION_MASK ((1u << PWM_FRACTION_BITS) - 1)
typedef char noise_shaping_requires_half_gain[(FIXED_GAIN_Q8 == 128) ? 1 : -1];
static uint16_t left_error;
static uint16_t right_error;
#endif

static uint8_t configuration;
static uint8_t alternate;
static uint8_t control_stage;
static uint8_t pending_address;
static const __code uint8_t *reply;
static uint8_t reply_left;
static __bit reply_zlp;

void pwm_isr(void) __interrupt(INT_NO_PWMX) {
  PWM_DATA1 = right_duty;
  PWM_DATA2 = left_duty;
  PWM_CTRL = PWM_ENABLE | PWM_END_FLAG; /* Disarm until the next frame */
}

static uint8_t ramp_to_silence(uint8_t duty) {
  if (duty > PWM_SILENCE + PWM_RAMP_STEP)
    return duty - PWM_RAMP_STEP;
  if (duty < PWM_SILENCE - PWM_RAMP_STEP)
    return duty + PWM_RAMP_STEP;
  return PWM_SILENCE;
}

void timer2_isr(void) __interrupt(INT_NO_TMR2) {
  TF2 = 0;
  if (playing && read_pos != write_pos) {
    uint8_t slot = read_pos & RING_MASK;
#ifdef PCM16_NOISE_SHAPING
    /* Half-scale unsigned PCM: duty = 64 + sample / 512.
       Quantize here so the PWM interrupt only writes the two duty registers. */
    uint16_t left_sample = samples[slot].left;
    uint16_t right_sample = samples[slot].right;
    uint16_t left = (left_sample & PWM_FRACTION_MASK) + left_error;
    uint16_t right = (right_sample & PWM_FRACTION_MASK) + right_error;
    left_error = left & PWM_FRACTION_MASK;
    right_error = right & PWM_FRACTION_MASK;
    left_duty = 64u + (left_sample >> PWM_FRACTION_BITS) +
                (left >> PWM_FRACTION_BITS);
    right_duty = 64u + (right_sample >> PWM_FRACTION_BITS) +
                 (right >> PWM_FRACTION_BITS);
#else
    left_duty = samples[slot].left;
    right_duty = samples[slot].right;
#endif
    ++read_pos;
  } else {
    playing = 0;
#ifdef PCM16_NOISE_SHAPING
    left_error = 0;
    right_error = 0;
#endif
    left_duty = ramp_to_silence(left_duty);
    right_duty = ramp_to_silence(right_duty);
  }
  /* Both PWM channels share the carrier period. */
  if (right_duty != PWM_DATA1 || left_duty != PWM_DATA2)
    PWM_CTRL = PWM_ENABLE | PWM_END_FLAG | PWM_END_IE;
}

static void select_stream(uint8_t setting) {
  alternate = setting;
  UEP4_1_MOD = setting ? 0x80 : 0; /* EP1 RX enable, single 64-byte buffer */
  /* Timer 2 can preempt USB, so reset the shared queue atomically. */
  ET2 = 0;
  read_pos = 0;
  write_pos = 0;
  playing = 0;
  RCAP2L = (uint8_t)TIMER_RELOAD;
  ET2 = 1;
}

#ifndef PCM16_NOISE_SHAPING
static uint8_t attenuate_sample(uint8_t sample) {
  if (sample >= PWM_SILENCE)
    return PWM_SILENCE + (((sample - PWM_SILENCE) * FIXED_GAIN_Q8 + 128u) >> 8);
  return PWM_SILENCE - (((PWM_SILENCE - sample) * FIXED_GAIN_Q8 + 128u) >> 8);
}

#endif

static audio_sample read_pcm_sample(uint8_t offset) {
#ifdef PCM16_NOISE_SHAPING
  uint8_t low = audio_buffer[offset];
  uint8_t high = audio_buffer[offset + 1] ^ 0x80;
  return ((uint16_t)high << 8) | low;
#elif defined(PCM16_COMPARISON)
  return attenuate_sample(audio_buffer[offset + 1] ^ 0x80);
#else
  return attenuate_sample(audio_buffer[offset]);
#endif
}

static void queue_audio(void) {
  uint8_t bytes = USB_RX_LEN;
  uint8_t queued = (uint8_t)(write_pos - read_pos);
  uint8_t count = bytes / FRAME_BYTES;
  uint8_t i;

  if (!alternate || !bytes || (bytes % FRAME_BYTES) || bytes > PACKET_BYTES ||
      count > RING_SIZE - queued)
    return;

  for (i = 0; i < count; ++i) {
    uint8_t slot = write_pos & RING_MASK;
    uint8_t offset = FRAME_BYTES * i;
    samples[slot].left = read_pcm_sample(offset);
    samples[slot].right = read_pcm_sample(offset + SAMPLE_BYTES);
    ++write_pos; /* Publish only once both channels have been stored. */
  }

  queued = (uint8_t)(write_pos - read_pos);
  if (queued >= PREFILL)
    playing = 1;

  /* Trim the free-running timer against the host's packet rate.
     Only the low reload byte changes, so an overflow cannot read a torn value. */
  if (queued > PREFILL + 4)
    RCAP2L = (uint8_t)(TIMER_RELOAD + TIMER_TRIM);
  else if (queued < PREFILL - 4)
    RCAP2L = (uint8_t)(TIMER_RELOAD - TIMER_TRIM);
  else
    RCAP2L = (uint8_t)TIMER_RELOAD;
}

static void queue_reply(void) {
  uint8_t i;
  uint8_t count = reply_left > EP0_SIZE ? EP0_SIZE : reply_left;
  for (i = 0; i < count; ++i)
    control_buffer[i] = *reply++;
  reply_left -= count;
  if (!count)
    reply_zlp = 0;
  UEP0_T_LEN = count;
}

static void descriptor_reply(const __code uint8_t *data, uint8_t size, uint16_t length) {
  reply = data;
  reply_left = length < size ? (uint8_t)length : size;
  reply_zlp = length > size && (size % EP0_SIZE == 0);
  queue_reply();
  control_stage = CONTROL_DATA_IN;
  UEP0_CTRL = RX_DATA1 | TX_DATA1;
}

static void small_reply(uint8_t first, uint8_t size) {
  control_buffer[0] = first;
  control_buffer[1] = 0;
  UEP0_T_LEN = size;
  reply_left = 0;
  reply_zlp = 0;
  control_stage = CONTROL_DATA_IN;
  UEP0_CTRL = RX_DATA1 | TX_DATA1;
}

static void status_reply(void) {
  UEP0_T_LEN = 0;
  control_stage = CONTROL_STATUS_IN;
  UEP0_CTRL = RX_DATA1 | TX_DATA1;
}

static void control_setup(void) {
  uint8_t type, request;
  uint16_t value, index, length;

  if (USB_RX_LEN != 8) {
    UEP0_CTRL = RX_DATA1 | TX_DATA1 | RX_STALL | TX_STALL;
    return;
  }

  type = control_buffer[0];
  request = control_buffer[1];
  value = control_buffer[2] | ((uint16_t)control_buffer[3] << 8);
  index = control_buffer[4] | ((uint16_t)control_buffer[5] << 8);
  length = control_buffer[6] | ((uint16_t)control_buffer[7] << 8);

  control_stage = CONTROL_IDLE;
  pending_address = 0xff;

  if (type == 0x80 && request == 6 && length) { /* GET_DESCRIPTOR */
    if (value == 0x0100 && !index)
      descriptor_reply(device_descriptor, sizeof(device_descriptor), length);
    else if (value == 0x0200 && !index)
      descriptor_reply(config_descriptor, sizeof(config_descriptor), length);
    else if (value == 0x0300 && !index)
      descriptor_reply(language_descriptor, sizeof(language_descriptor), length);
    else if (value == 0x0301 && index == 0x0409)
      descriptor_reply(product_descriptor, sizeof(product_descriptor), length);
  } else if (type == 0 && request == 5 && value < 128 && !index && !length && !configuration) {
    pending_address = (uint8_t)value;
    status_reply();
  } else if (type == 0 && request == 9 && value <= 1 && !index && !length) {
    configuration = (uint8_t)value;
    select_stream(0);
    status_reply();
  } else if (type == 0x80 && request == 8 && !value && !index && length == 1) {
    small_reply(configuration, 1);
  } else if (type == 0x01 && request == 11 && configuration && !length &&
             ((index == 0 && value == 0) || (index == 1 && value <= 1))) {
    if (index == 1)
      select_stream((uint8_t)value);
    status_reply();
  } else if (type == 0x81 && request == 10 && configuration && index <= 1 &&
             !value && length == 1) {
    small_reply(index ? alternate : 0, 1);
  } else if (request == 0 && !value && length == 2 &&
             ((type == 0x80 && !index) ||
              (type == 0x81 && configuration && index <= 1) ||
              (type == 0x82 && (!index || (index == 1 && alternate))))) {
    small_reply(0, 2);
  }

  if (control_stage == CONTROL_IDLE)
    UEP0_CTRL = RX_DATA1 | TX_DATA1 | RX_STALL | TX_STALL;
}

static void control_in(void) {
  if (control_stage == CONTROL_DATA_IN) {
    if (reply_left || reply_zlp) {
      queue_reply();
      UEP0_CTRL ^= TX_DATA1;
    } else {
      control_stage = CONTROL_STATUS_OUT;
      UEP0_CTRL = RX_DATA1 | TX_NAK;
    }
  } else if (control_stage == CONTROL_STATUS_IN) {
    if (pending_address != 0xff)
      USB_DEV_AD = pending_address;
    control_stage = CONTROL_IDLE;
    UEP0_CTRL = TX_NAK;
  }
}

static void reset_usb(void) {
  USB_DEV_AD = 0;
  configuration = 0;
  select_stream(0);
  control_stage = CONTROL_IDLE;
  pending_address = 0xff;
  UEP0_CTRL = TX_NAK;
  UEP0_T_LEN = 0;
  UEP1_CTRL = RX_NO_RESPONSE | TX_NAK;
}

void usb_isr(void) __interrupt(INT_NO_USB) {
  uint8_t status = USB_INT_ST;

  if (UIF_BUS_RST) {
    reset_usb();
    UIF_TRANSFER = 0;
    UIF_BUS_RST = 0;
    return;
  }

  if (UIF_TRANSFER) {
    switch (status & TOKEN_MASK) {
    case TOKEN_SETUP:
      control_setup();
      break;
    case TOKEN_IN:
      control_in();
      break;
    case TOKEN_OUT:
      if ((status & TOGGLE_OK) && !USB_RX_LEN &&
          (control_stage == CONTROL_STATUS_OUT || control_stage == CONTROL_DATA_IN)) {
        control_stage = CONTROL_IDLE;
        UEP0_CTRL = TX_NAK;
      }
      break;
    case TOKEN_OUT | 1:
      queue_audio();
      break;
    }
    UIF_TRANSFER = 0;
  }
}

void main(void) {
  SAFE_MOD = 0x55;
  SAFE_MOD = 0xaa;
  CLOCK_CFG = (CLOCK_CFG & 0xf8) | 0x06; /* 24 MHz from internal oscillator */
  SAFE_MOD = 0;

  PIN_FUNC = (PIN_FUNC & ~0x0c) | 0x80; /* PWM1 on P1.5, PWM2 on P3.4, USB on P3.6/P3.7 */
  P1_MOD_OC &= ~0x20;
  P1_DIR_PU |= 0x20;
  P3_MOD_OC &= ~0x10;
  P3_DIR_PU |= 0x10;
  PWM_CK_SE = 1;
  PWM_DATA1 = PWM_SILENCE;
  PWM_DATA2 = PWM_SILENCE;
  left_duty = PWM_SILENCE;
  right_duty = PWM_SILENCE;
  PWM_CTRL = PWM_ENABLE | PWM_END_FLAG;
  IE_PWMX = 1;
  T2CON = 0;
  T2MOD = 0xc0; /* Timer 2 uses Fsys */
  PT2 = 1;
  IP_EX |= 0x20; /* PWM and Timer 2 can preempt USB packet handling */
  RCAP2 = TIMER_RELOAD;
  T2COUNT = TIMER_RELOAD;
  ET2 = 1;
  TR2 = 1;

  USB_CTRL = 0; /* Device mode, detached during endpoint setup */
  UDEV_CTRL = 0x80; /* Disable the port and pulldowns */
  UEP0_DMA = 0;
  UEP1_DMA = AUDIO_DMA_ADDR;
  UEP2_3_MOD = 0;
  reset_usb();
  USB_INT_FG = 0x1f;
  USB_INT_EN = USB_RESET | USB_TRANSFER;
  IE_USB = 1;
  EA = 1;
  USB_CTRL = 0x29; /* Enable DMA, auto NAK during ISR, and internal D+ pull-up */
  UDEV_CTRL = 0x81; /* Enable the full-speed port */

  for (;;) {
  }
}
