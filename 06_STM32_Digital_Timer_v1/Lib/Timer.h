#ifndef TIMER_H
#define TIMER_H

#include "../Core/stm32f10x.h"

extern uint8_t countup_flag;
extern uint8_t countdown_flag;
extern volatile uint32_t countdown;
extern volatile uint32_t countup;
extern volatile uint8_t tick_flag;


void Timer_init(void);
void Timer_start(void);
void Timer_pause(void);
void Timer_reset(void);
void Timer_set_countup(void);
void Timer_set_countdown(uint8_t hour, uint8_t minute, uint8_t second);

#endif
