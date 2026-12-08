/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    tim.h
  * @brief   TIM1/TIM2/TIM3 定时器50Hz舵机PWM底层配置头文件
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __TIM_H__
#define __TIM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern TIM_HandleTypeDef htim1; /*!< TIM1高级定时器句柄（扩展舵机9: PA8、舵机10: PA11） */
extern TIM_HandleTypeDef htim2; /*!< TIM2通用定时器句柄（上臂舵机1~4: PA0~PA3） */
extern TIM_HandleTypeDef htim3; /*!< TIM3通用定时器句柄（小腿舵机5~8: PA6~PA7, PB0~PB1） */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
  * @brief  初始化TIM1高级定时器为50Hz(20ms周期)PWM输出模式（CH1、CH4）
  * @param  无
  * @retval 无
  */
void MX_TIM1_Init(void);

/**
  * @brief  初始化TIM2通用定时器为50Hz(20ms周期)PWM输出模式（CH1~CH4）
  * @param  无
  * @retval 无
  */
void MX_TIM2_Init(void);

/**
  * @brief  初始化TIM3通用定时器为50Hz(20ms周期)PWM输出模式（CH1~CH4）
  * @param  无
  * @retval 无
  */
void MX_TIM3_Init(void);

/**
  * @brief  定时器PWM输出通道对应GPIO复用推挽引脚初始化函数
  * @param  timHandle 指向定时器句柄(htim1/htim2/htim3)的指针
  * @retval 无
  */
void HAL_TIM_MspPostInit(TIM_HandleTypeDef* timHandle);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __TIM_H__ */
