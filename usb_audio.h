#ifndef USB_AUDIO_H
#define USB_AUDIO_H

#ifdef PCM16_COMPARISON
#define SAMPLE_RATE 16000UL
#define SAMPLE_BYTES 2
#define FORMAT_TAG 0x01
#define DEVICE_REVISION 0x03
#else
#define SAMPLE_BYTES 1
#define FORMAT_TAG 0x02
#ifdef PCM8_16K_COMPARISON
#define SAMPLE_RATE 16000UL
#define DEVICE_REVISION 0x04
#else
#define SAMPLE_RATE 32000UL
#define DEVICE_REVISION 0x01
#endif
#endif

#define FRAME_BYTES (2 * SAMPLE_BYTES)
#define FRAME_SAMPLES (SAMPLE_RATE / 1000)
#define PACKET_BYTES (FRAME_SAMPLES * FRAME_BYTES)
#define EP0_SIZE 8

static const __code uint8_t device_descriptor[] = {
  18, 1, 0x10, 0x01, 0, 0, 0, EP0_SIZE,
  0x09, 0x12, 0x01, 0x00, /* 1209:0001, shared ID for private testing only */
  DEVICE_REVISION, 0x01, 0, 1, 0, 1
};

#define CONFIG_LENGTH 100
static const __code uint8_t config_descriptor[] = {
  9, 2, CONFIG_LENGTH, 0, 2, 1, 0, 0x80, 50,
  9, 4, 0, 0, 0, 1, 1, 0, 0,             /* AudioControl */
  9, 0x24, 1, 0x00, 0x01, 30, 0, 1, 1,  /* UAC1 header, AS interface 1 */
  12, 0x24, 2, 1, 0x01, 0x01, 0, 2, 0x03, 0, 0, 0, /* USB streaming input, front left/right */
  9, 0x24, 3, 2, 0x01, 0x03, 0, 1, 0,   /* Speaker output */
  9, 4, 1, 0, 0, 1, 2, 0, 0,             /* AudioStreaming idle */
  9, 4, 1, 1, 1, 1, 2, 0, 0,             /* AudioStreaming active */
  7, 0x24, 1, 1, 1, FORMAT_TAG, 0,      /* Type I PCM/PCM8, terminal 1 */
  11, 0x24, 2, 1, 2, SAMPLE_BYTES, 8 * SAMPLE_BYTES, 1, SAMPLE_RATE & 0xff, SAMPLE_RATE >> 8, 0,
  9, 5, 0x01, 0x0d, PACKET_BYTES, 0, 1, 0, 0, /* Synchronous isochronous OUT */
  7, 0x25, 1, 0, 0, 0, 0                 /* Fixed rate, no endpoint controls */
};
typedef char config_length_check[(sizeof(config_descriptor) == CONFIG_LENGTH) ? 1 : -1];

static const __code uint8_t language_descriptor[] = {4, 3, 0x09, 0x04};
static const __code uint8_t product_descriptor[] = {
  30, 3, 'C',0,'H',0,'5',0,'5',0,'2',0,'P',0,' ',0,
  'P',0,'W',0,'M',0,' ',0,'D',0,'A',0,'C',0
};

#endif
