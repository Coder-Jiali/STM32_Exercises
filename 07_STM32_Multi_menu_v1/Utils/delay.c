#include "../Core/stm32f10x.h"
#include "../Utils/delay.h"
/**
 * @file    delay.c
 * @brief   SysTick 精确延时（基于 72MHz 主频）
 * @note    适用于 Cortex-M3/M4 等内核，HCLK = 72MHz
 *          一个 SysTick 时钟周期 = 1/72 us ≈ 13.89 ns
 */

/* =====================================================================
 *  说明：SysTick 是 ARM Cortex-M 内核自带的 24 位递减计数器
 *  - LOAD : 重装载值寄存器（最大 0xFFFFFF，即 16777215）
 *  - VAL  : 当前计数值寄存器（写任意值可清零，读返回当前值）
 *  - CTRL : 控制与状态寄存器
 *      bit0  ENABLE    : 1=使能计数器
 *      bit1  TICKINT   : 1=计数到 0 时产生中断
 *      bit2  CLKSOURCE : 1=使用内核时钟(HCLK)，0=使用 HCLK/8
 *      bit16 COUNTFLAG : 1=自上次读取后计数到过 0（读 CTRL 自动清零）
 * ===================================================================== */

/* ---------------------------------------------------------------------
 *  delay_us : 微秒级延时
 *  @param us : 延时长度，单位 us（范围 1 ~ 65535）
 *  @note  当 us = 65535 时，LOAD = 72*65535-1 = 4,718,519，
 *         仍在 24 位范围内（最大 16,777,215），不会溢出。
 * --------------------------------------------------------------------- */
void delay_us(uint16_t us)
{
    /* 参数保护：us 为 0 时直接返回。
     * 若不判断，LOAD = 72*0 - 1 = 0xFFFFFFFF，会截断为 24 位 0xFFFFFF，
     * 导致约 233ms 的错误延时，甚至更久。 */
    if(us == 0) return;

    /* 1. 选择时钟源为内核时钟 HCLK（72MHz）
     *    CLKSOURCE=1 时，计数频率 = 72MHz，每个 tick = 1/72 us */
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;

    /* 2. 关闭 SysTick 中断
     *    延时采用轮询 COUNTFLAG，不依赖中断，防止中断服务程序干扰 */
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT;

    /* 3. 设置重装载值
     *    要延时 us 微秒，需要计 72*us 个时钟周期；
     *    递减计数器从 LOAD 数到 0 共 (LOAD+1) 个周期，
     *    故 LOAD = 72*us - 1。
     *    (uint32_t) 强转防止 72*us 在 16 位 int 平台上溢出。 */
    SysTick->LOAD = 72u * (uint32_t)us - 1;

    /* 4. 清零当前计数值
     *    确保计数器从 LOAD 开始干净地递减，
     *    避免上次残留的 VAL 影响本次计时。 */
    SysTick->VAL = 0;

    /* 5. 清除 COUNTFLAG 标志
     *    COUNTFLAG 是「读清零」位：读一次 CTRL 寄存器即自动清零。
     *    若不先清除，上次遗留的 COUNTFLAG=1 会让下面的 while 立即退出，
     *    导致延时被跳过（零延时 bug）。 */
    (void)SysTick->CTRL;

    /* 6. 使能计数器，开始倒计时 */
    SysTick->CTRL |= SysTick_CTRL_ENABLE;

    /* 7. 轮询等待计数到 0
     *    计数到 0 时硬件置 COUNTFLAG=1；
     *    while 条件中的 CTRL 读取也会顺便清零 COUNTFLAG，
     *    所以循环在检测到 1 后立即退出。 */
    while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG) == 0)
    {
        /* 空循环，等待 COUNTFLAG 置位 */
    }

    /* 8. 关闭计数器，停止 SysTick
     *    保持关闭状态，避免影响后续其他 SysTick 使用者（如 RTOS）。 */
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE;
}


/* ---------------------------------------------------------------------
 *  delay_ms : 毫秒级延时
 *  @param ms : 延时长度，单位 ms（范围 1 ~ 65535）
 *  @note  每次循环计时 1ms（LOAD = 72000-1），循环 ms 次。
 *         寄存器配置提取到循环外，减少重复操作与误差。
 * --------------------------------------------------------------------- */
void delay_ms(uint16_t ms)
{
    /* 参数保护：ms 为 0 时直接返回，避免无效循环 */
    if(ms == 0) return;

    /* 时钟源与中断配置只需设置一次，放到循环外减少开销 */
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE;   /* 时钟源 = HCLK (72MHz) */
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT;    /* 关闭 SysTick 中断 */

    /* 循环 ms 次，每次延时 1ms */
    while(ms--)
    {
        /* 1ms 需要 72000 个时钟周期，LOAD = 72000 - 1 */
        SysTick->LOAD = 72000 - 1;

        /* 清零当前计数值，保证从 LOAD 开始计数 */
        SysTick->VAL = 0;

        /* 读 CTRL 清除 COUNTFLAG，防止残留标志导致立即退出 */
        (void)SysTick->CTRL;

        /* 使能计数器，开始本次 1ms 倒计时 */
        SysTick->CTRL |= SysTick_CTRL_ENABLE;

        /* 轮询等待 1ms 计数完成（COUNTFLAG 置 1） */
        while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG) == 0)
        {
            /* 空循环等待 */
        }

        /* 关闭计数器，准备下一次循环或结束 */
        SysTick->CTRL &= ~SysTick_CTRL_ENABLE;
    }
}
