#include "Buzzer.h"
#include "../Core/stm32f10x.h"
#include "./gpio.h"
#include "../Utils/delay.h"

// 初始化蜂鸣器
void Buzzer_init(void){
    // 开启GPIOA时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    // 配置GPIO引脚工作模式
    set_GPIO_on_push_pull_mode(BUZZER_GPIO, BUZZER_PIN);
    // 蜂鸣器关
    set_GPIO_port_volt(BUZZER_GPIO, BUZZER_PIN, 1);
}

// 开启蜂鸣器
void Buzzer_on(void){
    set_GPIO_port_volt(BUZZER_GPIO, BUZZER_PIN, 0);
}

void Buzzer_on_interval(uint8_t count, uint16_t ms, uint16_t interval){
    for(uint8_t i = 0; i < count; i++){
        set_GPIO_port_volt(BUZZER_GPIO, BUZZER_PIN, 0);
        delay_ms(ms);
        set_GPIO_port_volt(BUZZER_GPIO, BUZZER_PIN, 1);
        delay_ms(interval);
    }
    
}

// 关闭蜂鸣器
void Buzzer_off(void){
    set_GPIO_port_volt(BUZZER_GPIO, BUZZER_PIN, 1);
}
