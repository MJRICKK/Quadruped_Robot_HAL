/**
  ******************************************************************************
  * @file    Delay.h
  * @brief   基于Cortex-M3硬件DWT周期计数器的高精度延时模块头文件
  ******************************************************************************
  */

#ifndef __DELAY_H
#define __DELAY_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
  * @brief  初始化DWT硬件周期计数器
  * @param  无
  * @retval 无
  */
void Delay_Init(void);

/**
  * @brief  微秒级精确阻塞延时（不占用亦不破坏HAL库SysTick中断时基）
  * @param  xus 延时微秒数
  * @retval 无
  */
void Delay_us(uint32_t xus);

/**
  * @brief  毫秒级精确阻塞延时
  * @param  xms 延时毫秒数
  * @retval 无
  */
void Delay_ms(uint32_t xms);

/**
  * @brief  秒级精确阻塞延时
  * @param  xs 延时秒数
  * @retval 无
  */
void Delay_s(uint32_t xs);

#ifdef __cplusplus
}
#endif

#endif /* __DELAY_H */
