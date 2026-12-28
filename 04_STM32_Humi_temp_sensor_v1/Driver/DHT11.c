#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"
#include "./gpio.h"
#include "./DHT11.h"

/* ================= 调试变量 ================= */
volatile uint32_t dbg_ticks[40]; 
volatile uint8_t  dbg_idx = 0;
volatile uint8_t  dbg_stage = 0;


/**
 * @brief  初始化DHT11引脚模式   
 */
void DHT11_init_GPIO(void){
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
}


/**
 * @brief  测量引脚保持高电平的软件循环次数
 * @param  GPIO  GPIO 端口指针
 * @param  pin   引脚编号
 * @retval 循环计数（越大表示高电平越宽）
 * @note   不使用 SysTick/DWT，避免配置开销吃掉 26us 级脉宽；
 *         带 1000000 次防死循环保护。
 */
static uint32_t dht_measure_high_loops(void){
    uint32_t cnt = 0;
    while(get_GPIO_port_volt(DHT11_GPIO, DHT11_DATA_PIN) == 1){
        cnt++;
        if(cnt > 1000000UL) break;
    }
    return cnt;
}


/**
 * @brief  主机发送起始信号，并等待 DHT11 响应
 * @retval 1：传感器已响应；0：启动失败
 * @note   时序：
 *         主机拉低 >=18ms -> 释放总线(上拉输入)
 *         DHT11 拉低 80us -> 拉高 80us -> 拉低 50us（第一位开始）
 */
uint8_t DHT11_start_up(void){
    /* 1. 推挽输出拉低总线 */
    set_GPIO_on_push_pull_mode(DHT11_GPIO, DHT11_DATA_PIN);
    set_GPIO_port_volt(DHT11_GPIO, DHT11_DATA_PIN, 0);
    delay_ms(20);

    /* 2. 释放总线：切上拉输入 */
    set_GPIO_on_input_mode(DHT11_GPIO, DHT11_DATA_PIN, 1);

    /* 3. 等待 DHT11 响应：80us 低 -> 80us 高 -> 50us 低 */
    if(!wait_GPIO_port_volt_turn_to(DHT11_GPIO, DHT11_DATA_PIN, 0, DHT11_TIMEOUT)) return 0;
    if(!wait_GPIO_port_volt_turn_to(DHT11_GPIO, DHT11_DATA_PIN, 1, DHT11_TIMEOUT)) return 0;
    if(!wait_GPIO_port_volt_turn_to(DHT11_GPIO, DHT11_DATA_PIN, 0, DHT11_TIMEOUT)) return 0;

    return 1;
}



/**
 * @brief  读取 DHT11 的一个字节（高位先发）
 * @param  ok    输出：1 成功，0 等待上升沿/测宽超时
 * @retval 读到的字节
 * @note   DHT11 每位：50us 低电平 + 高电平(0:26~28us, 1:70us)。
 *         本函数先等 50us 低结束（上升沿），再测高电平循环数，
 *         与阈值比较得到 0/1，并按 MSB-first 移位组装。
 */
// uint8_t DHT11_read_byte(uint8_t *ok){
//     uint8_t dat = 0;
//     *ok = 1;

//     for(uint8_t i = 0; i < 8; i++){
//         /* 等当前位 50us 低电平结束（引脚变高） */
//         if(!wait_GPIO_port_volt_turn_to(DHT11_GPIO, DHT11_DATA_PIN, 1, DHT11_TIMEOUT)){
//             *ok = 0;
//             return 0;
//         }
//         dat <<= 1;
//         delay_us(20);
//         if(get_GPIO_port_volt(DHT11_GPIO,DHT11_DATA_PIN) == 1){
//             dat |= 1;
//         }
//     }

//     return dat;
// }


uint8_t DHT11_read_byte(uint8_t *ok){
    uint8_t dat = 0;
    *ok = 1;

    for(uint8_t i = 0; i < 8; i++){
        /* 等当前位 50us 低电平结束（引脚变高） */
        if(!wait_GPIO_port_volt_turn_to(DHT11_GPIO, DHT11_DATA_PIN, 1, DHT11_TIMEOUT)){
            *ok = 0;
            return 0;
        }

        /* 测高电平持续时间 */
        uint32_t c = dht_measure_high_loops();

        // /* 记录原始计数，便于在调试器校准阈值 */
        if(dbg_idx < 40){
            dbg_ticks[dbg_idx++] = c;
        }

        /* MSB first：先左移，再根据脉宽决定最低位 */
        dat <<= 1;
        if(c > DHT11_THRESHOLD){
            dat |= 1;
        }
    }

    return dat;
}


/**
 * @brief  读取 DHT11 一帧 5 字节并校验
 * @param  ht    输出温湿度数据
 * @retval 1：读取并校验成功；0：失败
 * @note   5 字节格式：[湿度整数, 湿度小数, 温度整数, 温度小数, 校验和]
 *         校验和 = 前四字节之和（uint8_t 自然溢出）。
 */
uint8_t DHT11_read_humi_temp_data(Humi_temp* ht){
    /* 1. 起始信号 + 响应检测 */
    if(DHT11_start_up() == 0){
        dbg_stage = 1;
        return 0;
    }

    /* 2. 读 5 个字节，每个字节带 ok 标志 */
    dbg_idx = 0;
    uint8_t ok[5];
    ht->humi_int = DHT11_read_byte(&ok[0]);
    ht->humi_dec = DHT11_read_byte(&ok[1]);
    ht->temp_int = DHT11_read_byte(&ok[2]);
    ht->temp_dec = DHT11_read_byte(&ok[3]);
    ht->checksum = DHT11_read_byte(&ok[4]);

    if(!ok[0] || !ok[1] || !ok[2] || !ok[3] || !ok[4]){
        dbg_stage = 2;
        return 0;
    }

    /* 3. 校验和检查 */
    uint8_t sum = (uint8_t)(ht->humi_int + ht->humi_dec + ht->temp_int + ht->temp_dec);
    if(sum != ht->checksum){
        dbg_stage = 3;
        return 0;
    }

    dbg_stage = 4;
    return 1;
}
