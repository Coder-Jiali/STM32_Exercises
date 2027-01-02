#ifndef TIMER3_H
#define TIMER3_H

#include "../Core/stm32f10x.h"

void Timer3_init(void);
void Timer3_start(void);
void Timer3_stop(void);
void Timer3_task(void (*func)(), uint8_t interval_second);


#endif
