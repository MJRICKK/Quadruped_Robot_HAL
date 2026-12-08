/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.h
  * @brief   USART1蓝牙串口通信外设底层初始化头文件
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern UART_HandleTypeDef huart1; /*!< USART1外设全局控制句柄（连接HC-05蓝牙模块） */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

/**
  * @brief  初始化USART1为9600bps异步全双工串口通信模式
  * @param  无
  * @retval 无
  */
void MX_USART1_UART_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */
