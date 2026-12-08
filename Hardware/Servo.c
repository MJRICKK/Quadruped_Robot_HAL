/**
  ******************************************************************************
  * @file    Servo.c
  * @brief   SG90 180度舵机角度与PWM脉宽转换控制实现
  * @note    换算公式：CCR(us) = Angle / 180.0f * 2000.0f + 500.0f
  *          即 0° -> 500us(0.5ms)，90° -> 1500us(1.5ms)，180° -> 2500us(2.5ms)
  ******************************************************************************
  */

#include "Servo.h"
#include "PWM.h"

/**
  * @brief  初始化四足机器人全部舵机底层PWM定时器通道（TIM2、TIM3、TIM1）
  * @param  无
  * @retval 无
  */
void Servo_Init(void)
{
    PWM_Init();
    PWM_Init_TIM3();
    PWM4_Init();
}

/**
  * @brief  控制1号舵机（左前上臂，PA0/TIM2_CH1）旋转至指定角度
  * @param  Angle1 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle1(float Angle1)
{
    PWM_SetCompare1((uint16_t)(Angle1 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制2号舵机（右前上臂，PA1/TIM2_CH2）旋转至指定角度
  * @param  Angle2 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle2(float Angle2)
{
    PWM_SetCompare2((uint16_t)(Angle2 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制3号舵机（左后上臂，PA2/TIM2_CH3）旋转至指定角度
  * @param  Angle3 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle3(float Angle3)
{
    PWM_SetCompare3((uint16_t)(Angle3 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制4号舵机（右后上臂，PA3/TIM2_CH4）旋转至指定角度
  * @param  Angle4 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle4(float Angle4)
{
    PWM_SetCompare4((uint16_t)(Angle4 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制5号舵机（左前小腿，PA6/TIM3_CH1）旋转至指定角度
  * @param  Angle5 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle5(float Angle5)
{
    PWM_SetCompare1_TIM3((uint16_t)(Angle5 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制6号舵机（右前小腿，PA7/TIM3_CH2）旋转至指定角度
  * @param  Angle6 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle6(float Angle6)
{
    PWM_SetCompare2_TIM3((uint16_t)(Angle6 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制7号舵机（左后小腿，PB0/TIM3_CH3）旋转至指定角度
  * @param  Angle7 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle7(float Angle7)
{
    PWM_SetCompare3_TIM3((uint16_t)(Angle7 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制8号舵机（右后小腿，PB1/TIM3_CH4）旋转至指定角度
  * @param  Angle8 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle8(float Angle8)
{
    PWM_SetCompare4_TIM3((uint16_t)(Angle8 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制9号预留扩展舵机（PA8/TIM1_CH1）旋转至指定角度
  * @param  Angle9 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle9(float Angle9)
{
    PWM_SetCompare1_TIM1((uint16_t)(Angle9 / 180.0f * 2000.0f + 500.0f));
}

/**
  * @brief  控制10号预留扩展舵机（PA11/TIM1_CH4）旋转至指定角度
  * @param  Angle10 目标角度（范围：0.0~180.0度）
  * @retval 无
  */
void Servo_SetAngle10(float Angle10)
{
    PWM_SetCompare4_TIM1((uint16_t)(Angle10 / 180.0f * 2000.0f + 500.0f));
}
