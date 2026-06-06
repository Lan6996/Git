/**
  * @file    relay.h
  * @brief   继电器驱动头文件
  *          连接引脚: PB0
  */
#ifndef __relay_H
#define __relay_H

#include "stm32f10x.h"

/* 继电器引脚定义 */
#define RELAY_GPIO_PORT   GPIOB
#define RELAY_GPIO_PIN    GPIO_Pin_0
#define RELAY_GPIO_RCC    RCC_APB2Periph_GPIOB

/* 继电器操作宏 */
#define RELAY_ON    GPIO_SetBits(RELAY_GPIO_PORT, RELAY_GPIO_PIN)
#define RELAY_OFF   GPIO_ResetBits(RELAY_GPIO_PORT, RELAY_GPIO_PIN)

/* 函数声明 */
void RELAY_Init(void);

#endif /* __relay_H */

