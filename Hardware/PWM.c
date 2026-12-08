/**
  ******************************************************************************
  * @file    PWM.c
  * @brief   TIM2、TIM3、TIM1 共10路50Hz舵机PWM波形启动与占空比调节HAL库实现
  ******************************************************************************
  */

#include "PWM.h"
#include "tim.h"

/**
  * @brief  启动TIM2的CH1~CH4共4路PWM输出（PA0~PA3，初始CCR=0保持低电平不抖动）
  * @note   时基参数(PSC=71, ARR=19999, 20ms周期)已在MX_TIM2_Init()中完成配置；
  *         此处依次调用 HAL_TIM_PWM_Start() 使能各通道输出比较及TIM2计数器运行
  * @param  无
  * @retval 无
  */
void PWM_Init(void)
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
}

/**
  * @brief  修改TIM2通道1(PA0，左前上臂舵机1)的PWM高电平脉宽
  * @note   调用HAL宏 __HAL_TIM_SET_COMPARE() 直接写入TIM2->CCR1比较寄存器
  * @param  Compare 比较寄存器值（1计数=1us，舵机有效范围500~2500us）
  * @retval 无
  */
void PWM_SetCompare1(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Compare);
}

/**
  * @brief  修改TIM2通道2(PA1，右前上臂舵机2)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM2->CCR2比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare2(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, Compare);
}

/**
  * @brief  修改TIM2通道3(PA2，左后上臂舵机3)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM2->CCR3比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare3(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, Compare);
}

/**
  * @brief  修改TIM2通道4(PA3，右后上臂舵机4)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM2->CCR4比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare4(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, Compare);
}

/**
  * @brief  启动TIM3的CH1~CH4共4路PWM输出（PA6、PA7、PB0、PB1，初始CCR=0）
  * @note   依次调用 HAL_TIM_PWM_Start() 使能TIM3四个通道比较输出与计数器
  * @param  无
  * @retval 无
  */
void PWM_Init_TIM3(void)
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
}

/**
  * @brief  修改TIM3通道1(PA6，左前小腿舵机5)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM3->CCR1比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare1_TIM3(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Compare);
}

/**
  * @brief  修改TIM3通道2(PA7，右前小腿舵机6)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM3->CCR2比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare2_TIM3(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Compare);
}

/**
  * @brief  修改TIM3通道3(PB0，左后小腿舵机7)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM3->CCR3比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare3_TIM3(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Compare);
}

/**
  * @brief  修改TIM3通道4(PB1，右后小腿舵机8)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM3->CCR4比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare4_TIM3(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Compare);
}

/**
  * @brief  启动TIM1高级定时器的CH1(PA8)与CH4(PA11)两路扩展PWM输出
  * @note   HAL_TIM_PWM_Start() 对高级定时器TIM1会自动置位BDTR寄存器的MOE主输出使能位
  *         （等效于标准库TIM_CtrlPWMOutputs(TIM1, ENABLE)），无需手动额外操作寄存器
  * @param  无
  * @retval 无
  */
void PWM4_Init(void)
{
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);
}

/**
  * @brief  修改TIM1通道1(PA8，预留扩展舵机9)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM1->CCR1比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare1_TIM1(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, Compare);
}

/**
  * @brief  修改TIM1通道4(PA11，预留扩展舵机10)的PWM高电平脉宽
  * @note   调用 __HAL_TIM_SET_COMPARE() 写入TIM1->CCR4比较寄存器
  * @param  Compare 比较寄存器值（单位：us）
  * @retval 无
  */
void PWM_SetCompare4_TIM1(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, Compare);
}
