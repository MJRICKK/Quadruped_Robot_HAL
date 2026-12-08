/**
  ******************************************************************************
  * @file    LED.h
  * @brief   双路板载LED状态指示灯驱动模块头文件（PA12=LED1，PA15=LED2，低电平点亮）
  ******************************************************************************
  */

#ifndef __LED_H
#define __LED_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
  * @brief  初始化LED1(PA12)与LED2(PA15)并默认熄灭
  * @param  无
  * @retval 无
  */
void LED_Init(void);

/**
  * @brief  点亮LED1（PA12输出低电平）
  * @param  无
  * @retval 无
  */
void LED1_ON(void);

/**
  * @brief  熄灭LED1（PA12输出高电平）
  * @param  无
  * @retval 无
  */
void LED1_OFF(void);

/**
  * @brief  点亮LED2（PA15输出低电平）
  * @param  无
  * @retval 无
  */
void LED2_ON(void);

/**
  * @brief  熄灭LED2（PA15输出高电平）
  * @param  无
  * @retval 无
  */
void LED2_OFF(void);

/**
  * @brief  启动双LED非阻塞交替闪烁状态机
  * @param  无
  * @retval 无
  */
void LED_StartBlink(void);

/**
  * @brief  停止双LED交替闪烁并同时熄灭两盏指示灯
  * @param  无
  * @retval 无
  */
void LED_StopBlink(void);

#ifdef __cplusplus
}
#endif

#endif /* __LED_H */
