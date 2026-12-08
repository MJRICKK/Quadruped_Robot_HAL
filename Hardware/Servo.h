/**
  ******************************************************************************
  * @file    Servo.h
  * @brief   SG90 180度舵机角度控制驱动模块头文件（支持8路主用舵机+2路扩展舵机）
  ******************************************************************************
  */

#ifndef __SERVO_H
#define __SERVO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/**
  * @brief  初始化全部舵机PWM输出定时器（TIM2、TIM3、TIM1）
  * @param  无
  * @retval 无
  */
void Servo_Init(void);

/**
  * @brief  设置1号舵机（左前上臂，PA0/TIM2_CH1）目标角度
  * @param  Angle1 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle1(float Angle1);

/**
  * @brief  设置2号舵机（右前上臂，PA1/TIM2_CH2）目标角度
  * @param  Angle2 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle2(float Angle2);

/**
  * @brief  设置3号舵机（左后上臂，PA2/TIM2_CH3）目标角度
  * @param  Angle3 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle3(float Angle3);

/**
  * @brief  设置4号舵机（右后上臂，PA3/TIM2_CH4）目标角度
  * @param  Angle4 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle4(float Angle4);

/**
  * @brief  设置5号舵机（左前小腿，PA6/TIM3_CH1）目标角度
  * @param  Angle5 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle5(float Angle5);

/**
  * @brief  设置6号舵机（右前小腿，PA7/TIM3_CH2）目标角度
  * @param  Angle6 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle6(float Angle6);

/**
  * @brief  设置7号舵机（左后小腿，PB0/TIM3_CH3）目标角度
  * @param  Angle7 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle7(float Angle7);

/**
  * @brief  设置8号舵机（右后小腿，PB1/TIM3_CH4）目标角度
  * @param  Angle8 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle8(float Angle8);

/**
  * @brief  设置9号扩展舵机（PA8/TIM1_CH1）目标角度
  * @param  Angle9 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle9(float Angle9);

/**
  * @brief  设置10号扩展舵机（PA11/TIM1_CH4）目标角度
  * @param  Angle10 目标角度（0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle10(float Angle10);

#ifdef __cplusplus
}
#endif

#endif /* __SERVO_H */
