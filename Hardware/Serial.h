/**
 ******************************************************************************
 * @file    Serial.h
 * @brief   蓝牙串口(USART1, 9600bps)指令数据包中断接收与格式化发送模块头文件
 ******************************************************************************
 */

#ifndef __SERIAL_H
#define __SERIAL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include <stdio.h>

#define SERIAL_RX_PACKET_LEN 100U /*!< 串口接收文本数据包缓冲区字节容量 */

extern char Serial_RxPacket
    [SERIAL_RX_PACKET_LEN]; /*!<
                               接收完成的指令内容缓冲区（不含帧头@和帧尾#*）
                             */
extern volatile uint8_t
    Serial_RxFlag; /*!< 数据包接收完成标志：1=收到完整一帧，0=等待接收 */

/**
 * @brief  启动USART1单字节中断接收链路
 * @param  无
 * @retval 无
 */
void Serial_Init(void);

/**
 * @brief  通过USART1阻塞发送单个字节
 * @param  Byte 待发送字节数据
 * @retval 无
 */
void Serial_SendByte(uint8_t Byte);

/**
 * @brief  通过USART1连续发送字节数组
 * @param  Array  待发送数组首地址
 * @param  Length 数组字节长度
 * @retval 无
 */
void Serial_SendArray(uint8_t *Array, uint16_t Length);

/**
 * @brief  通过USART1发送以'\0'结尾的字符串
 * @param  String 字符串首地址
 * @retval 无
 */
void Serial_SendString(char *String);

/**
 * @brief  计算无符号整数X的Y次幂（供十进制数字拆分发送使用）
 * @param  X 底数
 * @param  Y 指数
 * @retval uint32_t X^Y 计算结果
 */
uint32_t Serial_Pow(uint32_t X, uint32_t Y);

/**
 * @brief  以ASCII十进制字符形式发送指定位数的无符号整数
 * @param  Number 待发送无符号整数
 * @param  Length 固定发送位数（高位不足补0）
 * @retval 无
 */
void Serial_SendNumber(uint32_t Number, uint8_t Length);

/**
 * @brief  USART1独立可变参数格式化打印函数
 * @param  format 格式化字符串
 * @param  ...    可变参数列表
 * @retval 无
 */
void Serial_Printf(char *format, ...);

#ifdef __cplusplus
}
#endif

#endif /* __SERIAL_H */
