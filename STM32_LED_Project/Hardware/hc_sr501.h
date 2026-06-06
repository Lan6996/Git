/**
  * @file    hc_sr501.h
  * @brief   人体红外感应传感器 (HC-SR501) 驱动头文件
  *          连接引脚: PA2
  */
#ifndef __HC_SR501_H
#define __HC_SR501_H

#include "stm32f10x.h"

/* HC-SR501 引脚定义 */
#define PIR_GPIO_PORT   GPIOA
#define PIR_GPIO_PIN    GPIO_Pin_2
#define PIR_GPIO_RCC    RCC_APB2Periph_GPIOA

/* 函数声明 */
void    PIR_Init(void);
uint8_t PIR_Read(void);

#endif /* __HC_SR501_H */
