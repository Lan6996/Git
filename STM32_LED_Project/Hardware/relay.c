/**
  * @file    relay.c
  * @brief   继电器驱动实现
  *          连接引脚: PB0（推挽输出，低电平断开）
  */
#include "relay.h"
#include <stm32f10x_gpio.h>

/**
  * @brief  初始化继电器控制引脚
  */
void RELAY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    RCC_APB2PeriphClockCmd(RELAY_GPIO_RCC, ENABLE);

    GPIO_InitStruct.GPIO_Pin   = RELAY_GPIO_PIN;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(RELAY_GPIO_PORT, &GPIO_InitStruct);

    /* 默认断开 */
    RELAY_OFF;
}
