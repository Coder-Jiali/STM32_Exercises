#include "./I2C.H"

uint8_t ack = 0;

// *************************************************************************
// *************************** I2C 底层驱动接口  ****************************
// *************************************************************************

/**
 * @brief  初始化 I2C 所使用的 GPIO 引脚
 * @note   将 SCL 和 SDA 配置为通用开漏输出模式（CNF=01, MODE=11），
 *         并开启 GPIOB 时钟。开漏输出配合外部上拉电阻即可实现 I2C 总线"线与"特性。
 * @param  无
 * @retval 无
 */
void I2C_init_GPIO(void){
    // 配置时钟
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    // 引脚设置为通用开漏输出模式 CNF01 MODE11（0111 = 0x07）
    I2C_GPIO->CRL &= ~(0x0F << (4 * I2C_SCL_PIN));
    I2C_GPIO->CRL |= (0x07 << 4 * I2C_SCL_PIN);
    I2C_GPIO->CRL &= ~(0x0F << (4 * I2C_SDA_PIN));
    I2C_GPIO->CRL |= (0x07 << 4 * I2C_SDA_PIN);
}

/**
 * @brief  产生 I2C 起始信号（START）
 * @note   时序：SCL 与 SDA 均为高电平时，SCL 保持高电平，SDA 由高变低。
 *         起始信号标志着一次 I2C 传输的开始。
 * @param  无
 * @retval 无
 */
void I2C_start(void){
    // SCL和SDA都为高电平
    SCL_HIGH; SDA_HIGH;
    I2C_DELAY;
    // SCL不变，SDA由高到低
    SDA_LOW;
    I2C_DELAY;
}

/**
 * @brief  产生 I2C 停止信号（STOP）
 * @note   时序：SCL 为高电平时，SDA 由低变高。
 *         停止信号标志着一次 I2C 传输的结束，并释放总线。
 * @param  无
 * @retval 无
 */
void I2C_stop(void){
    // SCL为高电平，SDA为低电平
    SCL_HIGH; SDA_LOW;
    I2C_DELAY;
    // SCL不变，SDA由低到高
    SDA_HIGH;
    I2C_DELAY;
}

/**
 * @brief  主机发送应答信号（ACK）
 * @note   时序：SCL 为低时拉低 SDA，随后 SCL 拉高并保持，再拉低 SCL 完成应答。
 *         用于主机接收数据后告知从机"已收到，可继续发送"。
 * @param  无
 * @retval 无
 */
void I2C_ack(void){
    // SCL和SDA开始都为低电平
    SCL_LOW; SDA_LOW;
    I2C_DELAY;
    // SCL为高电平，SDA为低电平
    SCL_HIGH; 
    I2C_DELAY;
    // SCL拉低，清时钟线
    SCL_LOW;
    I2C_DELAY;
}

/**
 * @brief  通过 I2C 发送一个字节数据（MSB 先行）
 * @note   逐位发送 8 位数据：SCL 为低时更新 SDA，SCL 拉高期间数据被从机采样。
 *         发送完成后释放 SDA 并读取从机应答位，结果存入全局变量 ack
 *         （ack=1 表示收到应答，ack=0 表示未收到应答/非应答）。
 * @param  byte  待发送的 8 位数据
 * @retval 无
 */
void I2C_send_byte(uint8_t byte){
    // 发送8位数据
    for(uint8_t i = 0; i < 8; i++){
        // SCL和SDA开始处于低电平状态
        SCL_LOW; SDA_LOW;
        // SDA发送当前位数据
        if(0x80 & byte){
            SDA_HIGH;
        }else{
            SDA_LOW;
        }
        I2C_DELAY;
        // SCL拉高，开始发送
        SCL_HIGH;
        I2C_DELAY;
        // SCL拉低，发送完成
        SCL_LOW;
        byte <<= 1;
    }
    // 获取确认应答信号
    SDA_HIGH; // 释放SDA线
    I2C_DELAY;
    // SCL拉高号
    SCL_HIGH; 
    I2C_DELAY;
    // 读取应答信号
    ack = READ_SDA ? 0 : 1;  // SDA为高则没有收到从机的应答，为低则收到应答
    // 清除SCL信号
    SCL_LOW;
    I2C_DELAY;
}

/**
 * @brief  通过 I2C 接收一个字节数据（MSB 先行）
 * @note   逐位读取 8 位数据：SCL 拉高期间采样 SDA 电平，SCL 拉低后准备下一位。
 *         注意：本函数不发送应答/非应答信号，调用者需根据后续是否继续接收
 *         自行调用 I2C_ack() 或保持非应答。
 * @param  无
 * @retval 接收到的 8 位数据
 */
uint8_t I2C_receive_byte(void){
    uint8_t ret = 0;
    // 接收8位数据
    for(uint8_t i = 0; i < 8; i++){
        SCL_LOW; I2C_DELAY;
        SCL_HIGH; I2C_DELAY;
        ret <<= 1;
        if(READ_SDA){
            ret |= 0x01;
        }
        SCL_LOW; I2C_DELAY;
    }
    return ret;
}

// *************************************************************************
// *************************************************************************
// *************************************************************************



// *************************************************************************
// *************************** I2C应用层接口  *******************************
// *************************************************************************

/**
 * @brief  向指定 I2C 从机的指定寄存器写入一个字节
 * @note   完整流程：START → 发送设备地址 → 发送寄存器位置 → 发送数据 → STOP。
 *         任一步骤未收到应答（ack==0）则立即返回失败
 * @param  address  从机设备地址（7 位地址左移 1 位后的写地址）
 * @param  pos      目标寄存器/存储单元地址
 * @param  byte     待写入的数据字节
 * @retval 1  写入成功（所有字节均收到应答）
 * @retval 0  写入失败（某字节未收到应答）
 */
uint8_t I2C_write_byte(uint8_t address, uint8_t pos, uint8_t byte){
    I2C_start();
    I2C_send_byte(address);
    if(ack == 0){
        I2C_stop();
        return 0;
    }
    I2C_send_byte(pos);
    if(ack == 0){
        I2C_stop();
        return 0;
    }
    I2C_send_byte(byte);
    if(ack == 0){
        I2C_stop();
        return 0;
    }
    I2C_stop();
    return 1;
}

/**
 * @brief  向指定 I2C 从机的指定寄存器连续写入一串字节
 * @note   完整流程：START → 发送设备地址 → 发送起始寄存器位置 → 连续发送 len 个字节
 *         → STOP。适用于 EEPROM 页写等连续写场景。
 * @param  address  从机设备地址（写地址）
 * @param  pos      起始寄存器/存储单元地址
 * @param  str      待写入数据缓冲区指针
 * @param  len      待写入的字节数
 * @retval 1  写入成功
 * @retval 0  写入失败（设备地址、寄存器位置或末尾字节未收到应答）
 */
uint8_t I2C_write_str(uint8_t address, uint8_t pos, uint8_t* str, uint8_t len){
    if(len == 0) return 0;
    
    I2C_start();
    I2C_send_byte(address);
    if(ack == 0){
        I2C_stop();
        return 0;
    }
    I2C_send_byte(pos);
    if(ack == 0){
        I2C_stop();
        return 0;
    }
    for(uint8_t i = 0; i < len; i++){
        I2C_send_byte(*str);
        if(ack == 0){
            I2C_stop();
            return 0;
        }
        str++;
    }
    I2C_stop();
    return 1;
}

// *************************************************************************
// *************************************************************************
// *************************************************************************
