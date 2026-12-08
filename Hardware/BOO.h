/**
  ******************************************************************************
  * @file    BOO.h
  * @brief   板载有源蜂鸣器驱动模块头文件（PB6经SS8550 PNP三极管低电平触发）
  ******************************************************************************
  */

#ifndef __BOO_H
#define __BOO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
  * @brief  蜂鸣器初始化并默认置为关闭状态
  * @param  无
  * @retval 无
  */
void BOO_Init(void);

/**
  * @brief  关闭蜂鸣器鸣响（PB6输出高电平）
  * @param  无
  * @retval 无
  */
void BOO_OFF(void);

/**
  * @brief  开启蜂鸣器鸣响（PB6输出低电平）
  * @param  无
  * @retval 无
  */
void BOO_ON(void);

#ifdef __cplusplus
}
#endif

#endif /* __BOO_H */
