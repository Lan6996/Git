/**
  * @file    bsp_gpio.h
  * @brief   GPIO初始化头文件 - PA9(TX)/PA10(RX)/PC5(LED)/PA7(蜂鸣器)
  */
#ifndef _BSP_GPIO_H
#define _BSP_GPIO_H

#include "stm32f10x.h"

/* 系统时钟与GPIO初始化 */
void RCC_Cfg(void);
/* GPIO初始化 */
void GPIO_Cfg(void);
/* 综合初始化入口 */
void GPIO_Init_All(void);

#endif /* _BSP_GPIO_H */
