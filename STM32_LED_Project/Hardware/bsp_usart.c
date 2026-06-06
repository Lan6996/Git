/**
  * @file    bsp_usart.c
  * @brief   USART1串口通信（9600bps）及DHT11温湿度数据采集与显示
  */
#include "bsp_usart.h"
#include "oled.h"
#include "delay.h"
#include "dht11.h"
#include <stdio.h>
#include <string.h>

/* 温湿度全局变量 */
static float temperature = 0.0f;
static float humidity    = 0.0f;
static char  buff[20];

/**
  * @brief  USART1配置（9600, 8N1）
  */
void USART_Cfg(void)
{
    USART_InitTypeDef USART_InitStructure;

    USART_InitStructure.USART_BaudRate            = 9600;
    USART_InitStructure.USART_WordLength          = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits            = USART_StopBits_1;
    USART_InitStructure.USART_Parity              = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;

    USART_Init(USART1, &USART_InitStructure);
    USART_Cmd(USART1, ENABLE);
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    USART_ClearFlag(USART1, USART_FLAG_TC);
}

/**
  * @brief  通过串口发送温湿度数据
  */
void USART_Send_Data(void)
{
    uint8_t len = strlen(buff);
    uint8_t h;
    for (h = 0; h < len; h++)
    {
        USART_SendData(USART1, (uint8_t)buff[h]);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    }
}

/**
  * @brief  读取DHT11温湿度值并显示到OLED
  */
void Get_DHT11_Data(void)
{
    temperature = DHT11_GetTemperature(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    humidity    = DHT11_GetHumidity(DHT11_GPIO_PORT, DHT11_GPIO_PIN);
    sprintf(buff, "T:%0.1f H:%0.1f", temperature, humidity);
    OLED_ShowString(5, 3, (uint8_t *)buff);
}

/**
  * @brief  检查USART1接收缓冲区，解析控制命令
  *         'a' -> LED开启    'b' -> LED关闭
  */
void USART_Check_Cmd(void)
{
    uint8_t cmd;
    if (USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == SET)
    {
        USART_ClearFlag(USART1, USART_FLAG_RXNE);
        cmd = USART_ReceiveData(USART1);
        if (cmd == 'a')
        {
            GPIO_ResetBits(GPIOC, GPIO_Pin_5); /* LED ON */
        }
        else if (cmd == 'b')
        {
            GPIO_SetBits(GPIOC, GPIO_Pin_5);   /* LED OFF */
        }
    }
}

/**
  * @brief  初始化入口：配置USART + 读取DHT11 + 发送初始数据
  */
void USART_Get_Initial_Data(void)
{
    USART_Cfg();
    Get_DHT11_Data();  /* 先读取DHT11数据 */
    USART_Send_Data(); /* 再发送格式化后的数据 */
}
