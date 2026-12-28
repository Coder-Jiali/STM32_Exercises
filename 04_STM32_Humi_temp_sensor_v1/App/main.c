#include "stdio.h"
#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"
#include "../Driver/I2C.H"
#include "../Driver/DHT11.h"
#include "../Driver/OLED.h"
#include "../Driver/Key.h"

int main(void) {
    I2C_init_GPIO();
    DHT11_init_GPIO();
    KEY_init();

	delay_ms(500);//延时等待OLED屏上电进入工作状态
	OLED_init();//初始化OLED屏
	OLED_CLR();//清空屏幕
	OLED_LIT(255);//设置全屏亮度
    OLED_ASCII_0816_STR(0, 0, "Waiting...");

    // while(1){
    //     if(key_flag){
    //         key_flag = 0;
    //         delay_ms(20);  // 等待抖动过去
    //         if(get_GPIO_port_volt(GPIOB, 3) == 1){ // 确认仍按下
    //             while(get_GPIO_port_volt(GPIOB, 3) == 1);// 等松开
    //             Humi_temp ht = {0,0,0,0,0};
    //             uint8_t str1[20];
    //             uint8_t str2[20];
    //             uint8_t ret = DHT11_read_humi_temp_data(&ht);
    //             if (ret){
    //                 sprintf((char*)str1, "Humi: %d.%d %%", ht.humi_int, ht.humi_dec);
    //                 sprintf((char*)str2, "Temp: %d.%d C", ht.temp_int, ht.temp_dec);
    //                 OLED_CLR(); // 清空屏幕
    //                 OLED_ASCII_0816_STR(2,0,str1); // 发送ASCII码字符串
    //                 OLED_ASCII_0816_STR(4,0,str2); // 发送ASCII码字符串
    //             }else{
    //                 OLED_CLR();
    //                 OLED_ASCII_0816_STR(2, 0, "Read error!");
    //             }

    //             delay_ms(5000); 
    //             OLED_CLR(); // 清空屏幕
    //             OLED_ASCII_0816_STR(0, 0, "Waiting...");
    //             key_flag = 0;  // 清掉松开抖动期间可能置位的标志
    //         }
    //     }
    // }


    while(1){
        Humi_temp ht = {0,0,0,0,0};
        uint8_t str1[20];
        uint8_t str2[20];
        uint8_t ret = DHT11_read_humi_temp_data(&ht);
        if (ret){
            sprintf((char*)str1, "Humi: %d.%d %%", ht.humi_int, ht.humi_dec);
            sprintf((char*)str2, "Temp: %d.%d C", ht.temp_int, ht.temp_dec);
            OLED_CLR(); // 清空屏幕
            OLED_ASCII_0816_STR(2,0,str1); // 发送ASCII码字符串
            OLED_ASCII_0816_STR(4,0,str2); // 发送ASCII码字符串
        }else{
            OLED_CLR();
            OLED_ASCII_0816_STR(2, 0, "Read error!");
        }

        delay_ms(3000); 
        OLED_CLR(); // 清空屏幕
        
    }
}

