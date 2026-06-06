/**
  * @file    bsp_usart.h
  * @brief   USART串口通信及DHT11数据处理头文件
  */
#ifndef _BSP_USART_H
#define _BSP_USART_H

#include "stm32f10x.h"

/* 函数声明 */
void  USART_Cfg(void);
void  USART_Get_Initial_Data(void);
void  USART_Send_Data(void);
void  USART_Check_Cmd(void);

#endif /* _BSP_USART_H */
