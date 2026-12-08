/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.c
  * @brief   STM32F103C8T6四足机器人主控程序（HAL库版本）
  *          实现功能：
  *          1. 72MHz系统时钟初始化与全部外设（GPIO、TIM1/2/3、USART1）统一调度
  *          2. OLED 128x64粒子汇聚开机动画与双目表情静态画面显示
  *          3. 8路SG90舵机实时角度PWM输出与多模态非阻塞步态状态机
  *             （对角步态前进/后退/左转/右转，以及复位/展开站立/坐下/左右摇摆/招手/抬腿）
  *          4. HC-SR04超声波周期测距与带1.5秒冷却保护的自动后退避障及蜂鸣器报警
  *          5. 蓝牙串口(@指令#*)数据包指令解析与双路LED非阻塞交替闪烁指示
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "PWM.h"
#include "Servo.h"
#include "BOO.h"
#include "Serial.h"
#include "UltraSonic.h"
#include "Input.h"
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/**
  * @brief 开机粒子动画单粒子坐标与状态结构体
  */
typedef struct
{
    uint8_t x;        /*!< 粒子当前像素横坐标 */
    uint8_t y;        /*!< 粒子当前像素纵坐标 */
    uint8_t targetX;  /*!< 粒子目标汇聚像素横坐标 */
    uint8_t targetY;  /*!< 粒子目标汇聚像素纵坐标 */
    uint8_t finished; /*!< 粒子到达目标点完成标志：1=已到位，0=运动中 */
} Particle_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PARTICLE_COUNT      200U /*!< 开机动画粒子总数量 */
#define ANIMATION_STEPS     80U  /*!< 开机粒子汇聚动画总帧数 */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
/* ==================== 系统节拍与动作平滑控制常量 ==================== */
const uint16_t ACTION_DELAY_TIME     = 30U;   /*!< 慢速姿态动作（摇摆/招手/伸缩）单阶段保持节拍数 */
const float    ServoSwingStep        = 2.0f;  /*!< 舵机单次循环步进角度（度），决定运动平滑度与角速度 */
const uint16_t ACTION_DELAY_TIME2    = 13U;   /*!< 对角行走步态（前进/后退/左转/右转）单相位节拍数 */
const uint8_t  OLED_REFRESH_INTERVAL = 8U;    /*!< OLED刷新分频预留参数 */
const uint16_t LED_DELAY_TIME        = 12U;   /*!< 双路LED交替翻转间隔节拍数 */
const uint16_t ULTRA_INTERVAL        = 20U;   /*!< 超声波测距采样周期节拍数（20拍约200ms测距一次） */
const float    ULTRA_THRESHOLD       = 15.0f; /*!< 超声波避障触发距离阈值（小于15.0cm判定存在障碍物） */
const uint16_t ULTRA_BACK_COOL_TIME  = 150U;  /*!< 触发避障后退后的冷却保护节拍数（150拍约1.5秒） */

/* ==================== 8路关节舵机实时目标角度变量 ==================== */
volatile float Angle1 = 45.0f;  /*!< 1号舵机：左前腿上臂（髋关节）目标角度 */
volatile float Angle2 = 135.0f; /*!< 2号舵机：右前腿上臂（髋关节）目标角度 */
volatile float Angle3 = 135.0f; /*!< 3号舵机：左后腿上臂（髋关节）目标角度 */
volatile float Angle4 = 45.0f;  /*!< 4号舵机：右后腿上臂（髋关节）目标角度 */
volatile float Angle5 = 30.0f;  /*!< 5号舵机：左前腿小腿（膝关节）目标角度 */
volatile float Angle6 = 150.0f; /*!< 6号舵机：右前腿小腿（膝关节）目标角度 */
volatile float Angle7 = 30.0f;  /*!< 7号舵机：左后腿小腿（膝关节）目标角度 */
volatile float Angle8 = 150.0f; /*!< 8号舵机：右后腿小腿（膝关节）目标角度 */

/* ==================== 动作状态机控制变量 ==================== */
volatile uint8_t  ActionState    = 0U; /*!< 当前动作状态机编号（0=静态姿态空闲） */
volatile uint16_t ActionDelayCnt = 0U; /*!< 当前动作阶段节拍累计数 */
volatile uint8_t  A4_State       = 0U; /*!< 招手动作切换状态标志（0=关闭，1=招手中） */
volatile uint8_t  A5_State       = 0U; /*!< 抬腿动作切换状态标志（0=关闭，1=抬腿中） */

uint8_t oledRefreshCnt = 0U; /*!< OLED屏幕刷新分频计数器 */

/* ==================== LED闪烁状态机变量 ==================== */
volatile uint8_t  LED_State    = 0U; /*!< LED状态标志（0=熄灭关闭，1/2=双灯交替闪烁相位） */
volatile uint16_t LED_DelayCnt = 0U; /*!< LED闪烁分频节拍计数器 */

/* ==================== 超声波避障控制变量 ==================== */
uint16_t Ultra_Cnt          = 0U;     /*!< 超声波测距间隔节拍计数器 */
float    Ultra_Dis          = 400.0f; /*!< 最近一次超声波实测距离（单位：cm） */
uint8_t  Obstacle_Flag      = 0U;     /*!< 障碍物触发避障标志（1=正在避障后退，0=正常通行） */
uint8_t  Ultra_Enable       = 1U;     /*!< 超声波自动避障总开关（1=默认开启，0=关闭） */
uint16_t Ultra_Back_CoolCnt = 0U;     /*!< 避障触发后的冷却倒计时计数器 */

static uint16_t rng_seed = 12345U; /*!< 粒子开机动画确定性伪随机数种子 */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void ResetAll(void);
void OLED_ParticleBootAnimation(void);
void Servo_StateMachine_Run(void);
void Serial_Command_Parse(void);
void Ultra_Obstacle_Process(void);
void LED_Process(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
  * @brief  系统姿态与运动状态全局复位函数
  * @note   将动作状态机归零，8路舵机恢复到默认初始收拢站立角度（上臂45°/135°，小腿30°/150°），
  *         并清除招手、抬腿及障碍物触发标志位
  * @param  无
  * @retval 无
  */
void ResetAll(void)
{
    ActionState = 0U;
    ActionDelayCnt = 0U;

    Angle1 = 45.0f;
    Angle2 = 135.0f;
    Angle3 = 135.0f;
    Angle4 = 45.0f;
    Angle5 = 30.0f;
    Angle6 = 150.0f;
    Angle7 = 30.0f;
    Angle8 = 150.0f;

    A4_State = 0U;
    A5_State = 0U;
    Obstacle_Flag = 0U;
}

/**
  * @brief  超声波自动避障非阻塞调度处理函数
  * @note   执行逻辑：
  *         1. 当避障功能启用(Ultra_Enable==1)时，优先检查冷却倒计时Ultra_Back_CoolCnt，
  *            冷却期内维持避障后退状态而不重复阻塞测距，防止临界距离反复抖动；
  *         2. 冷却结束后每满ULTRA_INTERVAL(20拍≈200ms)调用 UltraSonic_GetDistance() 采样一次距离；
  *         3. 若距离在(0, 15.0cm)内且未处于避障态，则切换至后退步态(ActionState=9)、开启蜂鸣器(BOO_ON)
  *            并装填150拍(约1.5秒)冷却时间；
  *         4. 若冷却结束后重新测距已脱离障碍物，则自动切回标准展开站立姿态并关闭蜂鸣器(BOO_OFF)
  * @param  无
  * @retval 无
  */
void Ultra_Obstacle_Process(void)
{
    if (Ultra_Enable == 1U)
    {
        if (Ultra_Back_CoolCnt > 0U)
        {
            Ultra_Back_CoolCnt--;
        }
        else
        {
            Ultra_Cnt++;
            if (Ultra_Cnt >= ULTRA_INTERVAL)
            {
                Ultra_Cnt = 0U;
                Ultra_Dis = UltraSonic_GetDistance();

                if (Ultra_Dis < ULTRA_THRESHOLD && Ultra_Dis > 0.0f)
                {
                    if (Obstacle_Flag == 0U)
                    {
                        Obstacle_Flag = 1U;
                        ActionState = 9U;
                        ActionDelayCnt = 0U;
                        A4_State = 0U;
                        A5_State = 0U;
                        BOO_ON();
                        Ultra_Back_CoolCnt = ULTRA_BACK_COOL_TIME;
                    }
                }
                else
                {
                    if (Obstacle_Flag == 1U)
                    {
                        Obstacle_Flag = 0U;
                        ActionState = 0U;
                        Angle1 = 90.0f;
                        Angle2 = 90.0f;
                        Angle3 = 90.0f;
                        Angle4 = 90.0f;
                        Angle5 = 30.0f;
                        Angle6 = 150.0f;
                        Angle7 = 30.0f;
                        Angle8 = 150.0f;
                        BOO_OFF();
                    }
                }
            }
        }
    }
}

/**
  * @brief  蓝牙串口指令解析与动作切换函数
  * @note   当Serial_RxFlag==1时，采用大小写不敏感的strncasecmp匹配蓝牙APP下发的指令载荷：
  *         - "REST"  : 全局复位姿态并关闭蜂鸣器
  *         - "ZK"    : 四腿平行90°展开标准站立姿态
  *         - "ZX"    : 前腿伸展、后腿屈膝坐下姿态
  *         - "YB"    : 启动State 1~4左右摇摆律动动作
  *         - "ZS"    : 切换右前腿(6号舵机)招手动作开/关(State 21~22)
  *         - "TJ"    : 切换左后腿(7号舵机)抬腿动作开/关
  *         - "LEFT"  : 启动State 25~28原地左转对角步态
  *         - "RIGHT" : 启动State 29~32原地右转对角步态
  *         - "BACK"  : 启动State 9~12后退对角步态
  *         - "UP"    : 启动State 5~8前进对角步态
  *         - "LED"   : 切换板载双LED交替闪烁开启/熄灭关闭
  *         - "CSB"   : 切换超声波自动避障功能开启/关闭（关闭时自动解除当前避障报警状态）
  *         解析完成后清空接收缓冲区并清零Serial_RxFlag允许接收下一帧
  * @param  无
  * @retval 无
  */
void Serial_Command_Parse(void)
{
    if (Serial_RxFlag == 1U)
    {
        if (strncasecmp(Serial_RxPacket, "REST", 4) == 0)
        {
            ResetAll();
            BOO_OFF();
        }
        else if (strncasecmp(Serial_RxPacket, "ZK", 2) == 0)
        {
            ActionState = 0U;
            Angle1 = 90.0f;
            Angle2 = 90.0f;
            Angle3 = 90.0f;
            Angle4 = 90.0f;
            Angle5 = 30.0f;
            Angle6 = 150.0f;
            Angle7 = 30.0f;
            Angle8 = 150.0f;
            A4_State = 0U;
            A5_State = 0U;
        }
        else if (strncasecmp(Serial_RxPacket, "ZX", 2) == 0)
        {
            ActionState = 0U;
            Angle1 = 90.0f;
            Angle2 = 90.0f;
            Angle3 = 90.0f;
            Angle4 = 90.0f;
            Angle5 = 20.0f;
            Angle6 = 160.0f;
            Angle7 = 140.0f;
            Angle8 = 40.0f;
            A4_State = 0U;
            A5_State = 0U;
        }
        else if (strncasecmp(Serial_RxPacket, "YB", 2) == 0)
        {
            Angle1 = 45.0f;
            Angle2 = 135.0f;
            Angle3 = 135.0f;
            Angle4 = 45.0f;
            ActionState = 1U;
            ActionDelayCnt = 0U;
            A4_State = 0U;
            A5_State = 0U;
        }
        else if (strncasecmp(Serial_RxPacket, "ZS", 2) == 0)
        {
            ActionState = 0U;
            if (A4_State == 0U)
            {
                Angle1 = 100.0f;
                Angle2 = 90.0f;
                Angle3 = 90.0f;
                Angle4 = 45.0f;
                Angle5 = 30.0f;
                Angle6 = 45.0f;
                Angle7 = 120.0f;
                Angle8 = 150.0f;
                ActionState = 21U;
                ActionDelayCnt = 0U;
                A4_State = 1U;
                A5_State = 0U;
            }
            else
            {
                Angle1 = 90.0f;
                Angle2 = 90.0f;
                Angle3 = 90.0f;
                Angle4 = 90.0f;
                Angle5 = 30.0f;
                Angle6 = 150.0f;
                Angle7 = 30.0f;
                Angle8 = 150.0f;
                A4_State = 0U;
                ActionState = 0U;
            }
        }
        else if (strncasecmp(Serial_RxPacket, "TJ", 2) == 0)
        {
            ActionState = 0U;
            if (A5_State == 0U)
            {
                Angle1 = 45.0f;
                Angle2 = 135.0f;
                Angle3 = 90.0f;
                Angle4 = 90.0f;
                Angle5 = 30.0f;
                Angle6 = 150.0f;
                Angle7 = 180.0f;
                Angle8 = 150.0f;
                A5_State = 1U;
                A4_State = 0U;
            }
            else
            {
                Angle1 = 90.0f;
                Angle2 = 90.0f;
                Angle3 = 90.0f;
                Angle4 = 90.0f;
                Angle5 = 30.0f;
                Angle6 = 150.0f;
                Angle7 = 30.0f;
                Angle8 = 150.0f;
                A5_State = 0U;
                ActionState = 0U;
            }
        }
        else if (strncasecmp(Serial_RxPacket, "LEFT", 4) == 0)
        {
            ActionState = 25U;
            ActionDelayCnt = 0U;
            A4_State = 0U;
            A5_State = 0U;
        }
        else if (strncasecmp(Serial_RxPacket, "RIGHT", 5) == 0)
        {
            ActionState = 29U;
            ActionDelayCnt = 0U;
            A4_State = 0U;
            A5_State = 0U;
        }
        else if (strncasecmp(Serial_RxPacket, "BACK", 4) == 0)
        {
            ActionState = 9U;
            ActionDelayCnt = 0U;
            A4_State = 0U;
            A5_State = 0U;
        }
        else if (strncasecmp(Serial_RxPacket, "UP", 2) == 0)
        {
            ActionState = 5U;
            ActionDelayCnt = 0U;
            A4_State = 0U;
            A5_State = 0U;
        }
        else if (strncasecmp(Serial_RxPacket, "LED", 3) == 0)
        {
            if (LED_State != 0U)
            {
                LED_State = 0U;
                LED1_OFF();
                LED2_OFF();
            }
            else
            {
                LED_StartBlink();
            }
        }
        else if (strncasecmp(Serial_RxPacket, "CSB", 3) == 0)
        {
            Ultra_Enable = (uint8_t)(!Ultra_Enable);
            if (Ultra_Enable == 0U)
            {
                if (Obstacle_Flag == 1U)
                {
                    Obstacle_Flag = 0U;
                    ActionState = 0U;
                    Angle1 = 90.0f;
                    Angle2 = 90.0f;
                    Angle3 = 90.0f;
                    Angle4 = 90.0f;
                    Angle5 = 30.0f;
                    Angle6 = 150.0f;
                    Angle7 = 30.0f;
                    Angle8 = 150.0f;
                    BOO_OFF();
                }
            }
        }

        memset(Serial_RxPacket, 0, sizeof(Serial_RxPacket));
        Serial_RxFlag = 0U;
    }
}

/**
  * @brief  四足机器人多模态步态与交互动作非阻塞有限状态机（每主循环节拍推进一次）
  * @note   状态机分区说明：
  *         - State 1~4   : 左右重心摇摆动作（左侧小腿Angle5/7与右侧小腿Angle6/8交替屈伸）
  *         - State 5~8   : 对角步态前进（对角小腿抬落配合四上臂前后摆动推进）
  *         - State 9~12  : 对角步态后退（上臂前后摆动相位与前进相反，实现平稳倒退）
  *         - State 21~22 : 右前小腿(Angle6)在0°~45°之间往复摆动实现招手动作
  *         - State 23~24 : 四路上臂在收拢与大幅展开之间往复伸缩动作
  *         - State 25~28 : 对角步态原地左转（同向旋转力矩差驱动机身逆时针转向）
  *         - State 29~32 : 对角步态原地右转（同向旋转力矩差驱动机身顺时针转向）
  * @param  无
  * @retval 无
  */
void Servo_StateMachine_Run(void)
{
    ActionDelayCnt++;

    /* 左右摇摆动作：State 1 ~ 4 */
    if (ActionState > 0U && ActionState < 5U)
    {
        switch (ActionState)
        {
            case 1U:
                if (Angle5 > 30.0f)  { Angle5 -= ServoSwingStep; }
                if (Angle7 > 30.0f)  { Angle7 -= ServoSwingStep; }
                if (Angle6 < 150.0f) { Angle6 += ServoSwingStep; }
                if (Angle8 < 150.0f) { Angle8 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 2U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 2U:
                if (Angle5 < 70.0f) { Angle5 += ServoSwingStep; }
                if (Angle7 < 70.0f) { Angle7 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 3U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 3U:
                if (Angle5 > 30.0f) { Angle5 -= ServoSwingStep; }
                if (Angle7 > 30.0f) { Angle7 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 4U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 4U:
                if (Angle6 > 110.0f) { Angle6 -= ServoSwingStep; }
                if (Angle8 > 110.0f) { Angle8 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 1U;
                    ActionDelayCnt = 0U;
                }
                break;
            default:
                ActionState = 0U;
                ActionDelayCnt = 0U;
                break;
        }
    }
    /* 招手动作：State 21 ~ 22 */
    else if (ActionState > 20U && ActionState < 23U)
    {
        switch (ActionState)
        {
            case 21U:
                if (Angle6 > 0.0f) { Angle6 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 22U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 22U:
                if (Angle6 < 45.0f) { Angle6 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 21U;
                    ActionDelayCnt = 0U;
                }
                break;
            default:
                ActionState = 0U;
                ActionDelayCnt = 0U;
                break;
        }
    }
    /* 伸缩展开动作：State 23 ~ 24 */
    else if (ActionState > 22U && ActionState < 25U)
    {
        switch (ActionState)
        {
            case 23U:
                if (Angle1 > 45.0f)  { Angle1 -= ServoSwingStep; }
                if (Angle2 < 135.0f) { Angle2 += ServoSwingStep; }
                if (Angle3 < 135.0f) { Angle3 += ServoSwingStep; }
                if (Angle4 > 45.0f)  { Angle4 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 24U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 24U:
                if (Angle1 < 150.0f) { Angle1 += ServoSwingStep; }
                if (Angle2 > 60.0f)  { Angle2 -= ServoSwingStep; }
                if (Angle3 > 60.0f)  { Angle3 -= ServoSwingStep; }
                if (Angle4 < 150.0f) { Angle4 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME)
                {
                    ActionState = 23U;
                    ActionDelayCnt = 0U;
                }
                break;
            default:
                ActionState = 0U;
                ActionDelayCnt = 0U;
                break;
        }
    }
    /* 对角前进步态：State 5 ~ 8 */
    else if (ActionState >= 5U && ActionState < 9U)
    {
        switch (ActionState)
        {
            case 5U:
                if (Angle7 > 5.0f)   { Angle7 -= ServoSwingStep; }
                if (Angle8 > 150.0f) { Angle8 -= ServoSwingStep; }
                if (Angle5 > 30.0f)  { Angle5 -= ServoSwingStep; }
                if (Angle6 > 125.0f) { Angle6 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 6U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 6U:
                if (Angle1 > 50.0f)  { Angle1 -= ServoSwingStep; }
                if (Angle2 > 105.0f) { Angle2 -= ServoSwingStep; }
                if (Angle3 < 130.0f) { Angle3 += ServoSwingStep; }
                if (Angle4 < 75.0f)  { Angle4 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 7U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 7U:
                if (Angle7 < 30.0f)  { Angle7 += ServoSwingStep; }
                if (Angle8 < 175.0f) { Angle8 += ServoSwingStep; }
                if (Angle5 < 55.0f)  { Angle5 += ServoSwingStep; }
                if (Angle6 < 150.0f) { Angle6 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 8U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 8U:
                if (Angle1 < 75.0f)  { Angle1 += ServoSwingStep; }
                if (Angle2 < 130.0f) { Angle2 += ServoSwingStep; }
                if (Angle3 > 105.0f) { Angle3 -= ServoSwingStep; }
                if (Angle4 > 50.0f)  { Angle4 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 5U;
                    ActionDelayCnt = 0U;
                }
                break;
            default:
                ActionState = 0U;
                ActionDelayCnt = 0U;
                break;
        }
    }
    /* 对角后退步态：State 9 ~ 12 */
    else if (ActionState >= 9U && ActionState < 13U)
    {
        switch (ActionState)
        {
            case 9U:
                if (Angle7 > 5.0f)   { Angle7 -= ServoSwingStep; }
                if (Angle8 > 150.0f) { Angle8 -= ServoSwingStep; }
                if (Angle5 > 30.0f)  { Angle5 -= ServoSwingStep; }
                if (Angle6 > 125.0f) { Angle6 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 10U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 10U:
                if (Angle1 < 75.0f)  { Angle1 += ServoSwingStep; }
                if (Angle2 < 130.0f) { Angle2 += ServoSwingStep; }
                if (Angle3 > 105.0f) { Angle3 -= ServoSwingStep; }
                if (Angle4 > 50.0f)  { Angle4 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 11U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 11U:
                if (Angle7 < 30.0f)  { Angle7 += ServoSwingStep; }
                if (Angle8 < 175.0f) { Angle8 += ServoSwingStep; }
                if (Angle5 < 55.0f)  { Angle5 += ServoSwingStep; }
                if (Angle6 < 150.0f) { Angle6 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 12U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 12U:
                if (Angle1 > 50.0f)  { Angle1 -= ServoSwingStep; }
                if (Angle2 > 105.0f) { Angle2 -= ServoSwingStep; }
                if (Angle3 < 130.0f) { Angle3 += ServoSwingStep; }
                if (Angle4 < 75.0f)  { Angle4 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 9U;
                    ActionDelayCnt = 0U;
                }
                break;
            default:
                ActionState = 0U;
                ActionDelayCnt = 0U;
                break;
        }
    }
    /* 对角右转步态：State 29 ~ 32 */
    else if (ActionState > 28U && ActionState < 33U)
    {
        switch (ActionState)
        {
            case 29U:
                if (Angle5 < 55.0f)  { Angle5 += ServoSwingStep; }
                if (Angle6 < 150.0f) { Angle6 += ServoSwingStep; }
                if (Angle7 > 30.0f)  { Angle7 -= ServoSwingStep; }
                if (Angle8 > 125.0f) { Angle8 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 30U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 30U:
                if (Angle1 > 77.0f)  { Angle1 -= ServoSwingStep; }
                if (Angle2 < 103.0f) { Angle2 += ServoSwingStep; }
                if (Angle3 < 103.0f) { Angle3 += ServoSwingStep; }
                if (Angle4 > 77.0f)  { Angle4 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 31U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 31U:
                if (Angle5 > 30.0f)  { Angle5 -= ServoSwingStep; }
                if (Angle6 > 125.0f) { Angle6 -= ServoSwingStep; }
                if (Angle7 < 55.0f)  { Angle7 += ServoSwingStep; }
                if (Angle8 < 150.0f) { Angle8 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 32U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 32U:
                if (Angle1 < 103.0f) { Angle1 += ServoSwingStep; }
                if (Angle2 > 77.0f)  { Angle2 -= ServoSwingStep; }
                if (Angle3 > 77.0f)  { Angle3 -= ServoSwingStep; }
                if (Angle4 < 103.0f) { Angle4 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 29U;
                    ActionDelayCnt = 0U;
                }
                break;
            default:
                ActionState = 0U;
                ActionDelayCnt = 0U;
                break;
        }
    }
    /* 对角左转步态：State 25 ~ 28 */
    else if (ActionState > 24U && ActionState < 29U)
    {
        switch (ActionState)
        {
            case 25U:
                if (Angle5 < 55.0f)  { Angle5 += ServoSwingStep; }
                if (Angle6 < 150.0f) { Angle6 += ServoSwingStep; }
                if (Angle7 > 30.0f)  { Angle7 -= ServoSwingStep; }
                if (Angle8 > 125.0f) { Angle8 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 26U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 26U:
                if (Angle1 < 103.0f) { Angle1 += ServoSwingStep; }
                if (Angle2 > 77.0f)  { Angle2 -= ServoSwingStep; }
                if (Angle3 > 77.0f)  { Angle3 -= ServoSwingStep; }
                if (Angle4 < 103.0f) { Angle4 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 27U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 27U:
                if (Angle5 > 30.0f)  { Angle5 -= ServoSwingStep; }
                if (Angle6 > 125.0f) { Angle6 -= ServoSwingStep; }
                if (Angle7 < 55.0f)  { Angle7 += ServoSwingStep; }
                if (Angle8 < 150.0f) { Angle8 += ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 28U;
                    ActionDelayCnt = 0U;
                }
                break;
            case 28U:
                if (Angle1 > 77.0f)  { Angle1 -= ServoSwingStep; }
                if (Angle2 < 103.0f) { Angle2 += ServoSwingStep; }
                if (Angle3 < 103.0f) { Angle3 += ServoSwingStep; }
                if (Angle4 > 77.0f)  { Angle4 -= ServoSwingStep; }
                if (ActionDelayCnt >= ACTION_DELAY_TIME2)
                {
                    ActionState = 25U;
                    ActionDelayCnt = 0U;
                }
                break;
            default:
                ActionState = 0U;
                ActionDelayCnt = 0U;
                break;
        }
    }
}

/**
  * @brief  双路LED非阻塞交替闪烁调度处理函数
  * @note   当LED_State非0时，每满LED_DELAY_TIME(12拍)调用 HAL_GPIO_WritePin()（封装于LED1/2_ON/OFF）
  *         交替点亮PA12(LED1)与PA15(LED2)
  * @param  无
  * @retval 无
  */
void LED_Process(void)
{
    if (LED_State != 0U)
    {
        LED_DelayCnt++;
        if (LED_DelayCnt >= LED_DELAY_TIME)
        {
            LED_DelayCnt = 0U;
            if (LED_State == 1U)
            {
                LED1_ON();
                LED2_OFF();
                LED_State = 2U;
            }
            else
            {
                LED1_OFF();
                LED2_ON();
                LED_State = 1U;
            }
        }
    }
}

/**
  * @brief  线性同余伪随机数生成器（与原版保持相同种子与参数以确保粒子轨迹完全一致）
  * @param  min 随机区间下界
  * @param  max 随机区间上界
  * @retval uint8_t [min, max]闭区间内的伪随机整数
  */
static uint8_t my_rand(uint8_t min, uint8_t max)
{
    rng_seed = (uint16_t)(rng_seed * 25173U + 13849U);
    return (uint8_t)(((rng_seed >> 8U) % (uint16_t)(max - min + 1U)) + min);
}

/**
  * @brief  OLED 128x64开机粒子汇聚动画与机器人表情加载函数
  * @note   执行流程与时间轴（与原版启动时间完全一致）：
  *         1. 扫描OLED_F8x16字库提取字符串"STM32"在坐标(45, 24)处所有点亮像素作为目标点集；
  *         2. 使用确定性伪随机算法打乱目标点并在屏幕四周生成200个初始散落粒子；
  *         3. 循环执行80帧汇聚动画（每帧根据曼哈顿距离分级步进1~3像素、刷新显存并延时30ms，
  *            自第60帧起叠加清晰"STM32"文字）；
  *         4. 动画完成后保持"STM32"字符50ms，随后绘制全屏双目表情位图A1Data并刷新至OLED屏幕
  * @param  无
  * @retval 无
  */
void OLED_ParticleBootAnimation(void)
{
    static Particle_t particles[PARTICLE_COUNT];
    static uint8_t targetPoints[700][2];
    uint16_t targetCount = 0U;
    uint16_t i;
    uint8_t step;

    const char *text = "STM32";
    uint8_t startX = 45U;
    uint8_t startY = 24U;

    /* 1. 提取"STM32"字模所有像素坐标点 */
    for (uint8_t ch = 0U; text[ch] != '\0'; ch++)
    {
        uint8_t charIndex = (uint8_t)(text[ch] - ' ');
        for (uint8_t col = 0U; col < 8U; col++)
        {
            uint8_t dataUpper = OLED_F8x16[charIndex][col];
            uint8_t dataLower = OLED_F8x16[charIndex][col + 8U];
            for (uint8_t row = 0U; row < 8U; row++)
            {
                if (dataUpper & (0x01U << row))
                {
                    if (targetCount < 700U)
                    {
                        targetPoints[targetCount][0] = (uint8_t)(startX + ch * 8U + col);
                        targetPoints[targetCount][1] = (uint8_t)(startY + row);
                        targetCount++;
                    }
                }
                if (dataLower & (0x01U << row))
                {
                    if (targetCount < 700U)
                    {
                        targetPoints[targetCount][0] = (uint8_t)(startX + ch * 8U + col);
                        targetPoints[targetCount][1] = (uint8_t)(startY + 8U + row);
                        targetCount++;
                    }
                }
            }
        }
    }

    /* 2. 若目标像素数少于粒子总数，则补齐至PARTICLE_COUNT */
    if (targetCount < PARTICLE_COUNT)
    {
        while (targetCount < PARTICLE_COUNT)
        {
            uint16_t idx = (uint16_t)(targetCount % (targetCount ? targetCount : 1U));
            targetPoints[targetCount][0] = targetPoints[idx][0];
            targetPoints[targetCount][1] = targetPoints[idx][1];
            targetCount++;
        }
    }

    /* 3. 随机洗牌打乱目标点分配顺序 */
    for (i = 0U; i < targetCount; i++)
    {
        uint16_t j = my_rand(0U, (uint8_t)(targetCount - 1U));
        uint8_t tx = targetPoints[i][0];
        uint8_t ty = targetPoints[i][1];
        targetPoints[i][0] = targetPoints[j][0];
        targetPoints[i][1] = targetPoints[j][1];
        targetPoints[j][0] = tx;
        targetPoints[j][1] = ty;
    }

    /* 4. 在屏幕四个边缘区域随机初始化200个粒子的起始位置 */
    for (i = 0U; i < PARTICLE_COUNT; i++)
    {
        uint16_t tgtIdx = (uint16_t)(i % targetCount);
        particles[i].targetX = targetPoints[tgtIdx][0];
        particles[i].targetY = targetPoints[tgtIdx][1];

        uint8_t side = my_rand(0U, 3U);
        switch (side)
        {
            case 0U:
                particles[i].x = my_rand(0U, 127U);
                particles[i].y = my_rand(0U, 22U);
                break;
            case 1U:
                particles[i].x = my_rand(0U, 127U);
                particles[i].y = my_rand(28U, 36U);
                break;
            case 2U:
                particles[i].x = my_rand(0U, 12U);
                particles[i].y = my_rand(0U, 46U);
                break;
            case 3U:
                particles[i].x = my_rand(115U, 127U);
                particles[i].y = my_rand(0U, 46U);
                break;
            default:
                break;
        }
        if (particles[i].y > 46U)
        {
            particles[i].y = 46U;
        }
        particles[i].finished = 0U;
    }

    /* 5. 逐帧迭代粒子向目标文字点阵收敛动画（共80帧，每帧延时30ms） */
    OLED_Clear();
    for (step = 0U; step < ANIMATION_STEPS; step++)
    {
        for (i = 0U; i < PARTICLE_COUNT; i++)
        {
            if (particles[i].finished)
            {
                continue;
            }
            int16_t dx = (int16_t)particles[i].targetX - (int16_t)particles[i].x;
            int16_t dy = (int16_t)particles[i].targetY - (int16_t)particles[i].y;
            int16_t dist = (int16_t)(abs(dx) + abs(dy));
            if (dist <= 2)
            {
                particles[i].x = particles[i].targetX;
                particles[i].y = particles[i].targetY;
                particles[i].finished = 1U;
            }
            else
            {
                uint8_t speed = (dist > 20) ? 3U : ((dist > 10) ? 2U : 1U);
                if (dx > 0)      { particles[i].x = (uint8_t)(particles[i].x + speed); }
                else if (dx < 0) { particles[i].x = (uint8_t)(particles[i].x - speed); }
                if (dy > 0)      { particles[i].y = (uint8_t)(particles[i].y + speed); }
                else if (dy < 0) { particles[i].y = (uint8_t)(particles[i].y - speed); }
                if (particles[i].x > 127U) { particles[i].x = 127U; }
                if (particles[i].y > 46U)  { particles[i].y = 46U; }
            }
        }

        OLED_Clear();
        for (i = 0U; i < PARTICLE_COUNT; i++)
        {
            if (particles[i].y <= 46U)
            {
                OLED_DrawPoint(particles[i].x, particles[i].y);
            }
        }
        if (step >= (uint8_t)(ANIMATION_STEPS * 3U / 4U))
        {
            OLED_ShowString(45U, 24U, "STM32", OLED_8X16);
        }

        OLED_Update();
        Delay_ms(30U);
    }

    /* 6. 定格文字并切换为全屏双目表情图案 */
    OLED_Clear();
    OLED_ShowString(45U, 24U, "STM32", OLED_8X16);
    Delay_ms(50U);
    OLED_ShowImage(0U, 0U, 128U, 64U, A1Data);
    OLED_Update();
}

/* USER CODE END 0 */

/**
  * @brief  应用程序主入口函数
  * @note   初始化顺序与实时主循环节拍与原版标准库工程完全一致：
  *         1. HAL_Init()：复位所有外设、初始化Flash预取接口、配置NVIC优先级分组2与1ms SysTick中断
  *         2. SystemClock_Config()：配置HSE(8MHz)经PLL 9倍频输出72MHz系统主频
  *         3. MX_GPIO_Init / MX_TIM1_Init / MX_TIM2_Init / MX_TIM3_Init / MX_USART1_UART_Init：
  *            初始化CubeMX底层外设寄存器
  *         4. Delay_Init -> Servo_Init -> Serial_Init -> OLED_Init -> UltraSonic_Init ->
  *            LED_Init -> LED_StartBlink -> BOO_Init：启动各业务硬件驱动模块
  *         5. OLED_ParticleBootAnimation()：播放开机粒子动画并显示机器人双目表情
  *         6. ResetAll()：复位8路舵机初始姿态与状态机标志
  *         7. while(1)主循环：更新8路舵机PWM -> 超声波避障 -> 蓝牙指令解析 -> 步态状态机 ->
  *            LED闪烁 -> Delay_ms(8)固定节拍延时
  * @retval int 标准返回码
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* 复位外设、初始化Flash接口与1ms SysTick系统滴答定时器 */
  HAL_Init();

  /* USER CODE BEGIN Init */
  /* 设置NVIC中断优先级分组为Group 2（2位抢占优先级，2位子优先级，与原版一致） */
  HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_2);
  /* USER CODE END Init */

  /* 配置系统主时钟为72MHz（HSE 8MHz * PLL 9） */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  Delay_Init();
  /* USER CODE END SysInit */

  /* 初始化STM32CubeMX配置的全部底层外设 */
  MX_GPIO_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */
  /* 按原版顺序启动硬件驱动层（开机动画期间PWM比较值CCR=0，防止舵机上电乱抖） */
  Servo_Init();
  Serial_Init();
  OLED_Init();
  UltraSonic_Init();
  LED_Init();
  LED_StartBlink();
  BOO_Init();

  /* 执行粒子汇聚开机动画与表情显示 */
  OLED_ParticleBootAnimation();

  /* 复位初始姿态与全局状态标志 */
  ResetAll();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* 实时输出8路关节舵机当前目标角度 */
    Servo_SetAngle1((float)Angle1);
    Servo_SetAngle2((float)Angle2);
    Servo_SetAngle3((float)Angle3);
    Servo_SetAngle4((float)Angle4);
    Servo_SetAngle5((float)Angle5);
    Servo_SetAngle6((float)Angle6);
    Servo_SetAngle7((float)Angle7);
    Servo_SetAngle8((float)Angle8);

    /* 非阻塞调度四大核心任务 */
    Ultra_Obstacle_Process();
    Serial_Command_Parse();
    Servo_StateMachine_Run();
    LED_Process();

    /* 主循环固定8ms延时（结合任务执行耗时构成约10ms控制节拍，与原版完全一致） */
    Delay_ms(8U);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief  系统时钟树配置函数（HSE 8MHz外部晶振 -> PLL x9 -> SYSCLK 72MHz）
  * @note   内部调用的HAL库API说明：
  *         1. HAL_RCC_OscConfig()：开启外部高速晶振HSE(8MHz)，不分频输入PLL锁相环进行9倍频得到72MHz
  *         2. HAL_RCC_ClockConfig()：将72MHz PLLCLK切换为系统主时钟SYSCLK，
  *            配置AHB=72MHz(1分频)、APB1=36MHz(2分频，APB1定时器自动2倍频=72MHz)、APB2=72MHz(1分频)，
  *            同时设置72MHz主频必需的2个Flash等待周期(FLASH_LATENCY_2)
  * @param  无
  * @retval 无
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  全局底层硬件初始化错误处理函数（关闭全局中断并死循环保护现场）
  * @param  无
  * @retval 无
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
  * @brief  HAL库参数断言失败回调函数
  * @param  file 触发断言的源文件名指针
  * @param  line 触发断言的代码行号
  * @retval 无
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  (void)file;
  (void)line;
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
