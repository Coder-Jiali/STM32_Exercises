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

    // 配置IOPB3引脚为上下拉输入模式
    set_GPIO_on_input_mode(GPIOB, 3, 0);

    // 配置AFIO多路选择器，选择PB3导通到EXTI3
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI3_PB;

    // 配置EXTI中断寄存器
    EXTI->IMR |= EXTI_EMR_MR3; // 允许EXTI3的中断请求
    EXTI->RTSR |= EXTI_RTSR_TR3; // 设置为3引脚的电平状态为上升沿时触发中断


    // 配置中断优先级
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(EXTI3_IRQn, 3);
    NVIC_EnableIRQ(EXTI3_IRQn);
}

// 中断服务程序
void EXTI3_IRQHandler(void){
    EXTI->PR |= EXTI_PR_PR3; // 清除中断挂起标志位
    key_flag = 1;
}
