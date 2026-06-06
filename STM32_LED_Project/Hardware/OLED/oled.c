/**
  * @file    oled.c
  * @brief   OLED 0.96寸 SSD1306 I2C驱动实现（软件模拟I2C）
  */
#include "oled.h"
#include "OLEDFont.h"
#include "delay.h"

/* 软件模拟I2C延时 */
static void I2C_Delay(void)
{
    Delay_us(5);
}

/**
  * @brief  I2C起始信号
  */
static void I2C_Start(void)
{
    OLED_SDA_OUT();
    OLED_SDA_Write(1);
    OLED_SCL_Write(1);
    I2C_Delay();
    OLED_SDA_Write(0);
    I2C_Delay();
    OLED_SCL_Write(0);
    I2C_Delay();
}

/**
  * @brief  I2C停止信号
  */
static void I2C_Stop(void)
{
    OLED_SDA_OUT();
    OLED_SDA_Write(0);
    OLED_SCL_Write(1);
    I2C_Delay();
    OLED_SDA_Write(1);
    I2C_Delay();
}

/**
  * @brief  I2C等待ACK
  */
static uint8_t I2C_WaitAck(void)
{
    uint8_t retry = 0;
    OLED_SDA_IN();
    OLED_SCL_Write(1);
    I2C_Delay();
    while (OLED_SDA_Read())
    {
        retry++;
        if (retry > 250)
        {
            OLED_SCL_Write(0);
            I2C_Stop();
            return 1;
        }
    }
    OLED_SCL_Write(0);
    I2C_Delay();
    OLED_SDA_OUT();
    return 0;
}

/**
  * @brief  I2C发送一个字节
  */
static void I2C_SendByte(uint8_t byte)
{
    uint8_t i;
    OLED_SDA_OUT();
    for (i = 0; i < 8; i++)
    {
        if (byte & 0x80)
            OLED_SDA_Write(1);
        else
            OLED_SDA_Write(0);
        I2C_Delay();
        OLED_SCL_Write(1);
        I2C_Delay();
        OLED_SCL_Write(0);
        I2C_Delay();
        byte <<= 1;
    }
}

/**
  * @brief  发送OLED命令/数据
  */
void OLED_SendByte(uint8_t dat, uint8_t cmd)
{
    I2C_Start();
    I2C_SendByte(OLED_ADDR);
    I2C_WaitAck();
    I2C_SendByte(cmd ? 0x40 : 0x00);
    I2C_WaitAck();
    I2C_SendByte(dat);
    I2C_WaitAck();
    I2C_Stop();
}

/**
  * @brief  设置光标位置
  */
void OLED_SetCursor(uint8_t col, uint8_t row)
{
    uint8_t col_map[] = { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10 };
    uint8_t row_map[] = { 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7 };
    OLED_SendByte(row_map[row], 0);
    OLED_SendByte(col_map[col] & 0x0F, 0);
    OLED_SendByte(col_map[col] >> 4, 0);
}

/**
  * @brief  显示一个16x16字符
  */
void OLED_ShowChar(uint8_t col, uint8_t row, char ch)
{
    uint8_t i, j;
    uint16_t offset;
    int ascii = ch - ' ';

    if (ascii < 0 || ascii > 95) return;

    offset = ascii * 32;
    OLED_SetCursor(col, row);
    for (i = 0; i < 16; i++)
    {
        OLED_SendByte(HZ16[ offset + i ], 1);
    }
    OLED_SetCursor(col, row + 1);
    for (i = 0; i < 16; i++)
    {
        OLED_SendByte(HZ16[ offset + i + 16 ], 1);
    }
}

/**
  * @brief  显示字符串
  */
void OLED_ShowString(uint8_t col, uint8_t row, uint8_t *str)
{
    while (*str != '\0')
    {
        OLED_ShowChar(col, row, *str);
        col += 2;
        if (col > 15)
        {
            col = 0;
            row++;
        }
        str++;
    }
}

/**
  * @brief  全屏填充
  */
void OLED_Fill(uint8_t fill_data)
{
    uint8_t i, j;
    for (i = 0; i < 8; i++)
    {
        OLED_SetCursor(0, i);
        for (j = 0; j < 128; j++)
        {
            OLED_SendByte(fill_data, 1);
        }
    }
}

/**
  * @brief  清屏
  */
void OLED_Clear(void)
{
    OLED_Fill(0x00);
}

/**
  * @brief  更新显存到OLED
  */
void OLED_Update(void)
{
    OLED_Fill(0x00);
}

/**
  * @brief  OLED初始化（SSD1306）
  */
void OLED_Init(void)
{
    /* 使能GPIO时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    /* SDA默认输出高 */
    OLED_SDA_OUT();
    OLED_SDA_Write(1);
    OLED_SCL_Write(1);
    Delay_ms(100);

    /* SSD1306初始化命令序列 */
    OLED_SendByte(0xAE, 0); /* Display OFF */
    Delay_ms(10);
    OLED_SendByte(0xD5, 0); /* Set Display Clock */
    OLED_SendByte(0x80, 1);
    OLED_SendByte(0xA8, 0); /* Set Multiplex Ratio */
    OLED_SendByte(0x3F, 1); /* 1/16 */
    OLED_SendByte(0xD3, 0); /* Set Display Offset */
    OLED_SendByte(0x00, 1);
    OLED_SendByte(0x40, 0); /* Set Display Start Line */
    OLED_SendByte(0x8D, 0); /* Enable Charge Pump */
    OLED_SendByte(0x14, 1);
    OLED_SendByte(0x20, 0); /* Set Memory Addressing Mode */
    OLED_SendByte(0x00, 1); /* Horizontal mode */
    OLED_SendByte(0xA1, 0); /* Set Segment Re-map */
    OLED_SendByte(0xC8, 0); /* COM Scan Direction */
    OLED_SendByte(0xDA, 0); /* Set COM Pin Config */
    OLED_SendByte(0x12, 1);
    OLED_SendByte(0x81, 0); /* Set Contrast */
    OLED_SendByte(0xCF, 1);
    OLED_SendByte(0xA4, 0); /* Resume to RAM */
    OLED_SendByte(0xA6, 0); /* Normal Display */
    OLED_SendByte(0xAF, 0); /* Display ON */
    Delay_ms(10);
    OLED_Clear();
}
