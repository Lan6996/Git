/**
  ******************************************************************************
  * @file    main.c
  * @author  
  * @brief   DHT11温湿度检测 + OLED屏显示 + 继电器控制 + 人体红外感应开关 + USART蓝牙/WIFI控制
  *          基于STM32F103标准外设库
  ******************************************************************************
  */

#include "stm32f10x.h"
#include "stdio.h"
#include "delay.h"
#include "bsp_gpio.h"
#include "bsp_usart.h"
#include "hc_sr501.h"
#include "relay.h"
#include "oled.h"
#include <stm32f10x_usart.h>

/**
  * @brief  USART1 printf重定向
  */
int fputc(int ch, FILE *p)
{
    USART_SendData(USART1, (uint8_t)ch);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    return ch;
}

/**
  * @brief  主函数
  */
int main(void)
{
    /* 初始化OLED显示屏 */
    OLED_Init();
    
    /* 初始化GPIO（含USART1） */
    GPIO_Init_All();
    
    /* 初始化人体红外传感器 */
    PIR_Init();
    
    /* 初始化继电器 */
    RELAY_Init();
    
    /* 获取初始数据并显示 */
    USART_Get_Initial_Data();
    
    /* 主循环 */
    while (1)
    {
        /* 检测USART接收命令（蓝牙/WIFI控制） */
        USART_Check_Cmd();
        
        /* 读取人体红外感应状态 */
        if (PIR_Read() == 1)
        {
            /* 有人 - 继电器吸合（打开LED） */
            RELAY_ON;
            Delay_ms(200);
        }
        else
        {
            /* 无人 - 继电器断开（关闭LED） */
            RELAY_OFF;
            Delay_ms(200);
        }
    }
}
