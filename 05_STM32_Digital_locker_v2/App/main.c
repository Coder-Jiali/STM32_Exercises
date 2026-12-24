#include "stdio.h"
#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"
#include "../Driver/I2C.H"
#include "../Driver/OLED.h"
#include "../Driver/Key.h"
#include "../Driver/Buzzer.h"

// 设置密码界面
void set_menu(){
	OLED_CLR();//清空屏幕
    OLED_ASCII_0816_STR(2, 0, "No password set!");
    OLED_ASCII_0816_STR(4, 0, "Enter to set");
}

// 输入密码界面
void input_pwd(uint8_t pwd_pos){
    switch (pwd_pos){
        case 0:
            break;
        case 1:
            OLED_ASCII_0816_STR(4, 0, "*");
            break;
        case 2:
            OLED_ASCII_0816_STR(4, 0, "**");
            break;
        case 3:
            OLED_ASCII_0816_STR(4, 0, "***");
            break;
        case 4:
            OLED_ASCII_0816_STR(4, 0, "****");
            break;    
    }
}

// 关锁界面
void locked_menu(){
	OLED_CLR();//清空屏幕
    OLED_ASCII_0816_STR(2, 0, "Locked!");
    OLED_ASCII_0816_STR(4, 0, "Enter to input");
}

// 密码错误界面
void wrong_pwd_menu(){
	OLED_CLR();//清空屏幕
    OLED_ASCII_0816_STR(3, 0, "Wrong password!");
}

// 密码正确界面
void right_pwd_menu(){
	OLED_CLR();//清空屏幕
    OLED_ASCII_0816_STR(2, 0, "Unlocked!");
    OLED_ASCII_0816_STR(4, 0, "Welcome home!");
}


int main(void) {
    I2C_init_GPIO();
    KEY_init();
    Buzzer_init();

	delay_ms(500);//延时等待OLED屏上电进入工作状态
	OLED_init();//初始化OLED屏
	OLED_CLR();//清空屏幕
	OLED_LIT(255);//设置全屏亮度

    set_menu(); // 显示设置界面
    while(is_pwd_set == 0){    // 初始密码未设置
        if(confirm_key_flag){
            // 进入设置密码界面
            OLED_CLR(); // 清空屏幕
            OLED_ASCII_0816_STR(2, 0, "Set password:");
            is_keyboard_actived = 1; // 激活数字按键
            uint8_t last_key_pos = 0xFF;
            while(original_pwd_pos != PWD_LEN){
                if(last_key_pos != original_pwd_pos){
                    input_pwd(original_pwd_pos);
                    last_key_pos = original_pwd_pos;
                }
            }
            // 密码设置完成，进入关锁模式
            is_keyboard_actived = 0; // 关闭数字按键
            is_pwd_set = 1;
            confirm_key_flag = 0;
            break;
        }
    }
    
    // 密码已设置
    locked_menu(); // 显示关锁界面
	while(1){
        if(confirm_key_flag){
            // 进入输入密码界面
            OLED_CLR(); // 清空屏幕
            OLED_ASCII_0816_STR(2, 0, "Input password:");
            is_keyboard_actived = 1; // 激活数字按键
            uint8_t last_key_pos = 0xFF;
            while(current_pwd_pos != PWD_LEN){
                if(last_key_pos != current_pwd_pos){
                    input_pwd(current_pwd_pos);
                    last_key_pos = current_pwd_pos;
                }
            }
            if(is_pwds_equal()){
                right_pwd_menu();
            }else{
                wrong_pwd_menu();
                Buzzer_on_interval(3, 200, 200);
            }
            delay_ms(2000);
            current_pwd_pos = 0; // 复位密码
            confirm_key_flag = 0;
            is_keyboard_actived = 0; // 关闭数字按键
            locked_menu();  // 重新进入关锁界面
        }
	}
}
