#include "stdio.h"
#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"
#include "../Driver/I2C.H"
#include "../Driver/OLED.h"
#include "../Driver/ADC.h"

int main(void) {
    // 初始化
    I2C_init_GPIO();
    delay_ms(500);//延时等待OLED屏上电进入工作状态
	OLED_init();//初始化OLED屏
	OLED_CLR();//清空屏幕
	OLED_LIT(255);//设置全屏亮度
    ADC1_init();

    OLED_ASCII_0816_STR(3, 0, "Voltage:");
	while(1){
        ADC1_on();
        double data = ADC1_read();
        unsigned char str[20]; 
        sprintf(str, "Voltage: %.2fV", data);
        OLED_ASCII_0816_STR(3, 0, str);
    }
	
}
