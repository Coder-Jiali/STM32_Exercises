#include "Timer.h"
#include "../Core/stm32f10x.h"
#include "./GPIO.h"

volatile uint8_t reverse_flag = 0;
volatile uint8_t led_pwm = 0;

void Timer4_PWM_init(uint8_t pwm){
    // 开启定时器时钟
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;

    // 设置时钟分频系数
    TIM4->PSC = 7199;

    // 设置自动重装载寄存器
    TIM4->ARR = 99;

    // 开启自动重装载预加载
    TIM4->CR1 |= TIM_CR1_ARPE;

    // 设置输出比较寄存器
    TIM4->CCR1 = pwm;

    // 开启输出比较寄存器预加载
    TIM4->CCMR1 |= TIM_CCMR1_OC1PE;

    // 设置计数方向：向上计数
    TIM4->CR1 &= ~TIM_CR1_DIR;

    // 设置对齐模式

    // 设置输出模式为PWM：TIMx_CNT < TIMx_CCR1时通道1为有效电平
    TIM4->CCMR1 &= ~TIM_CCMR1_OC1M;
    TIM4->CCMR1 |= (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1);

    // 设置有效电平模式：低电平有效
    TIM4->CCER |= TIM_CCER_CC1P;

    // 开启定时器中断
    TIM4->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM4_IRQn);

    // 触发更新事件
    TIM4->EGR |= TIM_EGR_UG;

    // 清更新中断标记
    TIM4->SR &= ~TIM_SR_UIF;

    // 开启AFIO引脚复用功能
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
    AFIO->MAPR &= ~AFIO_MAPR_TIM4_REMAP;

    // 设置PWM输出引脚工作模式：复用功能推挽输出模式
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    set_GPIO_on_reuse_function_push_pull_mode(GPIOB, 6);

    // 使能输出控制
    TIM4->CCER |= TIM_CCER_CC1E;

}

void Timer4_PWM_set(uint8_t pwm){
    // 设置输出比较寄存器
    TIM4->CCR1 = pwm;
    // 触发更新事件
    // TIM4->EGR |= TIM_EGR_UG;
    // 清更新中断标记
    // TIM4->SR &= ~TIM_SR_UIF;
}


void Timer4_PWM_on(void){
    // 使能计数器
    TIM4->CR1 |= TIM_CR1_CEN;
}

void Timer4_PWM_off(void){
    // 关闭计数器
    TIM4->CR1 &= ~TIM_CR1_CEN;
}


void TIM4_IRQHandler(void){
    // 清除更新中断标记
    TIM4->SR &= ~TIM_SR_UIF;

    if(led_pwm == 100){
        reverse_flag = 1;
    }
    if(led_pwm == 0){
        reverse_flag = 0;
    }
    
    if(reverse_flag){
        led_pwm--;
    }else{
        led_pwm++;
    }
    Timer4_PWM_set(led_pwm);
}
