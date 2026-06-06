/**
  * @file    hc_sr501.c
  * @brief   人体红外感应传感器 (HC-SR501) 驱动
  *          连接引脚: PA2（浮空输入）
  */
#include "hc_sr501.h"

/**
  * @brief  初始化HC-SR501引脚为浮空输入
  */
void PIR_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    RCC_APB2PeriphClockCmd(PIR_GPIO_RCC, ENABLE);

    GPIO_InitStruct.GPIO_Pin   = PIR_GPIO_PIN;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
    GPIO_Init(PIR_GPIO_PORT, &GPIO_InitStruct);
}

/**
  * @brief  读取人体检测状态
  * @retval 1: 有人    0: 无人
  */
uint8_t PIR_Read(void)
{
    if (GPIO_ReadInputDataBit(PIR_GPIO_PORT, PIR_GPIO_PIN) == SET)
        return 1;
    else
        return 0;
}
