#ifndef KEY_H
#define KEY_H

#include "../Core/stm32f10x.h"

#define KEY_GPIO GPIOB
#define KEY_PWM_INCREASE 3               // 菜单左键引脚
#define KEY_PWM_DECREASE 4              // 菜单右键引脚	

extern volatile signed int key_pwm;
extern volatile uint8_t pwm_changed_flag;

void Key_init(void);

#endif
