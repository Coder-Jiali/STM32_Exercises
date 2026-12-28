#ifndef KEY_H
#define KEY_H

#include "../Core/stm32f10x.h"

#define KEY_GPIO GPIOA
#define KEY_START GPIO_IDR_IDR0 			// 数字按键1 
#define KEY_PAUSE GPIO_IDR_IDR1 			// 数字按键2 
#define KEY_RESET GPIO_IDR_IDR2 			// 数字按键3 

extern volatile uint8_t is_start;
extern volatile uint8_t is_pause;
extern volatile uint8_t is_reset;

void Key_init(void);

#endif
