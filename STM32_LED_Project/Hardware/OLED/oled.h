/**
  * @file    oled.h
  * @brief   OLED显示屏(0.96寸I2C SSD1306)驱动头文件
  */
#ifndef _OLED_H
#define _OLED_H

#include "stm32f10x.h"

/* ===== I2C引脚定义（使用软件模拟I2C）===== */
#define OLED_SCL_Port   GPIOB
#define OLED_SCL_Pin    GPIO_Pin_6
#define OLED_SDA_Port   GPIOB
#define OLED_SDA_Pin    GPIO_Pin_7

/* SDA操作宏 */
#define OLED_SDA_OUT()  do { \
    GPIO_InitTypeDef g; \
    g.GPIO_Pin = OLED_SDA_Pin; g.GPIO_Mode = GPIO_Mode_Out_PP; g.GPIO_Speed = GPIO_Speed_50MHz; \
    GPIO_Init(OLED_SDA_Port, &g); \
} while(0)
#define OLED_SDA_IN()  do { \
    GPIO_InitTypeDef g; \
    g.GPIO_Pin = OLED_SDA_Pin; g.GPIO_Mode = GPIO_Mode_IPU; g.GPIO_Speed = GPIO_Speed_50MHz; \
    GPIO_Init(OLED_SDA_Port, &g); \
} while(0)
#define OLED_SDA_Write(val)  do { \
    if(val) OLED_SDA_Port->BSRR = OLED_SDA_Pin; \
    else    OLED_SDA_Port->BRR = OLED_SDA_Pin; \
} while(0)
#define OLED_SDA_Read()  ((OLED_SDA_Port->IDR & OLED_SDA_Pin) ? 1 : 0)
#define OLED_SCL_Write(val)  do { \
    if(val) OLED_SCL_Port->BSRR = OLED_SCL_Pin; \
    else    OLED_SCL_Port->BRR = OLED_SCL_Pin; \
} while(0)

/* OLED地址 */
#define OLED_ADDR  0x78

/* 函数声明 */
void OLED_Init(void);
void OLED_SetCursor(uint8_t col, uint8_t row);
void OLED_SendByte(uint8_t dat, uint8_t cmd);
void OLED_ShowChar(uint8_t col, uint8_t row, char ch);
void OLED_ShowString(uint8_t col, uint8_t row, uint8_t *str);
void OLED_Fill(uint8_t fill_data);
void OLED_Clear(void);
void OLED_Update(void);

#endif /* _OLED_H */
