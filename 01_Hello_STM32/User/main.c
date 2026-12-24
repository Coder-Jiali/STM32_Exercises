#include "stm32f10x.h"
#include "delay.h"

#define LED_1 GPIO_ODR_ODR0  			
#define LED_2 GPIO_ODR_ODR1 			
#define LED_3 GPIO_ODR_ODR2 			

void init_GPIO(){
	// 开启GPIO时钟
	RCC->APB2ENR = RCC_APB2ENR_IOPAEN;

	// 配置GPIO模式
	// LED端口
	GPIOA->CRL |= GPIO_CRL_MODE0;
	GPIOA->CRL &= ~GPIO_CRL_CNF0;
	GPIOA->CRL |= GPIO_CRL_MODE1;
	GPIOA->CRL &= ~GPIO_CRL_CNF1;
	GPIOA->CRL |= GPIO_CRL_MODE2;
	GPIOA->CRL &= ~GPIO_CRL_CNF2;
}


void on_led(uint16_t led){
	GPIOA->ODR &= ~led;
}

void off_led(uint16_t led){
	GPIOA->ODR |= led;
}


int main(){
	// 初始化GPIO
	init_GPIO();
	
	uint16_t leds[3] = {LED_1, LED_2, LED_3};
	while(1){
		for(uint8_t i = 0; i < 3; i++){
			on_led(leds[i]);
			delay_ms(1000);
			off_led(leds[i]);
		}
	}
}




