#ifndef KEY_H
#define KEY_H

#include "../Core/stm32f10x.h"

#define KEY_GPIO GPIOA
#define KEY_1 GPIO_IDR_IDR0 			// 数字按键1 
#define KEY_2 GPIO_IDR_IDR1 			// 数字按键2 
#define KEY_3 GPIO_IDR_IDR2 			// 数字按键3 
#define KEY_4 GPIO_IDR_IDR3 			// 数字按键4 
#define KEY_CONFIRM GPIO_IDR_IDR4 		// 确认按键 
#define PWD_LEN 4  						// 密码长度

extern volatile uint8_t confirm_key_flag;
extern volatile uint8_t original_passwords[4];
extern volatile uint8_t original_pwd_pos;
extern volatile uint8_t current_passwords[4];
extern volatile uint8_t current_pwd_pos;
extern volatile uint8_t is_pwd_set;
extern volatile uint8_t is_keyboard_actived;

void KEY_init(void);
uint8_t is_pwds_equal(void);

#endif
