#include <stdint.h>
#include "ch552.h"

volatile uint16_t cnt = 0;
uint8_t p = 0;

void timer2_isr(void) __interrupt(INT_NO_TMR2) {
  TF2 = 0;
  cnt++;
}

void timer2_init(uint16_t freq) {
  T2MOD = 0x00;
  RCAP2 = -(6000000/12/freq);
  T2COUNT = -(6000000/12/freq);
  ET2 = 1;
  EA = 1;
  TR2 = 1;
}

void pwm1_init(void) {
  PWM_CTRL = 0;
  PWM_CK_SE = 1;
  PWM_DATA1 = 0;
  PWM_CTRL |= (1 << 2);
}

void main(void) {
  P1_MOD_OC &= ~(1 << 5);
  P1_DIR_PU |= (1 << 5);
  timer2_init(25);
  pwm1_init();

  while (1) {
    if (cnt >= 25) {
      cnt = 0;
      p++;
    }
    if (p & 1) {
      PWM_DATA1 = cnt * 10;
    } else {
      PWM_DATA1 = 250 - cnt * 10;
    }
  }
}
