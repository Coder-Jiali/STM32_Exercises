#include "Key.h"
#include "../Core/stm32f10x.h"
#include "../Utils/delay.h"
#include "./GPIO.h"

volatile uint8_t menu_pos = 0;
volatile uint8_t menu_changed_flag = 0;

/* ---------- 空循环消抖（不碰 SysTick，不与主循环 delay_ms 冲突） ---------- */
static void key_debounce_loop(void){
    /* 72MHz 下约 1ms（粗略），volatile 防止编译器优化删除 */
    for(volatile uint32_t i = 0; i < 7200; i++){}
}

static uint8_t key_debounce_check(uint16_t pin){
    for(uint8_t i = 0; i < 20; i++){
        key_debounce_loop();
    }
    return (get_GPIO_port_volt(KEY_GPIO, pin) == 1);   /* 按下接 VCC，稳定高 */
}

void Key_init(void){
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    // GPIO引脚设置为输入模式，开启下拉
    set_GPIO_on_input_mode(KEY_GPIO, KEY_LEFT_PIN, 0);
    set_GPIO_on_input_mode(KEY_GPIO, KEY_RIGHT_PIN, 0);

    // 配置多路复用
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI3_PB;
    AFIO->EXTICR[1] |= AFIO_EXTICR2_EXTI4_PB;

    // 开启中断
    EXTI->IMR |= EXTI_IMR_MR3;
    EXTI->IMR |= EXTI_IMR_MR4;

    // 设置上升沿触发
    EXTI->RTSR |= EXTI_RTSR_TR3;
    EXTI->RTSR |= EXTI_RTSR_TR4;

    // 配置中断优先级
    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(EXTI3_IRQn, 3);
    NVIC_SetPriority(EXTI4_IRQn, 3);
    NVIC_EnableIRQ(EXTI3_IRQn);
    NVIC_EnableIRQ(EXTI4_IRQn);
}

void EXTI3_IRQHandler(void){
    EXTI->PR = EXTI_PR_PR3;
    if(!key_debounce_check(KEY_LEFT_PIN)) return;
    NVIC_ClearPendingIRQ(EXTI3_IRQn);   /* 清抖动期间挂起的 NVIC 挂起位 */

    if(menu_pos > 3){   // 菜单意外溢出，回到首菜单
        menu_pos = 0;
        return;
    }
    if(menu_pos == 0){ // 已经是最开始，直接返回
        return;
    }
    menu_pos--;
    menu_changed_flag = 1; 
}

void EXTI4_IRQHandler(void){
    EXTI->PR = EXTI_PR_PR4;
    if(!key_debounce_check(KEY_RIGHT_PIN)) return;
    NVIC_ClearPendingIRQ(EXTI4_IRQn);

    if(menu_pos > 3){  // 菜单意外溢出，回到尾菜单
        menu_pos = 3;
        return;
    }
    if(menu_pos == 3){
        return;
    }
    menu_pos++;
    menu_changed_flag = 1; 
}


