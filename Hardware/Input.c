/**
  ******************************************************************************
  * @file    Input.c
  * @brief   外部按键/红外传感器上拉输入检测模块HAL库实现
  ******************************************************************************
  */

#include "Input.h"
#include "Delay.h"

/**
  * @brief  外部输入端口初始化函数
  * @note   PA5(KEY1)、PB5(KEY2)、PB13(KEY3)的上拉输入模式已由CubeMX生成的MX_GPIO_Init()统一配置，
  *         此处保留同名接口以兼容原版工程调用结构
  * @param  无
  * @retval 无
  */
void Input_Init(void)
{
}

/**
  * @brief  获取PA5通道输入按键/传感器触发键值（含按下与松开各20ms消抖）
  * @note   调用 HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) 检测引脚是否为低电平(GPIO_PIN_RESET)
  * @param  无
  * @retval uint8_t 返回键值：0表示未按下，1表示KEY1(PA5)完成一次有效触发
  */
uint8_t Input_GetNum(void)
{
    uint8_t KeyNum = 0U;

    if (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
    {
        Delay_ms(20U);
        while (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
        {
        }
        Delay_ms(20U);
        KeyNum = 1U;
    }

    return KeyNum;
}
