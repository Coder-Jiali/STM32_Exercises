#ifndef TIMER_H
#define TIMER_H

#include "../Core/stm32f10x.h"

extern volatile uint8_t reverse_flag;
extern volatile uint8_t led_pwm;

void Timer4_PWM_init(uint8_t pwm);
void Timer4_PWM_set(uint8_t pwm);
void Timer4_PWM_on(void);
void Timer4_PWM_off(void);

#endif
