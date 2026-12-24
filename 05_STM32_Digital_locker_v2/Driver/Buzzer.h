#ifndef BUZZER_H
#define BUZZER_H

#include "../Core/stm32f10x.h"

#define BUZZER_GPIO GPIOA
#define BUZZER_PIN 6 

void Buzzer_init(void);
void Buzzer_on(void);
void Buzzer_on_interval(uint8_t count, uint16_t ms, uint16_t interval);
void Buzzer_off(void);


#endif
