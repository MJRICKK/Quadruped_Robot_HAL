/**
  ******************************************************************************
  * @file    PWM.h
  * @brief   10路50Hz舵机PWM波形输出控制模块头文件（TIM2四路 + TIM3四路 + TIM1两路）
  ******************************************************************************
  */

#ifndef __PWM_H
#define __PWM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
  * @brief  启动TIM2四路PWM通道输出（PA0~PA3，对应舵机1~4）
  * @param  无
  * @retval 无
  */
void PWM_Init(void);

/**
  * @brief  启动TIM3四路PWM通道输出（PA6~PA7、PB0~PB1，对应舵机5~8）
  * @param  无
  * @retval 无
  */
void PWM_Init_TIM3(void);

/**
  * @brief  启动TIM1高级定时器两路扩展PWM通道输出（PA8、PA11，对应扩展舵机9~10）
  * @param  无
  * @retval 无
  */
void PWM4_Init(void);

/**
  * @brief  设置TIM2通道1(PA0)比较寄存器CCR1脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare1(uint16_t Compare);

/**
  * @brief  设置TIM2通道2(PA1)比较寄存器CCR2脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare2(uint16_t Compare);

/**
  * @brief  设置TIM2通道3(PA2)比较寄存器CCR3脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare3(uint16_t Compare);

/**
  * @brief  设置TIM2通道4(PA3)比较寄存器CCR4脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare4(uint16_t Compare);

/**
  * @brief  设置TIM3通道1(PA6)比较寄存器CCR1脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare1_TIM3(uint16_t Compare);

/**
  * @brief  设置TIM3通道2(PA7)比较寄存器CCR2脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare2_TIM3(uint16_t Compare);

/**
  * @brief  设置TIM3通道3(PB0)比较寄存器CCR3脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare3_TIM3(uint16_t Compare);

/**
  * @brief  设置TIM3通道4(PB1)比较寄存器CCR4脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare4_TIM3(uint16_t Compare);

/**
  * @brief  设置TIM1通道1(PA8)比较寄存器CCR1脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare1_TIM1(uint16_t Compare);

/**
  * @brief  设置TIM1通道4(PA11)比较寄存器CCR4脉宽值（单位：us，范围0~19999）
  * @param  Compare 高电平脉宽微秒数
  * @retval 无
  */
void PWM_SetCompare4_TIM1(uint16_t Compare);

#ifdef __cplusplus
}
#endif

#endif /* __PWM_H */
