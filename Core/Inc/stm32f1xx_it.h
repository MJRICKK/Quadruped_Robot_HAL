/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f1xx_it.h
  * @brief   Cortex-M3内核异常与外设中断服务函数声明头文件
  ******************************************************************************
  */
/* USER CODE END Header */

#ifndef __STM32F1xx_IT_H
#define __STM32F1xx_IT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Exported functions prototypes ---------------------------------------------*/
void NMI_Handler(void);        /*!< 不可屏蔽中断服务函数 */
void HardFault_Handler(void);  /*!< 硬件错误异常中断服务函数 */
void MemManage_Handler(void);  /*!< 内存管理错误异常中断服务函数 */
void BusFault_Handler(void);   /*!< 总线访问错误异常中断服务函数 */
void UsageFault_Handler(void); /*!< 用法错误异常中断服务函数 */
void SVC_Handler(void);        /*!< 系统服务调用(SVCall)中断服务函数 */
void DebugMon_Handler(void);   /*!< 调试监视器异常中断服务函数 */
void PendSV_Handler(void);     /*!< 可挂起系统调用(PendSV)中断服务函数 */
void SysTick_Handler(void);    /*!< SysTick系统滴答定时器1ms中断服务函数 */
void USART1_IRQHandler(void);  /*!< USART1蓝牙串口全局中断服务函数 */
/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

#ifdef __cplusplus
}
#endif

#endif /* __STM32F1xx_IT_H */
