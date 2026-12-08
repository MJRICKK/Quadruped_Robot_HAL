/**
  ******************************************************************************
  * @file    OLED_Data.h
  * @brief   0.96寸OLED屏幕ASCII字库、UTF-8中文字库及开机图像点阵数据声明头文件
  ******************************************************************************
  */

#ifndef __OLED_DATA_H
#define __OLED_DATA_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
  * @brief UTF-8编码单个汉字所占字节数
  */
#define OLED_CHN_CHAR_WIDTH     3

/**
  * @brief 16x16中文字符字模检索单元结构体
  */
typedef struct
{
    char Index[OLED_CHN_CHAR_WIDTH + 1]; /*!< UTF-8汉字字符索引（含末尾'\0'） */
    uint8_t Data[32];                    /*!< 16x16纵向取模点阵数据（共32字节） */
} ChineseCell_t;

extern const uint8_t OLED_F8x16[][16];     /*!< 宽8高16像素ASCII标准字符点阵字库 */
extern const uint8_t OLED_F6x8[][6];       /*!< 宽6高8像素ASCII紧凑字符点阵字库 */
extern const ChineseCell_t OLED_CF16x16[]; /*!< 宽16高16像素中文点阵字库 */
extern const uint8_t Diode[];              /*!< 16x16测试图标点阵数据 */
extern const uint8_t A1Data[];             /*!< 128x64四足机器人开机默认双目表情全屏图像点阵 */

#ifdef __cplusplus
}
#endif

#endif /* __OLED_DATA_H */
