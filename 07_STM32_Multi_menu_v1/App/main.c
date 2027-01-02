#include "stdio.h"
#include "../Core/stm32f10x.h"
#include "../Peripherals/OLED.h"
#include "../Peripherals/DHT11.h"
#include "../Peripherals/ADC.h"
#include "../Peripherals/Key.h"
#include "../Peripherals/Timer2.h"
#include "../Peripherals/Timer3.h"
#include "../Utils/delay.h"
#include "../Bus/I2C.H"

#define MENU_LEN 4

void display_humi_temp(void){
    Humi_temp ht;
    uint8_t str1[20];
    uint8_t str2[20];
    uint8_t ret;
    // 读取温湿度
    ret = DHT11_read_data(&ht);
    // 显示在菜单中
    if (ret){
        sprintf((char*)str1, "Humi: %d.%d %%", ht.humi_int, ht.humi_dec);
        sprintf((char*)str2, "Temp: %d.%d C", ht.temp_int, ht.temp_dec);
        // OLED_CLR_PAGES(2, 5);
        OLED_ASCII_0816_STR(2,0,str1); 
        OLED_ASCII_0816_STR(4,0,str2); 
    }else{
        OLED_ASCII_0816_STR(3, 0, "Read error!");
    }
}

void display_voltage(void){
    // 读取电压数据
    double data = ADC1_read();
    uint8_t str[20]; 
    sprintf((char*)str, "Voltage: %.2fV", data);
    // 显示在菜单中
    OLED_ASCII_0816_STR(3, 0, str);
}


// 时间菜单
void time_menu(void){
    OLED_CLR();
    OLED_ASCII_0816_STR(3, 0, "08:23:51");
}

// 计时器菜单
void timer_menu(void){
    OLED_CLR();
    OLED_ASCII_0816_STR(3, 0, "00:00:00");
}

// 温湿度菜单
void humi_temp_menu(void){
    OLED_CLR(); 
    Timer2_task(&display_humi_temp, 3);
    Timer2_start();
    while(menu_changed_flag == 0){};
    Timer2_stop();
}

// 电压检测菜单
void voltage_detect_menu(void){
    OLED_CLR(); 
    ADC1_on();
    Timer3_task(&display_voltage, 1); 
    Timer3_start();
    while(menu_changed_flag == 0){}
    Timer3_stop();
}


void (*menu[MENU_LEN])(void) = {time_menu, timer_menu, humi_temp_menu, voltage_detect_menu}; // 菜单数组

void init_Peripherals(){
    I2C_init();
    DHT11_init();
    Key_init();
    ADC1_init();
    Timer2_init();
    Timer3_init();
    delay_ms(500);  // 延时等待OLED屏上电进入工作状态
    OLED_init();
    OLED_LIT(255);  // 设置全屏亮度
	OLED_CLR();     // 清空屏幕
}

int main(void) {
    // 初始化外设
    init_Peripherals();

    // 进入主菜单
    menu[menu_pos](); // 开始进入菜单1
    while(1){
        if(menu_changed_flag){
            menu_changed_flag = 0;
            menu[menu_pos]();
        }
    }
}
