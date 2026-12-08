/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   USART1蓝牙串口底层配置、GPIO引脚初始化及NVIC中断配置
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "usart.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

UART_HandleTypeDef huart1;

/**
  * @brief  初始化USART1异步串口（波特率9600、8位数据位、无校验、1位停止位、收发双工）
  * @note   内部调用 HAL_UART_Init(&huart1) 配置波特率分频寄存器BRR与控制寄存器CR1~CR3，
  *         并自动回调 HAL_UART_MspInit() 完成PA9/PA10引脚及USART1_IRQn中断使能
  * @param  无
  * @retval 无
  */
void MX_USART1_UART_Init(void)
{
  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 9600;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */
}

/**
  * @brief  UART底层硬件支持包MSP初始化函数（由HAL_UART_Init自动回调）
  * @note   内部调用的HAL库API说明：
  *         1. __HAL_RCC_USART1_CLK_ENABLE()：使能APB2总线上的USART1外设时钟
  *         2. __HAL_RCC_GPIOA_CLK_ENABLE()：使能GPIOA端口时钟
  *         3. HAL_GPIO_Init()：将PA9(USART1_TX)配置为高速复用推挽输出，
  *            将PA10(USART1_RX)配置为内部上拉输入(GPIO_PULLUP)，防止蓝牙未插时引脚悬空误触发
  *         4. HAL_NVIC_SetPriority()：设置USART1中断抢占优先级为1，响应子优先级为1（与原版一致）
  *         5. HAL_NVIC_EnableIRQ()：在NVIC嵌套向量中断控制器中使能USART1全局中断通道
  * @param  uartHandle 正在初始化的UART句柄指针
  * @retval 无
  */
void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if (uartHandle->Instance == USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */
    __HAL_RCC_USART1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    /* PA9 ------> USART1_TX 复用推挽输出 */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* PA10 ------> USART1_RX 上拉输入（与原版GPIO_Mode_IPU一致） */
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 配置并使能 USART1 全局中断 */
    HAL_NVIC_SetPriority(USART1_IRQn, 1, 1);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
}

/**
  * @brief  UART底层硬件支持包MSP反初始化函数（关闭时钟、复位引脚并禁用中断）
  * @param  uartHandle 正在反初始化的UART句柄指针
  * @retval 无
  */
void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{
  if (uartHandle->Instance == USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    __HAL_RCC_USART1_CLK_DISABLE();
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9 | GPIO_PIN_10);
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
