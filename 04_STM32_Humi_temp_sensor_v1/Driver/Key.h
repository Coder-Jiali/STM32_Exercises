#ifndef KEY_H
#define KEY_H

#include "../Core/stm32f10x.h"

extern volatile uint8_t key_flag;

void KEY_init(void);

#endif
