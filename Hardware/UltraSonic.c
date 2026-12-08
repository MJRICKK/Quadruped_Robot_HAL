/**
  ******************************************************************************
  * @file    UltraSonic.c
  * @brief   基于72MHz DWT周期计数器的HC-SR04超声波传感器高精度测距HAL库实现
  ******************************************************************************
  */

#include "UltraSonic.h"
#include "Delay.h"

/**
  * @brief  读取Cortex-M3内核DWT当前32位时钟周期计数值（72MHz下每周期=1/72us）
  * @param  无
  * @retval uint32_t 当前DWT->CYCCNT寄存器值
  */
static uint32_t DWT_Tick(void)
{
    return DWT->CYCCNT;
}

/**
  * @brief  初始化HC-SR04超声波测距模块
  * @note   PB11(TRIG推挽输出)与PB10(ECHO上拉输入)已由MX_GPIO_Init()完成初始化；
  *         此处调用 HAL_GPIO_WritePin() 确保TRIG拉低，并调用 Delay_Init() 使能DWT周期计数器
  * @param  无
  * @retval 无
  */
void UltraSonic_Init(void)
{
    HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_RESET);
    Delay_Init();
}

/**
  * @brief  触发一次HC-SR04超声波脉冲并测量回波距离
  * @note   测距时序与HAL库API流程：
  *         1. 调用 HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_SET) 输出10us高电平（720个72MHz周期），
  *            随后拉低TRIG引脚启动超声波发射；
  *         2. 循环调用 HAL_GPIO_ReadPin(ECHO_GPIO_Port, ECHO_Pin) 等待ECHO回波引脚变高，
  *            设置2800000周期（约38.9ms）超时保护，超时直接返回400.0f避免传感器断线时主循环卡死；
  *         3. 记录ECHO上升沿时刻t0，等待ECHO变低并记录下降沿时刻t1（同样具备2800000周期超时保护）；
  *         4. 根据声速换算公式：距离(cm) = 高电平时间(us) / 58 = (t1 - t0) / 72.0f / 58.0f
  * @param  无
  * @retval float 障碍物距离（单位：cm，超量程或无回波返回400.0f）
  */
float UltraSonic_GetDistance(void)
{
    uint32_t t0;
    uint32_t t1;

    /* 1. TRIG引脚输出10us高电平触发信号（720个时钟周期 @ 72MHz） */
    HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_SET);
    t0 = DWT_Tick();
    while ((DWT_Tick() - t0) < 720UL)
    {
    }
    HAL_GPIO_WritePin(TRIG_GPIO_Port, TRIG_Pin, GPIO_PIN_RESET);

    /* 2. 等待ECHO引脚上升沿（约38.9ms超时保护，超时按前方无障碍400cm处理） */
    t0 = DWT_Tick();
    while (HAL_GPIO_ReadPin(ECHO_GPIO_Port, ECHO_Pin) == GPIO_PIN_RESET)
    {
        if ((DWT_Tick() - t0) > 2800000UL)
        {
            return 400.0f;
        }
    }

    /* 3. 测量ECHO高电平持续周期数（约38.9ms超时保护） */
    t0 = DWT_Tick();
    while (HAL_GPIO_ReadPin(ECHO_GPIO_Port, ECHO_Pin) != GPIO_PIN_RESET)
    {
        if ((DWT_Tick() - t0) > 2800000UL)
        {
            return 400.0f;
        }
    }
    t1 = DWT_Tick();

    /* 4. 将时钟周期差换算为微秒并除以58得到厘米距离 */
    return (float)(t1 - t0) / 72.0f / 58.0f;
}
