/**
  * @file    dht11.c
  * @brief   DHT11温湿度传感器驱动实现
  *          DATA引脚: PC3
  *          采用粗略延时方式，可根据需要替换为TIM精确延时
  */
#include "dht11.h"
#include "delay.h"

/* DHT11返回状态 */
#define DHT11_OK  0
#define DHT11_ERR 1

/* 读取的结构体 */
typedef struct
{
    float Temperature;
    float Humidity;
} DHT11_Data_TypeDef;

static DHT11_Data_TypeDef xDHT11;

static GPIO_TypeDef *DHT11_GPIOx = NULL;
static uint32_t      DHT11_PINx  = 0;

#define DHT11_BUS_HIGH   (DHT11_GPIOx->BSRR = (uint32_t)DHT11_PINx)
#define DHT11_BUS_LOW    (DHT11_GPIOx->BSRR = ((uint32_t)DHT11_PINx) << 16)
#define DHT11_BUS_READ   ((DHT11_GPIOx->IDR & DHT11_PINx) ? 1 : 0)

/**
  * @brief  粗略延时函数
  */
static void dht11_delay_us(uint32_t us)
{
    while (us--)
    {
        uint16_t i = 7;
        while (i--);
    }
}

static void dht11_delay_ms(uint32_t ms)
{
    while (ms--)
    {
        uint32_t i = 12000;
        while (i--);
    }
}

static void DHT11_Mode_Out(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin   = DHT11_PINx;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_GPIOx, &GPIO_InitStructure);
}

static void DHT11_Mode_In(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin   = DHT11_PINx;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT11_GPIOx, &GPIO_InitStructure);
}

/**
  * @brief  从DHT11读取一个字节（MSB先行）
  */
static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, byte = 0;

    for (i = 0; i < 8; i++)
    {
        /* 等待50us低电平起始信号结束 */
        while (!DHT11_BUS_READ);
        /* 延时28us判断：高电平=1，低电平=0 */
        dht11_delay_us(28);
        if (DHT11_BUS_READ)
        {
            /* 等待数据线变低 */
            while (DHT11_BUS_READ);
            byte = (byte << 1) | 1;
        }
        else
        {
            byte = (byte << 1) | 0;
        }
    }
    return byte;
}

/**
  * @brief  从DHT11读取一次完整数据
  */
uint8_t DHT11_GetData(GPIO_TypeDef *GPIOx, uint32_t PINx)
{
    uint8_t raw[5];
    uint8_t i;

    DHT11_GPIOx = GPIOx;
    DHT11_PINx  = PINx;

    /* 使能对应端口时钟 */
    if (GPIOx == GPIOA)  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,  ENABLE);
    if (GPIOx == GPIOB)  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,  ENABLE);
    if (GPIOx == GPIOC)  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,  ENABLE);
    if (GPIOx == GPIOD)  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD,  ENABLE);

    /* 主机拉低至少18ms发送起始信号 */
    DHT11_Mode_Out();
    DHT11_BUS_LOW;
    dht11_delay_ms(20);
    DHT11_BUS_HIGH;
    dht11_delay_us(30);

    /* 切换为输入，等待DHT11响应 */
    DHT11_Mode_In();
    /* DHT11拉低80us */
    while (DHT11_BUS_READ);
    /* DHT11拉高80us */
    while (!DHT11_BUS_READ);

    /* 读取40bit数据 */
    for (i = 0; i < 5; i++)
    {
        raw[i] = DHT11_ReadByte();
    }

    /* 校验和 */
    if (raw[4] == (raw[0] + raw[1] + raw[2] + raw[3]))
    {
        xDHT11.Humidity    = (float)raw[0];
        xDHT11.Temperature = (float)raw[2];
        return DHT11_OK;
    }
    return DHT11_ERR;
}

/**
  * @brief  获取温度值
  */
float DHT11_GetTemperature(GPIO_TypeDef *GPIOx, uint32_t PINx)
{
    DHT11_GetData(GPIOx, PINx);
    return xDHT11.Temperature;
}

/**
  * @brief  获取湿度值
  */
float DHT11_GetHumidity(GPIO_TypeDef *GPIOx, uint32_t PINx)
{
    DHT11_GetData(GPIOx, PINx);
    return xDHT11.Humidity;
}
