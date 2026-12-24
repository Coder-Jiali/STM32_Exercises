#include "stdio.h"
#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"
#include "../Driver/I2C.H"
#include "../Driver/OLED.h"
#include "../Driver/Key.h"
#include "../Driver/Buzzer.h"
#include "../Lib/Timer.h"

uint8_t hour_high[3] = {'0','1','2'};
uint8_t hour_low[10] = {'0','1','2','3','4','5','6','7','8','9'};
uint8_t minute_high[7] = {'0','1','2','3','4','5','6'};
uint8_t minute_low[10] = {'0','1','2','3','4','5','6','7','8','9'};
uint8_t second_high[7] = {'0','1','2','3','4','5','6'};
uint8_t second_low[10] = {'0','1','2','3','4','5','6','7','8','9'};
uint8_t mill[10] = {'0','1','2','3','4','5','6','7','8','9'};
volatile uint8_t hour_high_bit = 0;
volatile uint8_t hour_low_bit = 0;
volatile uint8_t minute_high_bit = 0;
volatile uint8_t minute_low_bit = 0;
volatile uint8_t second_high_bit = 0;
volatile uint8_t second_low_bit = 0;
volatile uint8_t mill_bit = 0;


void display_time(){
    uint32_t t;
    if(countup_flag){
        t = countup / 10;
        mill_bit = countup % 10;
    }else{
        t = countdown / 10;
        mill_bit = countdown % 10;
    }
    hour_high_bit   = (t / 3600) / 10;
    hour_low_bit    = (t / 3600) % 10;
    minute_high_bit = (t / 60 % 60) / 10;
    minute_low_bit  = (t / 60 % 60) % 10;
    second_high_bit = (t % 60) / 10;
    second_low_bit  = (t % 60) % 10;

    OLED_ASCII_0816(3, 3*8, hour_high[hour_high_bit]);
    OLED_ASCII_0816(3, 4*8, hour_low[hour_low_bit]);
    // 分
    OLED_ASCII_0816(3, 6*8, minute_high[minute_high_bit]);
    OLED_ASCII_0816(3, 7*8, minute_low[minute_low_bit]);
    // 秒
    OLED_ASCII_0816(3, 9*8, second_high[second_high_bit]);
    OLED_ASCII_0816(3, 10*8, second_low[second_low_bit]);
    // 百分毫秒
    OLED_ASCII_0816(3, 12*8, mill[mill_bit]);
}

int main(void) {
    // 初始化
    I2C_init_GPIO();
    Key_init();
    Buzzer_init();
    Timer_init();
    
    delay_ms(500);//延时等待OLED屏上电进入工作状态
	OLED_init();//初始化OLED屏
	OLED_CLR();//清空屏幕
	OLED_LIT(255);//设置全屏亮度

    Timer_set_countdown(0, 25, 00);
    // Timer_set_countup();
    
    OLED_ASCII_0816(3, 5*8, ':');
    OLED_ASCII_0816(3, 8*8, ':');
    OLED_ASCII_0816(3, 11*8, '.');
	while(1){
        display_time();
        if(is_start){
            Timer_start();
        }else if(is_pause){
            Timer_pause();
        }else if(is_reset){
            Timer_reset();
        }

        if(tick_flag){
            tick_flag = 0;
            // 显示时间
            display_time();
        }

        if(countdown_flag){
            if(countdown == 0){
                OLED_ASCII_0816_STR(3, 3*8, "00:00:00.0");
                Buzzer_on_interval(5, 100, 100);
            }
        }

    }
	
}
