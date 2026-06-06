/**
  * @file    dht11.h
  * @brief   DHT11温湿度传感器驱动头文件
  *          DATA引脚: PC3
  */
#ifndef _DHT11_H
#define _DHT11_H

#include "stm32f10x.h"

/* DHT11引脚定义 */
#define DHT11_GPIO_PORT   GPIOC
#define DHT11_GPIO_PIN    GPIO_Pin_3

/* 函数声明 */
uint8_t DHT11_GetData(GPIO_TypeDef *GPIOx, uint32_t PINx);
float   DHT11_GetTemperature(GPIO_TypeDef *GPIOx, uint32_t PINx);
float   DHT11_GetHumidity(GPIO_TypeDef *GPIOx, uint32_t PINx);

#endif /* _DHT11_H */
