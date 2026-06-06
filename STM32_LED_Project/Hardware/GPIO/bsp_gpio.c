/**
  * @file    bsp_gpio.c
  * @brief   GPIO初始化 - USART1(PC5 LED/PA7蜂鸣器)
  */
#include "bsp_gpio.h"
#include <stm32f10x_rcc.h>
#include <stm32f10x_gpio.h>

/**
  * @brief  系统时钟配置
  */
void RCC_Cfg(void)
{
    /* 使能相关GPIO时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);
    /* 使能USART1时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    /* 使能复用功能时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
}

/**
  * @brief  GPIO引脚配置
  */
void GPIO_Cfg(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* ===== USART1 TX: PA9 复用推挽输出 ===== */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ===== USART1 RX: PA10 浮空输入 ===== */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* ===== PC5: LED 推挽输出 ===== */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    /* ===== PA7: 蜂鸣器 推挽输出 ===== */
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/**
  * @brief  GPIO综合初始化（时钟+引脚+初始电平）
  */
void GPIO_Init_All(void)
{
    RCC_Cfg();
    GPIO_Cfg();

    /* LED初始关闭 */
    GPIO_SetBits(GPIOC, GPIO_Pin_5);
    /* 蜂鸣器初始关闭 */
    GPIO_SetBits(GPIOA, GPIO_Pin_7);
    /* 继电器初始关闭 */
    RELAY_OFF;
}
