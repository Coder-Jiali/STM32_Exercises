                                                                                                                                                                                                                                                                          #include "stdio.h"
#include "../Core/stm32f10x.h"
#include "../Peripherals/ADC.h"
#include "../Peripherals/LED.h"
#include "../Utils/delay.h"
                       
#define THRESHOLD 3.25

void init_Peripherals(){
    // 1. 使能AFIO时钟
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    // 2. 禁用JTAG，保留SWD (关键步骤)
    //    此操作将PB3, PB4, PA15从JTAG功能中释放为普通GPIO
    AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_JTAGDISABLE;

    // 3、初始化外设
    ADC1_init();
    ADC1_on();
    LED_init();
}

int main(void) {
    // 初始化外设
    init_Peripherals();

    while(1){
        // 获取光敏电阻电压值
        double volt = ADC1_read();
        // 判断是否到达开灯阈值
        if(volt >= THRESHOLD){
            // 开灯
            LED_on();
        }else{
            // 关灯
            LED_off();
        }
        delay_ms(1000);
    }
}
