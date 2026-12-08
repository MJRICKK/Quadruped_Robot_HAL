/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   GPIO通用输入输出端口配置实现（由STM32CubeMX配置对应生成）
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/**
  * @brief  初始化全工程所有通用GPIO端口时钟、默认输出电平与工作模式
  * @note   内部调用的HAL库API说明：
  *         1. __HAL_RCC_GPIOx_CLK_ENABLE()：开启GPIOD(外部晶振)、GPIOA与GPIOB挂载的APB2总线时钟
  *         2. HAL_GPIO_WritePin()：在引脚模式使能前预先写入安全初始电平，防止上电瞬间蜂鸣器误鸣或LED闪烁
  *         3. HAL_GPIO_Init()：根据GPIO_InitTypeDef结构体配置引脚输入/推挽输出/开漏输出模式、上下拉与翻转速度
  * @param  无
  * @retval 无
  */
void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* 开启 GPIOD（外部晶振引脚）、GPIOA、GPIOB 端口时钟 */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* 预设 PA12(LED1)、PA15(LED2) 初始输出高电平（低电平点亮，初始保持熄灭） */
  HAL_GPIO_WritePin(GPIOA, LED1_Pin | LED2_Pin, GPIO_PIN_SET);

  /* 预设 PB11(超声波TRIG) 初始输出低电平（防止上电误触发测距脉冲） */
  HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_RESET);

  /* 预设 PB6(蜂鸣器BOO) 高电平关闭，PB8(OLED_SCL)、PB9(OLED_SDA) 高电平释放软件I2C总线 */
  HAL_GPIO_WritePin(GPIOB, BOO_Pin | OLED_SCL_Pin | OLED_SDA_Pin, GPIO_PIN_SET);

  /* 配置 PA5(KEY1) 为内部上拉输入模式 */
  GPIO_InitStruct.Pin = KEY1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(KEY1_GPIO_Port, &GPIO_InitStruct);

  /* 配置 PA12(LED1)、PA15(LED2) 为高速推挽输出模式（50MHz） */
  GPIO_InitStruct.Pin = LED1_Pin | LED2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* 配置 PB10(超声波ECHO)、PB5(KEY2)、PB13(KEY3) 为内部上拉输入模式 */
  GPIO_InitStruct.Pin = ECHO_Pin | KEY2_Pin | KEY3_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* 配置 PB11(超声波TRIG)、PB6(蜂鸣器BOO) 为高速推挽输出模式（50MHz） */
  GPIO_InitStruct.Pin = TRIG_Pin | BOO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* 配置 PB8(OLED_SCL)、PB9(OLED_SDA) 为高速开漏输出模式（50MHz），用于软件模拟I2C协议 */
  GPIO_InitStruct.Pin = OLED_SCL_Pin | OLED_SDA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* USER CODE BEGIN 2 */

/* USER CODE END 2 */
