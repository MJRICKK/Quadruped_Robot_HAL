/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.h
  * @brief   GPIO通用输入输出端口初始化模块头文件
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
  * @brief  初始化所有通用GPIO引脚（LED、蜂鸣器、超声波Trig/Echo、OLED软件I2C、扩展输入）
  * @param  无
  * @retval 无
  */
void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /* __GPIO_H__ */
