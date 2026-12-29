#ifndef ADC_H
#define ADC_H

#include "../Core/stm32f10x.h"

#define ADC_GPIO GPIOA
#define ADC_INPUT_PIN 6

void ADC1_init(void);
void ADC1_on(void);
double ADC1_read(void);


#endif
