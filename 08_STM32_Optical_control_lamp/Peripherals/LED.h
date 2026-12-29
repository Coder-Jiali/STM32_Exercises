#ifndef LED_H
#define LED_H

#include "../Core/stm32f10x.h"

#define LED_GPIO GPIOB
#define LED_PIN 3

void LED_init(void);
void LED_on(void);
void LED_off(void);

#endif
