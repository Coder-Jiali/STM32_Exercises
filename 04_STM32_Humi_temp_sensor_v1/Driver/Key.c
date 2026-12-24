#include "Key.h"
#include "../Core/stm32f10x.h"
#include "./gpio.h"
#include "../Lib/delay.h"
#include "../Driver/DHT11.h"
#include "../Driver/OLED.h"

volatile uint8_t key_flag;

void KEY_init(void){
    // 开启APB2的IOPB的时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    // 开启APB2的AFIO的时钟
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    // 配置IOPB0引脚为上下拉输入模式
    set_GPIO_on_input_mode(GPIOB, 0, 0);

    // 配置AFIO多路选择器，选择PB0导通到EXTI0
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI0_PB;

    // 配置EXTI中断寄存器
    EXTI->IMR |= EXTI_EMR_MR0; // 允许EXTI0的中断请求
    EXTI->RTSR |= EXTI_RTSR_TR0; // 设置为0引脚的电平状态为上升沿时触发中断


    // 配置中断优先级
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(EXTI0_IRQn, 3);
    NVIC_EnableIRQ(EXTI0_IRQn);
}

// 中断服务程序
void EXTI0_IRQHandler(void){
    EXTI->PR |= EXTI_PR_PR0; // 清除中断挂起标志位
    key_flag = 1;
}
