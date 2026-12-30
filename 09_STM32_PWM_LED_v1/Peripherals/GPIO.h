#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include "../Core/stm32f10x.h"

void set_GPIO_on_input_mode(GPIO_TypeDef* GPIO, uint16_t pin, uint16_t pull_state);
void set_GPIO_on_push_pull_mode(GPIO_TypeDef* GPIO, uint16_t pin);
void set_GPIO_on_reuse_function_push_pull_mode(GPIO_TypeDef* GPIO, uint16_t pin);
void set_GPIO_on_analog_input(GPIO_TypeDef* GPIO, uint16_t pin);
void set_GPIO_port_volt(GPIO_TypeDef* GPIO, uint16_t pin, uint8_t volt);
uint8_t get_GPIO_port_volt(GPIO_TypeDef* GPIO, uint16_t pin);
uint8_t wait_GPIO_port_volt_turn_to(GPIO_TypeDef* GPIO, uint16_t pin, uint8_t volt, uint32_t timeout);

#endif
