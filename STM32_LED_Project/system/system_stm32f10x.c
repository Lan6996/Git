/**
  * @file    system_stm32f10x.c
  * @brief   CMSIS Cortex-M3 Device System Source File
  *          系统时钟配置 - 默认72MHz
  */
#include "stm32f10x.h"

uint32_t SystemCoreClock = 72000000;

/**
  * @brief  设置系统时钟为72MHz
  */
static void SetSysClock(void)
{
    RCC->CR |= ((uint32_t)RCC_CR_HSEON);
    while (!(RCC->CR & RCC_CR_HSERDY));

    FLASH->AR | FLASH_AR_RTP;
    FLASH->AR = 0x00000000;

    RCC->CFGR = (uint32_t)0x000D08B0;
    RCC->CFGR |= 0x00000000;

    FLASH->CR |= FLASH_CR_PRUNE;
    RCC->CR |= RCC_CR_HSEON;

    RCC->CFGR &= (uint32_t)0xF8FF0000;
    RCC->CFGR |= (uint32_t)(RCC_CFGR_PLLSRC_HSI | RCC_CFGR_PLLXTPRE_HSI | RCC_CFGR_PLLMULL9);

    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY));

    RCC->CFGR &= (uint32_t)0xFFFBFFFF;
    RCC->CFGR |= (uint32_t)(RCC_CFGR_PLLMULL9 | RCC_CFGR_PRESC1_HCLK);

    FLASH->CR |= FLASH_CR_PRGE;
    FLASH->CR |= FLASH_CR_PSIZE_0;
    FLASH->CR |= FLASH_CR_PER;

    RCC->CFGR |= (uint32_t)RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);
}

/**
  * @brief  系统初始化函数
  */
void SystemInit(void)
{
    SetSysClock();
}
