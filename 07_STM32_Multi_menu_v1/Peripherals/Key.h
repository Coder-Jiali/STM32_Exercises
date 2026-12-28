#ifndef KEY_H
#define KEY_H

#include "../Core/stm32f10x.h"

#define KEY_GPIO GPIOB
#define KEY_LEFT_PIN 3               // 菜单左键引脚
#define KEY_RIGHT_PIN 4              // 菜单右键引脚	

extern volatile uint8_t menu_pos;
extern volatile uint8_t menu_changed_flag;

void Key_init(void);

#endif
