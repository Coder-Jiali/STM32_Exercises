#include "Key.h"
#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"
#include "./GPIO.h"
#include "./Buzzer.h"

volatile uint8_t original_passwords[4];
volatile uint8_t current_passwords[4];
volatile uint8_t original_pwd_pos = 0;
volatile uint8_t current_pwd_pos = 0;
volatile uint8_t confirm_key_flag = 0;
volatile uint8_t is_pwd_set = 0;
volatile uint8_t is_keyboard_actived = 0;

/* ---------- 空循环消抖（不碰 SysTick，不与主循环 delay_ms 冲突） ---------- */
static void key_debounce_loop(void){
    /* 72MHz 下约 1ms（粗略），volatile 防止编译器优化删除 */
    for(volatile uint32_t i = 0; i < 7200; i++){}
}

/* 消抖：循环 20 次空循环 ≈ 20ms，再读电平确认 */
static uint8_t key_debounce_check(uint16_t pin){
    for(uint8_t i = 0; i < 20; i++){
        key_debounce_loop();
    }
    return (get_GPIO_port_volt(KEY_GPIO, pin) == 1);   /* 按下接 VCC，稳定高 */
}

void KEY_init(void){
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    set_GPIO_on_input_mode(KEY_GPIO, 0, 0);
    set_GPIO_on_input_mode(KEY_GPIO, 1, 0);
    set_GPIO_on_input_mode(KEY_GPIO, 2, 0);
    set_GPIO_on_input_mode(KEY_GPIO, 3, 0);
    set_GPIO_on_input_mode(KEY_GPIO, 4, 0);

    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI0_PA;
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI1_PA;
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI2_PA;
    AFIO->EXTICR[0] |= AFIO_EXTICR1_EXTI3_PA;
    AFIO->EXTICR[1] |= AFIO_EXTICR2_EXTI4_PA;

    EXTI->IMR |= EXTI_IMR_MR0;
    EXTI->IMR |= EXTI_IMR_MR1;
    EXTI->IMR |= EXTI_IMR_MR2;
    EXTI->IMR |= EXTI_IMR_MR3;
    EXTI->IMR |= EXTI_IMR_MR4;

    EXTI->RTSR |= EXTI_RTSR_TR0;
    EXTI->RTSR |= EXTI_RTSR_TR1;
    EXTI->RTSR |= EXTI_RTSR_TR2;
    EXTI->RTSR |= EXTI_RTSR_TR3;
    EXTI->RTSR |= EXTI_RTSR_TR4;

    NVIC_SetPriorityGrouping(3);
    NVIC_SetPriority(EXTI0_IRQn, 3);
    NVIC_SetPriority(EXTI1_IRQn, 3);
    NVIC_SetPriority(EXTI2_IRQn, 3);
    NVIC_SetPriority(EXTI3_IRQn, 3);
    NVIC_SetPriority(EXTI4_IRQn, 3);
    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_EnableIRQ(EXTI1_IRQn);
    NVIC_EnableIRQ(EXTI2_IRQn);
    NVIC_EnableIRQ(EXTI3_IRQn);
    NVIC_EnableIRQ(EXTI4_IRQn);
}

void EXTI0_IRQHandler(void){
    EXTI->PR = EXTI_PR_PR0;
    if(!key_debounce_check(0)) return;
    NVIC_ClearPendingIRQ(EXTI0_IRQn);   /* 清抖动期间挂起的 NVIC 挂起位 */
    if(is_keyboard_actived){
        if(is_pwd_set){
            if(current_pwd_pos < PWD_LEN) current_passwords[current_pwd_pos++] = 1;
        }else{
            if(original_pwd_pos < PWD_LEN) original_passwords[original_pwd_pos++] = 1;
        }
    }
}

void EXTI1_IRQHandler(void){
    EXTI->PR = EXTI_PR_PR1;
    if(!key_debounce_check(1)) return;
    NVIC_ClearPendingIRQ(EXTI1_IRQn);
    if(is_keyboard_actived){
        if(is_pwd_set){
            if(current_pwd_pos < PWD_LEN) current_passwords[current_pwd_pos++] = 2;
        }else{
            if(original_pwd_pos < PWD_LEN) original_passwords[original_pwd_pos++] = 2;
        }
    }
}

void EXTI2_IRQHandler(void){
    EXTI->PR = EXTI_PR_PR2;
    if(!key_debounce_check(2)) return;
    NVIC_ClearPendingIRQ(EXTI2_IRQn);
    if(is_keyboard_actived){
        if(is_pwd_set){
            if(current_pwd_pos < PWD_LEN) current_passwords[current_pwd_pos++] = 3;
        }else{
            if(original_pwd_pos < PWD_LEN) original_passwords[original_pwd_pos++] = 3;
        }
    }
}

void EXTI3_IRQHandler(void){
    EXTI->PR = EXTI_PR_PR3;
    if(!key_debounce_check(3)) return;
    NVIC_ClearPendingIRQ(EXTI3_IRQn);
    if(is_keyboard_actived){
        if(is_pwd_set){
            if(current_pwd_pos < PWD_LEN) current_passwords[current_pwd_pos++] = 4;
        }else{
            if(original_pwd_pos < PWD_LEN) original_passwords[original_pwd_pos++] = 4;
        }
    }
}

void EXTI4_IRQHandler(void){
    EXTI->PR = EXTI_PR_PR4;
    if(!key_debounce_check(4)) return;
    Buzzer_on();
    NVIC_ClearPendingIRQ(EXTI4_IRQn);
    confirm_key_flag = 1;
    Buzzer_off();
    
}

uint8_t is_pwds_equal(void){
    for(uint8_t i = 0; i < PWD_LEN; i++){
        if(original_passwords[i] != current_passwords[i]) return 0;
    }
    return 1;
}
