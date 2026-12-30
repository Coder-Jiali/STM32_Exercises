#include "../Core/stm32f10x.h"
#include "./gpio.h"

/**
 * @brief  将指定 GPIO 引脚配置为上下拉输入模式（兼容引脚 0~15）
 * @param  GPIO       GPIO 端口指针（如 GPIOA、GPIOB、GPIOC 等）
 * @param  pin        引脚编号（0~15）
 * @param  pull_state 1：上拉输入；0：下拉输入
 * @note   先配置 CRL/CRH 为输入模式（CNF=10, MODE=00  值 0x08），
 *         再通过 ODR 决定上拉还是下拉，避免切换瞬间推挽输出高拉高总线。
 */
void set_GPIO_on_input_mode(GPIO_TypeDef* GPIO, uint16_t pin, uint16_t pull_state){
    if(pin < 8){
        GPIO->CRL &= ~(0x0F << (4 * pin));
        GPIO->CRL |=  (0x08 << (4 * pin));
    }else{
        GPIO->CRH &= ~(0x0F << (4 * (pin - 8)));
        GPIO->CRH |=  (0x08 << (4 * (pin - 8)));
    }

    if(pull_state == 1){
        GPIO->ODR |=  (0x01 << pin);   /* 上拉 */
    }else{
        GPIO->ODR &= ~(0x01 << pin);   /* 下拉 */
    }
}

/**
 * @brief  将指定 GPIO 引脚配置为推挽输出模式（兼容引脚 0~15）
 * @param  GPIO  GPIO 端口指针
 * @param  pin   引脚编号（0~15）
 * @note   MODE=11（50MHz），CNF=00（推挽），组合值 0x03。
 */
void set_GPIO_on_push_pull_mode(GPIO_TypeDef* GPIO, uint16_t pin){
    if(pin < 8){
        GPIO->CRL &= ~(0x0F << (4 * pin));
        GPIO->CRL |=  (0x03 << (4 * pin));
    }else{
        GPIO->CRH &= ~(0x0F << (4 * (pin - 8)));
        GPIO->CRH |=  (0x03 << (4 * (pin - 8)));
    }
}

/**
 * @brief  将指定 GPIO 引脚配置为复用功能推挽输出模式（兼容引脚 0~15）
 * @param  GPIO  GPIO 端口指针
 * @param  pin   引脚编号（0~15）
 * @note   MODE=11（50MHz），CNF=10（复用功能推挽输出），组合值 0x0B。
 */
void set_GPIO_on_reuse_function_push_pull_mode(GPIO_TypeDef* GPIO, uint16_t pin){
    if(pin < 8){
        GPIO->CRL &= ~(0x0F << (4 * pin));
        GPIO->CRL |=  (0x0B << (4 * pin));
    }else{
        GPIO->CRH &= ~(0x0F << (4 * (pin - 8)));
        GPIO->CRH |=  (0x0B << (4 * (pin - 8)));
    }
}


/**
 * @brief  将指定 GPIO 引脚配置为模拟输入模式（兼容引脚 0~15）
 * @param  GPIO  GPIO 端口指针
 * @param  pin   引脚编号（0~15）
 * @note   MODE=00，CNF=00，组合值 0x00。
 */
void set_GPIO_on_analog_input(GPIO_TypeDef* GPIO, uint16_t pin){
    if(pin < 8){
        GPIO->CRL &= ~(0x0F << (4 * pin));
    }else{
        GPIO->CRH &= ~(0x0F << (4 * (pin - 8)));
    }
}


/**
 * @brief  设置指定 GPIO 引脚的输出电平
 * @param  GPIO  GPIO 端口指针
 * @param  pin   引脚编号
 * @param  volt  1：高电平；0：低电平
 */
void set_GPIO_port_volt(GPIO_TypeDef* GPIO, uint16_t pin, uint8_t volt){
    if(volt == 1){
        GPIO->ODR |=  (0x01 << pin);
    }else{
        GPIO->ODR &= ~(0x01 << pin);
    }
}

/**
 * @brief  读取指定 GPIO 引脚的当前电平
 * @param  GPIO  GPIO 端口指针
 * @param  pin   引脚编号
 * @retval 1：高电平；0：低电平
 */
uint8_t get_GPIO_port_volt(GPIO_TypeDef* GPIO, uint16_t pin){
    if((GPIO->IDR >> pin) & 0x01){
        return 1;
    }else{
        return 0;
    }
}

/**
 * @brief  等待 GPIO 引脚变为指定电平
 * @param  GPIO     GPIO 端口指针
 * @param  pin      引脚编号
 * @param  volt     目标电平
 * @param  timeout  超时循环次数
 * @retval 1：成功等到目标电平；0：超时
 */
uint8_t wait_GPIO_port_volt_turn_to(GPIO_TypeDef* GPIO, uint16_t pin, uint8_t volt, uint32_t timeout){
    while(get_GPIO_port_volt(GPIO, pin) != volt){
        if(--timeout == 0){
            return 0;
        }
    }
    return 1;
}
