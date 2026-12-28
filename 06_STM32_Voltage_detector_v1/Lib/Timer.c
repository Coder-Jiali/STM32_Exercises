#include "Timer.h"
#include "../Core/stm32f10x.h"
#include "./Key.h"

uint8_t countup_flag = 0;
uint8_t countdown_flag = 0;
uint32_t original_countdown = 0;
volatile uint32_t countdown = 0;
volatile uint32_t countup = 0;
volatile uint8_t tick_flag = 0;


void Timer_init(){
    // 1. 使能时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    // 2. 配置分频和计数值
    TIM2->CR1 |= TIM_CR1_ARPE; // 开启预加载
    TIM2->PSC = 7199;          // 72MHz / 7200 = 10kHz，周期时长0.1ms
    TIM2->ARR = 999;         // 1000 counts = 100ms

    // 3. 产生更新事件，使配置立即生效
    TIM2->EGR |= TIM_EGR_UG;

    // 4. 清除中断标志
    TIM2->SR &= ~TIM_SR_UIF;

    // 5. 使能中断
    TIM2->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM2_IRQn);
}

void Timer_start(){
    // 开启计数器
    TIM2->CR1 |= TIM_CR1_CEN;
}

void Timer_pause(){
    // 暂停计数器
    TIM2->CR1 &= ~TIM_CR1_CEN;
}

void Timer_reset(){
    // 暂停计数器
    TIM2->CR1 &= ~TIM_CR1_CEN;
    // 硬件寄存器计数值归零
    TIM2->CNT = 0;
    TIM2->EGR |= TIM_EGR_UG;
    // 清除中断标志
    TIM2->SR &= ~TIM_SR_UIF;
    // 计数变量归零
    if(countdown_flag){
        countdown = original_countdown;
    }else{
        countup   = 0;
    }
    tick_flag = 1; // 通知主循环刷新数值
}

void Timer_set_countup(){
    countup_flag = 1;
    countup = 0;
}

void Timer_set_countdown(uint8_t hour, uint8_t minute, uint8_t second){
    countdown_flag = 1;
    original_countdown = ((((hour * 60) + minute) * 60) + second) * 10;
    countdown = original_countdown;
}

void TIM2_IRQHandler(void) {
    if (TIM2->SR & TIM_SR_UIF) {
        TIM2->SR &= ~TIM_SR_UIF; // 清除中断标志
        tick_flag = 1;
        if(is_start){
            if(countup_flag){
                countup++;
            }else{
                if(countdown > 0){
                    countdown--;
                }
            }
        }
    }
}
