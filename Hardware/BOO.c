/**
  ******************************************************************************
  * @file    BOO.c
  * @brief   板载有源蜂鸣器HAL库驱动实现
  ******************************************************************************
  */

#include "BOO.h"

/**
  * @brief  初始化蜂鸣器控制引脚PB6并确保初始处于静音关闭状态
  * @note   引脚模式已由MX_GPIO_Init()完成推挽输出初始化，此处调用 HAL_GPIO_WritePin()
  *         将PB6置为高电平(GPIO_PIN_SET)，使SS8550 PNP三极管截止，防止上电误鸣
  * @param  无
  * @retval 无
  */
void BOO_Init(void)
{
    HAL_GPIO_WritePin(BOO_GPIO_Port, BOO_Pin, GPIO_PIN_SET);
}

/**
  * @brief  开启蜂鸣器报警提示音
  * @note   调用 HAL_GPIO_WritePin() 将PB6拉低(GPIO_PIN_RESET)，导通SS8550驱动蜂鸣器发声
  * @param  无
  * @retval 无
  */
void BOO_ON(void)
{
    HAL_GPIO_WritePin(BOO_GPIO_Port, BOO_Pin, GPIO_PIN_RESET);
}

/**
  * @brief  关闭蜂鸣器报警提示音
  * @note   调用 HAL_GPIO_WritePin() 将PB6拉高(GPIO_PIN_SET)，关断SS8550使蜂鸣器停止发声
  * @param  无
  * @retval 无
  */
void BOO_OFF(void)
{
    HAL_GPIO_WritePin(BOO_GPIO_Port, BOO_Pin, GPIO_PIN_SET);
}
