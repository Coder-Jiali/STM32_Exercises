#ifndef DHT11_H
#define DHT11_H

#include <stdint.h>
#include "../Core/stm32f10x.h"
#include "../Lib/delay.h"
#include "./gpio.h"

/*  配置DHT11的GPIO端口和引脚  */
#define DHT11_GPIO      GPIOA
#define DHT11_DATA_PIN  0

/* 等待电平变化的超时循环次数（够用即可，不要太大以免拖慢时序） */
#define DHT11_TIMEOUT        200000UL

/*
 * 0/1 位判别阈值（软件循环计数）。
 * 72MHz 下实测：0 位高电平约 26~28us，1 位约 70us，
 * 循环计数会明显分成两簇，阈值取两簇中间值。
 * 若主频/优化等级变化，先用 dbg_ticks[40] 观察再调。
 */
#define DHT11_THRESHOLD      120  // 注意：阈值基于当前主频与优化等级实测，若换环境或芯片需用 dbg_ticks 重新校准

/* 温湿度数据结构：DHT11 一帧 5 字节 */
typedef struct {
    uint8_t humi_int;    /* 湿度整数部分 */
    uint8_t humi_dec;    /* 湿度小数部分 */
    uint8_t temp_int;    /* 温度整数部分 */
    uint8_t temp_dec;    /* 温度小数部分 */
    uint8_t checksum;    /* 校验和 */
} Humi_temp;


/* 调试信息（可在 Keil 调试器 Watch 窗口观察） */
// extern volatile uint32_t dbg_ticks[40];   /* 40 位高电平循环计数值 */
// extern volatile uint8_t  dbg_idx;         /* 已记录位数 */
// extern volatile uint8_t  dbg_stage;       /* 1:启动失败 2:读位失败 3:校验失败 4:成功 */


void DHT11_init_GPIO(void);
uint8_t DHT11_start_up(void);
uint8_t DHT11_read_byte(uint8_t *ok);
uint8_t DHT11_read_humi_temp_data(Humi_temp* ht);

#endif
