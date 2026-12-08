/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f1xx_hal_msp.c
  * @brief   HAL库全局MSP（MCU Support Package）底层初始化文件
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  初始化全局MCU底层支持包（由HAL_Init自动调用）
  * @note   内部调用的HAL库API说明：
  *         1. __HAL_RCC_AFIO_CLK_ENABLE()：使能复用功能IO(AFIO)时钟，引脚重映射必须先开启此时钟
  *         2. __HAL_RCC_PWR_CLK_ENABLE()：使能电源控制接口(PWR)时钟
  *         3. __HAL_AFIO_REMAP_SWJ_NOJTAG()：关闭JTAG调试端口并保留SWD两线调试（PA13/PA14），
  *            从而释放原本被JTDI占用的PA15引脚供LED2正常作为通用推挽输出控制
  * @param  无
  * @retval 无
  */
void HAL_MspInit(void)
{
  /* USER CODE BEGIN MspInit 0 */

  /* USER CODE END MspInit 0 */

  __HAL_RCC_AFIO_CLK_ENABLE();
  __HAL_RCC_PWR_CLK_ENABLE();

  /* 禁用JTAG接口，仅保留SWD调试接口（释放PA15、PB3、PB4作为普通GPIO） */
  __HAL_AFIO_REMAP_SWJ_NOJTAG();

  /* USER CODE BEGIN MspInit 1 */

  /* USER CODE END MspInit 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
