/**
  ******************************************************************************
  * @file    Serial.c
  * @brief   USART1蓝牙串口HAL库中断接收状态机(@指令#*)与发送驱动实现
  ******************************************************************************
  */

#include "Serial.h"
#include "usart.h"
#include <stdarg.h>

char Serial_RxPacket[SERIAL_RX_PACKET_LEN]; /*!< 蓝牙文本指令载荷缓存数组 */
volatile uint8_t Serial_RxFlag = 0U;        /*!< 蓝牙完整数据包就绪标志位 */
static uint8_t s_RxByte = 0U;               /*!< HAL_UART_Receive_IT单字节中断接收暂存变量 */

/**
  * @brief  启动USART1串口异步单字节接收中断
  * @note   底层波特率(9600 8N1)与NVIC中断已在MX_USART1_UART_Init()中初始化；
  *         此处调用 HAL_UART_Receive_IT(&huart1, &s_RxByte, 1) 开启RXNE接收中断，
  *         每当蓝牙模块发来1个字节，硬件中断将自动回调 HAL_UART_RxCpltCallback()
  * @param  无
  * @retval 无
  */
void Serial_Init(void)
{
    Serial_RxFlag = 0U;
    HAL_UART_Receive_IT(&huart1, &s_RxByte, 1U);
}

/**
  * @brief  通过USART1发送1个字节并等待发送完成
  * @note   调用 HAL_UART_Transmit(&huart1, &Byte, 1, HAL_MAX_DELAY) 将单字节写入DR寄存器并等待发送移位完成
  * @param  Byte 待发送的8位数据
  * @retval 无
  */
void Serial_SendByte(uint8_t Byte)
{
    HAL_UART_Transmit(&huart1, &Byte, 1U, HAL_MAX_DELAY);
}

/**
  * @brief  通过USART1连续发送指定长度的字节数组
  * @param  Array  字节数组首地址
  * @param  Length 待发送字节总数
  * @retval 无
  */
void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
    uint16_t i;
    for (i = 0U; i < Length; i++)
    {
        Serial_SendByte(Array[i]);
    }
}

/**
  * @brief  通过USART1发送以'\0'结尾的ASCII字符串
  * @param  String 字符串首地址
  * @retval 无
  */
void Serial_SendString(char *String)
{
    uint16_t i;
    for (i = 0U; String[i] != '\0'; i++)
    {
        Serial_SendByte((uint8_t)String[i]);
    }
}

/**
  * @brief  计算无符号整数X的Y次方
  * @param  X 底数
  * @param  Y 指数
  * @retval uint32_t 幂运算结果
  */
uint32_t Serial_Pow(uint32_t X, uint32_t Y)
{
    uint32_t Result = 1U;
    while (Y--)
    {
        Result *= X;
    }
    return Result;
}

/**
  * @brief  将无符号十进制整数按指定位数拆分并逐位以ASCII字符发送
  * @param  Number 待发送整数
  * @param  Length 发送位数
  * @retval 无
  */
void Serial_SendNumber(uint32_t Number, uint8_t Length)
{
    uint8_t i;
    for (i = 0U; i < Length; i++)
    {
        Serial_SendByte((uint8_t)(Number / Serial_Pow(10U, (uint32_t)(Length - i - 1U)) % 10U + '0'));
    }
}

/**
  * @brief  GCC/Newlib标准库printf底层单字符输出重定向钩子（供Core/Src/syscalls.c中的_write调用）
  * @param  ch 待输出字符
  * @retval int 已输出字符
  */
int __io_putchar(int ch)
{
    Serial_SendByte((uint8_t)ch);
    return ch;
}

/**
  * @brief  ARMCC/MicroLib标准库printf底层单字符输出重定向函数
  * @param  ch 待输出字符
  * @param  f  文件流指针
  * @retval int 已输出字符
  */
int fputc(int ch, FILE *f)
{
    (void)f;
    Serial_SendByte((uint8_t)ch);
    return ch;
}

/**
  * @brief  封装可变参数格式化串口打印函数
  * @param  format 格式化模板字符串
  * @param  ...    可变参数
  * @retval 无
  */
void Serial_Printf(char *format, ...)
{
    char String[100];
    va_list arg;
    va_start(arg, format);
    vsnprintf(String, sizeof(String), format, arg);
    va_end(arg);
    Serial_SendString(String);
}

/**
  * @brief  HAL库UART接收完成中断回调函数（每接收1字节自动触发）
  * @note   完整还原原版3状态帧解析协议（帧格式：@指令#*，例如 @UP#*、@ZK#*、@CSB#*）：
  *         - RxState == 0：等待包头 '@'，且上一帧已由主循环处理完毕(Serial_RxFlag == 0)
  *         - RxState == 1：持续接收载荷字符存入Serial_RxPacket，直到遇到第一帧尾符 '#'
  *         - RxState == 2：校验第二帧尾符 '*'，匹配成功后写入字符串结束符 '\0' 并置位 Serial_RxFlag = 1
  *         处理完毕后再次调用 HAL_UART_Receive_IT() 挂载下一字节异步中断接收
  * @param  huart 触发回调的UART外设句柄指针
  * @retval 无
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    static uint8_t RxState = 0U;
    static uint8_t pRxPacket = 0U;

    if (huart->Instance == USART1)
    {
        uint8_t RxData = s_RxByte;

        if (RxState == 0U)
        {
            if (RxData == '@' && Serial_RxFlag == 0U)
            {
                RxState = 1U;
                pRxPacket = 0U;
            }
        }
        else if (RxState == 1U)
        {
            if (RxData == '#')
            {
                RxState = 2U;
            }
            else
            {
                if (pRxPacket < (SERIAL_RX_PACKET_LEN - 1U))
                {
                    Serial_RxPacket[pRxPacket] = (char)RxData;
                    pRxPacket++;
                }
            }
        }
        else if (RxState == 2U)
        {
            if (RxData == '*')
            {
                RxState = 0U;
                Serial_RxPacket[pRxPacket] = '\0';
                Serial_RxFlag = 1U;
            }
            else
            {
                RxState = 0U;
            }
        }

        HAL_UART_Receive_IT(&huart1, &s_RxByte, 1U);
    }
}

/**
  * @brief  HAL库UART通信错误中断回调函数（发生溢出ORE/帧错误FE/噪声错误NE时自动恢复接收）
  * @note   调用 __HAL_UART_CLEAR_OREFLAG() 清除过载标志并重新调用 HAL_UART_Receive_IT()，
  *         确保蓝牙串口在极端干扰下永不掉线卡死
  * @param  huart 触发错误回调的UART外设句柄指针
  * @retval 无
  */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        HAL_UART_Receive_IT(&huart1, &s_RxByte, 1U);
    }
}
