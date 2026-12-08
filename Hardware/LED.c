/**
  ******************************************************************************
  * @file    LED.c
  * @brief   双路板载LED状态指示灯HAL库驱动实现
  ******************************************************************************
  */

#include "LED.h"

extern volatile uint8_t LED_State;     /*!< 引用main.c中定义的LED闪烁状态标志 */
extern volatile uint16_t LED_DelayCnt; /*!< 引用main.c中定义的LED闪烁节拍计数器 */

/**
  * @brief  初始化LED1(PA12)与LED2(PA15)输出状态为高电平熄灭
  * @note   JTAG禁用重映射(__HAL_AFIO_REMAP_SWJ_NOJTAG)已在HAL_MspInit()中执行以释放PA15，
  *         GPIO推挽输出模式已在MX_GPIO_Init()中初始化；此处调用 HAL_GPIO_WritePin() 确保两灯默认熄灭
  * @param  无
  * @retval 无
  */
void LED_Init(void)
{
    HAL_GPIO_WritePin(GPIOA, LED1_Pin | LED2_Pin, GPIO_PIN_SET);
}

/**
  * @brief  点亮LED1指示灯
  * @note   调用 HAL_GPIO_WritePin() 将PA12置为低电平(GPIO_PIN_RESET)
  * @param  无
  * @retval 无
  */
void LED1_ON(void)
{
    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
}

/**
  * @brief  熄灭LED1指示灯
  * @note   调用 HAL_GPIO_WritePin() 将PA12置为高电平(GPIO_PIN_SET)
  * @param  无
  * @retval 无
  */
void LED1_OFF(void)
{
    HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
}

/**
  * @brief  点亮LED2指示灯
  * @note   调用 HAL_GPIO_WritePin() 将PA15置为低电平(GPIO_PIN_RESET)
  * @param  无
  * @retval 无
  */
void LED2_ON(void)
{
    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET);
}

/**
  * @brief  熄灭LED2指示灯
  * @note   调用 HAL_GPIO_WritePin() 将PA15置为高电平(GPIO_PIN_SET)
  * @param  无
  * @retval 无
  */
void LED2_OFF(void)
{
    HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET);
}

/**
  * @brief  开启LED1与LED2交替闪烁模式（由主循环LED_Process非阻塞驱动）
  * @param  无
  * @retval 无
  */
void LED_StartBlink(void)
{
    LED_State = 1U;
    LED_DelayCnt = 0U;
}

/**
  * @brief  关闭LED闪烁模式并将LED1、LED2全部熄灭
  * @note   调用 HAL_GPIO_WritePin() 同时将PA12与PA15拉高熄灭
  * @param  无
  * @retval 无
  */
void LED_StopBlink(void)
{
    LED_State = 0U;
    HAL_GPIO_WritePin(GPIOA, LED1_Pin | LED2_Pin, GPIO_PIN_SET);
}
