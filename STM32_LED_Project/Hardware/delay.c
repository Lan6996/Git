/**
  * @file    delay.c
  * @brief   延时函数实现 - 基于SysTick微秒级精确延时
  */
#include "delay.h"

/**
  * @brief  微秒级延时（SysTick）
  * @param  us: 延时时长（微秒），范围 0~233015
  */
void Delay_us(uint32_t us)
{
    SysTick->LOAD = 72 * us;       /* 设置重装值 (72MHz) */
    SysTick->VAL  = 0x00;          /* 清空当前计数值 */
    SysTick->CTRL = 0x00000005;    /* 时钟源HCLK，启动 */
    while (!(SysTick->CTRL & 0x00010000)); /* 等待计数到0 */
    SysTick->CTRL = 0x00000004;    /* 关闭定时器 */
}

/**
  * @brief  毫秒级延时
  * @param  ms: 延时时长（毫秒）
  */
void Delay_ms(uint32_t ms)
{
    while (ms--)
    {
        Delay_us(1000);
    }
}

/**
  * @brief  秒级延时
  * @param  s: 延时时长（秒）
  */
void Delay_s(uint32_t s)
{
    while (s--)
    {
        Delay_ms(1000);
    }
}
