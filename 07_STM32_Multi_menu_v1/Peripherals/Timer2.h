#ifndef TIMER2_H
#define TIMER2_H

#include "../Core/stm32f10x.h"

void Timer2_init(void);
void Timer2_start(void);
void Timer2_stop(void);
void Timer2_task(void (*func)(), uint8_t interval_second);


#endif
