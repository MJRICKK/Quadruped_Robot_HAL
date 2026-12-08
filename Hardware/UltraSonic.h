/**
  ******************************************************************************
  * @file    UltraSonic.h
  * @brief   HC-SR04超声波测距传感器驱动模块头文件（PB11=TRIG触发，PB10=ECHO回波）
  ******************************************************************************
  */

#ifndef __ULTRASONIC_H
#define __ULTRASONIC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
  * @brief  初始化HC-SR04超声波引脚状态与DWT高精度周期计数器
  * @param  无
  * @retval 无
  */
void UltraSonic_Init(void);

/**
  * @brief  触发一次HC-SR04超声波测距并返回障碍物距离（单位：cm）
  * @param  无
  * @retval float 实测距离值（单位：cm；若超时未检测到回波则返回400.0f表示前方无遮挡）
  */
float UltraSonic_GetDistance(void);

#ifdef __cplusplus
}
#endif

#endif /* __ULTRASONIC_H */
