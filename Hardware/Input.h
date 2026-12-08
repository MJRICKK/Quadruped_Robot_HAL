/**
  ******************************************************************************
  * @file    Input.h
  * @brief   外部按键/红外对管传感器数字输入检测模块头文件（PA5、PB5、PB13）
  ******************************************************************************
  */

#ifndef __INPUT_H
#define __INPUT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
  * @brief  初始化外部数字输入引脚（PA5、PB5、PB13上拉输入）
  * @param  无
  * @retval 无
  */
void Input_Init(void);

/**
  * @brief  读取PA5输入触发编号（带20ms软件消抖）
  * @param  无
  * @retval uint8_t 输入键值：0=无触发，1=PA5低电平触发并释放
  */
uint8_t Input_GetNum(void);

#ifdef __cplusplus
}
#endif

#endif /* __INPUT_H */
