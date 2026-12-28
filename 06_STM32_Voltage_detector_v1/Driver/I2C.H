#ifndef I2C_H
#define I2C_H

#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"

// *************************************************************************
// *********************** 配置I2C的物理的端口和引脚 *************************
// *************************************************************************
#define I2C_GPIO GPIOB  
#define I2C_SCL_PIN 0
#define I2C_SDA_PIN 1

#define SCL_HIGH (I2C_GPIO->ODR |= 0x01 << I2C_SCL_PIN)
#define SCL_LOW (I2C_GPIO->ODR &= ~(0x01 << I2C_SCL_PIN))
#define SDA_HIGH (I2C_GPIO->ODR |= 0x01 << I2C_SDA_PIN)
#define SDA_LOW (I2C_GPIO->ODR &= ~(0x01 << I2C_SDA_PIN))
#define READ_SDA (I2C_GPIO->IDR & (0x01 << I2C_SDA_PIN))
#define I2C_DELAY delay_us(10)

void I2C_init_GPIO(void);
void I2C_start(void);
void I2C_stop(void);
void I2C_ack(void);
void I2C_send_byte(uint8_t byte);
uint8_t I2C_receive_byte(void);
uint8_t I2C_write_byte(uint8_t address, uint8_t pos, uint8_t byte);
uint8_t I2C_write_str(uint8_t address, uint8_t pos, uint8_t* str, uint8_t len);

#endif
