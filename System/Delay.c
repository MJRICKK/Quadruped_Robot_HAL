/**
  ******************************************************************************
  * @file    Delay.c
  * @brief   基于Cortex-M3内核DWT(Data Watchpoint and Trace)硬件周期计数器的精确延时实现
  * @note    在HAL库架构下，SysTick定时器需固定维持1ms中断以驱动HAL_IncTick()系统时基；
  *          本模块通过72MHz内核DWT->CYCCNT周期计数器实现与原版标准库SysTick延时完全一致的
  *          微秒/毫秒/秒级精确延时，既保证了启动动画时长与主循环节拍100%一致，又避免破坏HAL时基。
  ******************************************************************************
  */

#include "Delay.h"

/**
  * @brief  初始化并启动Cortex-M3内核DWT 32位硬件周期计数器
  * @note   操作CMSIS内核调试寄存器：
  *         1. CoreDebug->DEMCR 置位 TRCENA_Msk 开启跟踪与DWT外设模块访问权限
  *         2. DWT->CYCCNT 清零周期计数初值
  *         3. DWT->CTRL 置位 CYCCNTENA_Msk 启动每个HCLK(72MHz)递增1次的硬件计数器
  * @param  无
  * @retval 无
  */
void Delay_Init(void)
{
    if ((DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) == 0U)
    {
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
        DWT->CYCCNT = 0U;
        DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    }
}

/**
  * @brief  微秒级精确延时函数
  * @note   内部调用 HAL_RCC_GetHCLKFreq() 动态获取当前CPU主频(72000000Hz)，
  *         换算出每微秒对应的时钟周期数(72个周期/us)，利用无符号32位减法自动处理计数器回绕
  * @param  xus 延时微秒数（72MHz下单次支持0~59652323us）
  * @retval 无
  */
void Delay_us(uint32_t xus)
{
    uint32_t startTick;
    uint32_t delayTicks;

    if ((DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk) == 0U)
    {
        Delay_Init();
    }

    startTick = DWT->CYCCNT;
    delayTicks = xus * (HAL_RCC_GetHCLKFreq() / 1000000U);

    while ((DWT->CYCCNT - startTick) < delayTicks)
    {
    }
}

/**
  * @brief  毫秒级精确延时函数（逐毫秒调用Delay_us(1000)，与原版时序严格一致）
  * @param  xms 延时毫秒数（范围：0~4294967295）
  * @retval 无
  */
void Delay_ms(uint32_t xms)
{
    while (xms--)
    {
        Delay_us(1000U);
    }
}

/**
  * @brief  秒级精确延时函数（逐秒调用Delay_ms(1000)）
  * @param  xs 延时秒数（范围：0~4294967295）
  * @retval 无
  */
void Delay_s(uint32_t xs)
{
    while (xs--)
    {
        Delay_ms(1000U);
    }
}
