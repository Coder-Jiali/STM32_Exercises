#include "stm32f10x.h"
#include "delay.h"

#define SET_LED GPIO_ODR_ODR0  			// 设置模式下的LED提示
#define LOCK_LED GPIO_ODR_ODR1 			// 关锁模式下的LED提示
#define OPEN_LED GPIO_ODR_ODR2 			// 开锁模式下的LED提示
#define KEY_1 GPIO_IDR_IDR3 			// 数字按键1 
#define KEY_2 GPIO_IDR_IDR4 			// 数字按键2 
#define KEY_3 GPIO_IDR_IDR5 			// 数字按键3 
#define KEY_4 GPIO_IDR_IDR6 			// 数字按键4 
#define KEY_SET GPIO_IDR_IDR7 			// 设置按键 
#define KEY_CONFIRM GPIO_IDR_IDR8 		// 确认按键 
#define PWD_LEN 4  						// 密码长度

uint8_t pwds[PWD_LEN];					// 密码数组
uint8_t is_pwd_set = 0;					// 密码设置标志位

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
	// 按键（统一配置）
	// GPIOA->CRL &= ~(0xfffff000 << 11);  
	GPIOA->CRL &= ~0xFFFFF000;			// 先清除对应位
	// CNF=10, MODE=00（上下拉输入）→ 每 4 位写 0x8
	// 配置为上下拉输入（CNF=10, MODE=00 → 每 4 位 0x8）
	GPIOA->CRL |= (0x8u << 12) | (0x8u << 16) | (0x8u << 20) | (0x8u << 24) | (0x8u << 28);
	// PA8 在 CRH bit0~3
	GPIOA->CRH &= ~0x0000000F;
	GPIOA->CRH |= (0x8 << 0);

	// bit3~8 置 0 → 下拉
	GPIOA->ODR &= ~0x1F8;
}


void on_led(uint16_t led){
	GPIOA->ODR &= ~led;
}

void off_led(uint16_t led){
	GPIOA->ODR |= led;
}

void on_set_mode(){
	on_led(SET_LED);
	off_led(LOCK_LED);
	off_led(OPEN_LED);
}

void on_lock_mode(){
	on_led(LOCK_LED);
	off_led(SET_LED);
	off_led(OPEN_LED);
}

void on_open_mode(){
	// 红灯 ——> 绿灯3s ——> 红灯
	off_led(SET_LED);
	off_led(LOCK_LED);
	on_led(OPEN_LED);
	delay_s(3);
	off_led(OPEN_LED);
	on_led(LOCK_LED);
}

void set_pwd_failed(){
	for(uint8_t i = 0; i < 3; i++){
		off_led(SET_LED);
		delay_ms(300);
		on_led(SET_LED);
		delay_ms(300);
	}
}

void verify_password_failed(){
	for(uint8_t i = 0; i < 3; i++){
		off_led(LOCK_LED);
		delay_ms(300);
		on_led(LOCK_LED);
		delay_ms(300);
	}
}


uint8_t is_key_pressed(uint16_t key){
	switch (key){
		case KEY_1:
			if ((GPIOA->IDR >> 3) & 0x01) { delay_ms(10); if((GPIOA->IDR >> 3) & 0x01){ while ((GPIOA->IDR >> 3) & 0x01); return 1;  }}
			return 0;
		case KEY_2:
			if ((GPIOA->IDR >> 4) & 0x01) { delay_ms(10); if((GPIOA->IDR >> 4) & 0x01){while ((GPIOA->IDR >> 4) & 0x01); return 1;  }}
			return 0;
		case KEY_3:
			if ((GPIOA->IDR >> 5) & 0x01) { delay_ms(10); if((GPIOA->IDR >> 5) & 0x01){while ((GPIOA->IDR >> 5) & 0x01); return 1;  }}
			return 0;
		case KEY_4:
			if ((GPIOA->IDR >> 6) & 0x01) { delay_ms(10); if((GPIOA->IDR >> 6) & 0x01){while ((GPIOA->IDR >> 6) & 0x01); return 1;  }}
			return 0;
		case KEY_SET:
			if ((GPIOA->IDR >> 7) & 0x01) { delay_ms(10); if((GPIOA->IDR >> 7) & 0x01){while ((GPIOA->IDR >> 7) & 0x01); return 1;  }}
			return 0;
		case KEY_CONFIRM:
			if ((GPIOA->IDR >> 8) & 0x01) { delay_ms(10); if((GPIOA->IDR >> 8) & 0x01){while ((GPIOA->IDR >> 8) & 0x01); return 1;  }}
			return 0;
		default:
			return 0;
	}
}


uint8_t input_number(void)
{
    while (1) {
		if(is_key_pressed(KEY_1)) return 1;
		if(is_key_pressed(KEY_2)) return 2;
		if(is_key_pressed(KEY_3)) return 3;
		if(is_key_pressed(KEY_4)) return 4;
		if(is_key_pressed(KEY_CONFIRM)) return 0;
    }
}

uint8_t read_password(uint8_t *buf, uint8_t max_len)
{
    uint8_t i, number;
    for (i = 0; i < max_len; i++) {
        number = input_number();
        if (number == 0) {
            break;              // 用户按确认键，提前结束
        }
        buf[i] = number;
    }
    return i;                   // 返回实际输入位数
}

uint8_t is_pwds_equal(uint8_t *a, uint8_t *b, uint8_t n)
{
    unsigned char i;
    for (i = 0; i < n; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}


int main(){
	// 初始化GPIO
	init_GPIO();
	// 初始时LED都熄灭
	off_led(SET_LED);
	off_led(LOCK_LED);
	off_led(OPEN_LED);

	uint8_t input_pwds[PWD_LEN] = {0,0,0,0};

	while(1){
		if(is_pwd_set == 0){
			// 设置模式
			on_set_mode();
			if(is_key_pressed(KEY_SET)){
				off_led(SET_LED);
				uint8_t len = read_password(pwds, PWD_LEN);
				if(len < PWD_LEN){
					// 密码设置错误提示
					set_pwd_failed();
				}else{
					// 密码设置成功，进入关锁模式
					on_lock_mode();
					is_pwd_set = 1;
				}
			}
		}else{
			// 关锁模式
			on_lock_mode();
			if(is_key_pressed(KEY_SET)){
				off_led(LOCK_LED);
				uint8_t len = read_password(input_pwds, PWD_LEN);
				if(len == PWD_LEN && is_pwds_equal(input_pwds, pwds, PWD_LEN)){
					// 密码校验成功，进入开锁模式
					on_open_mode();
				}else{
					verify_password_failed();
				}			
			}
		}

	}
}




