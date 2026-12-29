#include "./LED.h"
#include "./GPIO.h"

void LED_init(void){
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    set_GPIO_on_push_pull_mode(LED_GPIO, LED_PIN);
    set_GPIO_port_volt(LED_GPIO, LED_PIN, 1);
}

void LED_on(void){
    set_GPIO_port_volt(LED_GPIO, LED_PIN, 0);
}

void LED_off(void){
    set_GPIO_port_volt(LED_GPIO, LED_PIN, 1);
}
