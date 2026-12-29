#include "./ADC.h"
#include "../Core/stm32f10x.h"
#include "./GPIO.h"
#include "../Utils/delay.h"

void ADC1_init(void){
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;      // 开启GPIOA时钟
    set_GPIO_on_analog_input(ADC_GPIO, ADC_INPUT_PIN); // 设置ADC模拟输入端口模式

    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;      // 开启ADC时钟

    RCC->CFGR &= ~RCC_CFGR_ADCPRE;           // 清除ADC的时钟分频配置
    RCC->CFGR |=  RCC_CFGR_ADCPRE_DIV6;      // 配置ADC时钟分频后为12MHz

    ADC1->CR1 &= ~ADC_CR1_SCAN;              // 关闭扫描
    ADC1->CR2 &= ~ADC_CR2_CONT;              // 单次模式
    ADC1->CR2 &= ~ADC_CR2_ALIGN;             // 数据右对齐

    ADC1->SQR1 &= ~ADC_SQR1_L;               // 序列长度为1
    ADC1->SQR3 &= ~ADC_SQR3_SQ1;             // 清除序列1配置
    ADC1->SQR3 |= ADC_INPUT_PIN;              // 序列1配置通道

    ADC1->SMPR2 &= ~ADC_SMPR2_SMP6;          // 清除通道6的采样周期配置
    ADC1->SMPR2 |= (7 << 18);                // 239.5 周期

    // 设置触发源为软件触发 = SWSTART (111)
    ADC1->CR2 |=  ADC_CR2_EXTTRIG;           // 开启外部触发
    ADC1->CR2 |=  ADC_CR2_EXTSEL;            // 开启软件触发
}

void ADC1_on(){
    // 1、上电唤醒
    ADC1->CR2 |= ADC_CR2_ADON;
    // 2、执行校准
    ADC1->CR2 |= ADC_CR2_CAL;
    // 等待校准完成
    while(ADC1->CR2 & ADC_CR2_CAL){};

}

double ADC1_read(void){
    // 启动转换
    ADC1->CR2 |= ADC_CR2_SWSTART;
    // 等待转换完成
    while((ADC1->SR & ADC_SR_EOC) == 0){};
    return ADC1->DR * 3.3 / 4095.0;
}
