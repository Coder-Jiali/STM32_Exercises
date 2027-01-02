#include "Timer2.h"
#include "../Core/stm32f10x.h"
#include "./Key.h"

static volatile uint8_t count = 0;
static uint8_t timer_interval_second;

// 定时器任务函数指针
static void (*task_func)();

void Timer2_init(){
    // 1. 使能时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    // 2. 配置分频和计数值
    TIM2->CR1 |= TIM_CR1_ARPE; // 开启预加载
    TIM2->PSC = 7199;          // 72MHz / 7200 = 10kHz，周期时长0.1ms
    TIM2->ARR = 9999;         // 10000 counts = 1000ms

    // 3. 产生更新事件，使配置立即生效
    TIM2->EGR |= TIM_EGR_UG;

    // 4. 清除中断标志
    TIM2->SR &= ~TIM_SR_UIF;

    // 5. 使能中断
    TIM2->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM2_IRQn);
}

void Timer2_task(void (*func)(), uint8_t interval_second){
    task_func = func;
    timer_interval_second = interval_second;
    count = interval_second; // 初始化计数器
}

void Timer2_start(){
    // 开启计数器
    TIM2->CR1 |= TIM_CR1_CEN;
}

void Timer2_stop(){
    // 暂停计数器
    TIM2->CR1 &= ~TIM_CR1_CEN;
}

void TIM2_IRQHandler(void) {
    TIM2->SR &= ~TIM_SR_UIF; // 清除中断标志
    
    if(count == timer_interval_second){
        count = 0;
        task_func();
    }else{
        count++;
    }
}
