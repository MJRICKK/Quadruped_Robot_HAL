/**
  ******************************************************************************
  * @file    OLED.c
  * @brief   0.96寸128x64 SSD1306 OLED显示屏软件I2C(PB8=SCL, PB9=SDA)驱动及显存图形引擎HAL实现
  ******************************************************************************
  */

#include "main.h"
#include "OLED.h"
#include "Delay.h"
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <stdarg.h>

/**
  * @brief OLED本地显存镜像缓冲区（8页 x 128列 = 1024字节，每字节对应纵向8个像素点）
  */
uint8_t OLED_DisplayBuf[8][128];

/**
  * @brief  控制OLED软件I2C时钟线SCL(PB8)输出高低电平
  * @note   调用 HAL_GPIO_WritePin() 操作PB8开漏输出寄存器：传入0拉低总线，传入非0释放总线为高电平
  * @param  BitValue 目标逻辑电平（0=低电平，非0=高电平）
  * @retval 无
  */
void OLED_W_SCL(uint8_t BitValue)
{
    HAL_GPIO_WritePin(OLED_SCL_GPIO_Port, OLED_SCL_Pin, (BitValue != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/**
  * @brief  控制OLED软件I2C数据线SDA(PB9)输出高低电平
  * @note   调用 HAL_GPIO_WritePin() 操作PB9开漏输出寄存器：传入0拉低总线，传入非0释放总线为高电平
  * @param  BitValue 目标逻辑电平（0=低电平，非0=高电平）
  * @retval 无
  */
void OLED_W_SDA(uint8_t BitValue)
{
    HAL_GPIO_WritePin(OLED_SDA_GPIO_Port, OLED_SDA_Pin, (BitValue != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/**
  * @brief  初始化OLED供电稳定等待与软件I2C空闲总线电平
  * @note   PB8与PB9已在MX_GPIO_Init()中初始化为50MHz开漏输出模式(GPIO_MODE_OUTPUT_OD)；
  *         此处延时20ms等待OLED屏幕内部电荷泵上电稳定，并释放SCL和SDA为高电平空闲态
  * @param  无
  * @retval 无
  */
void OLED_GPIO_Init(void)
{
    Delay_ms(20U);
    OLED_W_SCL(1U);
    OLED_W_SDA(1U);
}

/**
  * @brief  产生软件I2C起始信号（SCL高电平期间SDA由高拉低）
  * @param  无
  * @retval 无
  */
void OLED_I2C_Start(void)
{
    OLED_W_SDA(1U);
    OLED_W_SCL(1U);
    OLED_W_SDA(0U);
    OLED_W_SCL(0U);
}

/**
  * @brief  产生软件I2C终止信号（SCL高电平期间SDA由低拉高）
  * @param  无
  * @retval 无
  */
void OLED_I2C_Stop(void)
{
    OLED_W_SDA(0U);
    OLED_W_SCL(1U);
    OLED_W_SDA(1U);
}

/**
  * @brief  通过软件I2C高位先行发送1个字节数据并输出第9个应答时钟
  * @param  Byte 待发送8位数据（0x00~0xFF）
  * @retval 无
  */
void OLED_I2C_SendByte(uint8_t Byte)
{
    uint8_t i;
    for (i = 0U; i < 8U; i++)
    {
        OLED_W_SDA((uint8_t)(!!(Byte & (0x80U >> i))));
        OLED_W_SCL(1U);
        OLED_W_SCL(0U);
    }
    OLED_W_SCL(1U);
    OLED_W_SCL(0U);
}

/**
  * @brief  向SSD1306控制器写入1字节控制命令（从机写地址0x78，控制字0x00）
  * @param  Command SSD1306寄存器控制指令字节
  * @retval 无
  */
void OLED_WriteCommand(uint8_t Command)
{
    OLED_I2C_Start();
    OLED_I2C_SendByte(0x78U);
    OLED_I2C_SendByte(0x00U);
    OLED_I2C_SendByte(Command);
    OLED_I2C_Stop();
}

/**
  * @brief  向SSD1306显存连续突发写入多字节显示数据（从机写地址0x78，控制字0x40）
  * @param  Data  待写入显存数据首地址
  * @param  Count 连续写入字节数
  * @retval 无
  */
void OLED_WriteData(uint8_t *Data, uint8_t Count)
{
    uint8_t i;
    OLED_I2C_Start();
    OLED_I2C_SendByte(0x78U);
    OLED_I2C_SendByte(0x40U);
    for (i = 0U; i < Count; i++)
    {
        OLED_I2C_SendByte(Data[i]);
    }
    OLED_I2C_Stop();
}

/**
  * @brief  初始化SSD1306 OLED控制器寄存器并开启屏幕显示
  * @param  无
  * @retval 无
  */
void OLED_Init(void)
{
    OLED_GPIO_Init();

    OLED_WriteCommand(0xAEU); /* 关闭显示以进行寄存器配置 */
    OLED_WriteCommand(0xD5U); /* 设置显示时钟分频比与振荡器频率 */
    OLED_WriteCommand(0x80U);
    OLED_WriteCommand(0xA8U); /* 设置多路复用率（64行 -> 0x3F） */
    OLED_WriteCommand(0x3FU);
    OLED_WriteCommand(0xD3U); /* 设置垂直显示偏移为0 */
    OLED_WriteCommand(0x00U);
    OLED_WriteCommand(0x40U); /* 设置显示起始行为第0行 */
    OLED_WriteCommand(0xA1U); /* 设置列段重映射（0xA1正常左右方向） */
    OLED_WriteCommand(0xC8U); /* 设置行扫描方向（0xC8正常上下方向） */
    OLED_WriteCommand(0xDAU); /* 设置COM硬件引脚序列配置 */
    OLED_WriteCommand(0x12U);
    OLED_WriteCommand(0x81U); /* 设置对比度等级 */
    OLED_WriteCommand(0xCFU);
    OLED_WriteCommand(0xD9U); /* 设置预充电周期 */
    OLED_WriteCommand(0xF1U);
    OLED_WriteCommand(0xDBU); /* 设置VCOMH反选电压等级 */
    OLED_WriteCommand(0x30U);
    OLED_WriteCommand(0xA4U); /* 恢复按GDDRAM显存内容输出显示 */
    OLED_WriteCommand(0xA6U); /* 设置正常亮暗极性显示（非反色） */
    OLED_WriteCommand(0x8DU); /* 使能内部DC-DC电荷泵升压电路 */
    OLED_WriteCommand(0x14U);
    OLED_WriteCommand(0xAFU); /* 开启OLED屏幕显示 */
}

/**
  * @brief  设置SSD1306显存写入目标页地址与列地址光标
  * @param  Page 页地址（0~7，每页高8像素）
  * @param  X    列地址（0~127）
  * @retval 无
  */
void OLED_SetCursor(uint8_t Page, uint8_t X)
{
    OLED_WriteCommand((uint8_t)(0xB0U | Page));
    OLED_WriteCommand((uint8_t)(0x10U | ((X & 0xF0U) >> 4U)));
    OLED_WriteCommand((uint8_t)(0x00U | (X & 0x0FU)));
}

/**
  * @brief  内部幂运算辅助函数（计算X的Y次方）
  * @param  X 底数
  * @param  Y 指数
  * @retval uint32_t X^Y 计算结果
  */
static uint32_t OLED_Pow(uint32_t X, uint32_t Y)
{
    uint32_t Result = 1U;
    while (Y--)
    {
        Result *= X;
    }
    return Result;
}

/**
  * @brief  采用射线奇偶法判断像素坐标(testx, testy)是否位于多边形内部
  * @param  nvert 多边形顶点数量
  * @param  vertx 顶点X坐标数组
  * @param  verty 顶点Y坐标数组
  * @param  testx 待测点X坐标
  * @param  testy 待测点Y坐标
  * @retval uint8_t 1=在多边形内部，0=在多边形外部
  */
static uint8_t OLED_pnpoly(uint8_t nvert, int16_t *vertx, int16_t *verty, int16_t testx, int16_t testy)
{
    int16_t i, j, c = 0;
    for (i = 0, j = (int16_t)nvert - 1; i < (int16_t)nvert; j = i++)
    {
        if (((verty[i] > testy) != (verty[j] > testy)) &&
            (testx < (vertx[j] - vertx[i]) * (testy - verty[i]) / (verty[j] - verty[i]) + vertx[i]))
        {
            c = !c;
        }
    }
    return (uint8_t)c;
}

/**
  * @brief  判断相对于圆心的偏移点(X, Y)是否处于指定起止角度扇区内
  * @param  X          相对圆心横坐标偏移
  * @param  Y          相对圆心纵坐标偏移
  * @param  StartAngle 起始角度（-180~180度，水平向右为0度，顺时针为正）
  * @param  EndAngle   终止角度（-180~180度）
  * @retval uint8_t    1=处于角度区间内，0=不在角度区间内
  */
static uint8_t OLED_IsInAngle(int16_t X, int16_t Y, int16_t StartAngle, int16_t EndAngle)
{
    int16_t PointAngle = (int16_t)(atan2((double)Y, (double)X) / 3.14 * 180.0);
    if (StartAngle < EndAngle)
    {
        if (PointAngle >= StartAngle && PointAngle <= EndAngle)
        {
            return 1U;
        }
    }
    else
    {
        if (PointAngle >= StartAngle || PointAngle <= EndAngle)
        {
            return 1U;
        }
    }
    return 0U;
}

/**
  * @brief  将本地1024字节显存缓冲区OLED_DisplayBuf整屏刷新至OLED硬件
  * @param  无
  * @retval 无
  */
void OLED_Update(void)
{
    uint8_t j;
    for (j = 0U; j < 8U; j++)
    {
        OLED_SetCursor(j, 0U);
        OLED_WriteData(OLED_DisplayBuf[j], 128U);
    }
}

/**
  * @brief  将本地显存缓冲区的指定矩形窗口局部刷新至OLED硬件
  * @param  X      刷新区域左上角横坐标（0~127）
  * @param  Y      刷新区域左上角纵坐标（0~63）
  * @param  Width  刷新区域像素宽度（0~128）
  * @param  Height 刷新区域像素高度（0~64）
  * @retval 无
  */
void OLED_UpdateArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
    uint8_t j;
    if (X > 127U || Y > 63U || Width == 0U || Height == 0U)
    {
        return;
    }
    if (X + Width > 128U)
    {
        Width = (uint8_t)(128U - X);
    }
    if (Y + Height > 64U)
    {
        Height = (uint8_t)(64U - Y);
    }

    for (j = (uint8_t)(Y / 8U); j < (uint8_t)((Y + Height - 1U) / 8U + 1U); j++)
    {
        OLED_SetCursor(j, X);
        OLED_WriteData(&OLED_DisplayBuf[j][X], Width);
    }
}

/**
  * @brief  清空整屏本地显存缓冲区（所有像素置0，需调用OLED_Update生效）
  * @param  无
  * @retval 无
  */
void OLED_Clear(void)
{
    uint8_t i, j;
    for (j = 0U; j < 8U; j++)
    {
        for (i = 0U; i < 128U; i++)
        {
            OLED_DisplayBuf[j][i] = 0x00U;
        }
    }
}

/**
  * @brief  将本地显存缓冲区指定矩形区域像素清零
  * @param  X      区域左上角横坐标（0~127）
  * @param  Y      区域左上角纵坐标（0~63）
  * @param  Width  区域像素宽度（0~128）
  * @param  Height 区域像素高度（0~64）
  * @retval 无
  */
void OLED_ClearArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
    uint8_t i, j;
    if (X > 127U || Y > 63U)
    {
        return;
    }
    if (X + Width > 128U)
    {
        Width = (uint8_t)(128U - X);
    }
    if (Y + Height > 64U)
    {
        Height = (uint8_t)(64U - Y);
    }

    for (j = Y; j < (uint8_t)(Y + Height); j++)
    {
        for (i = X; i < (uint8_t)(X + Width); i++)
        {
            OLED_DisplayBuf[j / 8U][i] &= (uint8_t)(~(0x01U << (j % 8U)));
        }
    }
}

/**
  * @brief  将整屏本地显存缓冲区所有像素按位取反
  * @param  无
  * @retval 无
  */
void OLED_Reverse(void)
{
    uint8_t i, j;
    for (j = 0U; j < 8U; j++)
    {
        for (i = 0U; i < 128U; i++)
        {
            OLED_DisplayBuf[j][i] ^= 0xFFU;
        }
    }
}

/**
  * @brief  将本地显存缓冲区指定矩形区域像素按位取反
  * @param  X      区域左上角横坐标（0~127）
  * @param  Y      区域左上角纵坐标（0~63）
  * @param  Width  区域像素宽度（0~128）
  * @param  Height 区域像素高度（0~64）
  * @retval 无
  */
void OLED_ReverseArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height)
{
    uint8_t i, j;
    if (X > 127U || Y > 63U)
    {
        return;
    }
    if (X + Width > 128U)
    {
        Width = (uint8_t)(128U - X);
    }
    if (Y + Height > 64U)
    {
        Height = (uint8_t)(64U - Y);
    }

    for (j = Y; j < (uint8_t)(Y + Height); j++)
    {
        for (i = X; i < (uint8_t)(X + Width); i++)
        {
            OLED_DisplayBuf[j / 8U][i] ^= (uint8_t)(0x01U << (j % 8U));
        }
    }
}

/**
  * @brief  在显存指定坐标绘制单个ASCII字符
  * @param  X        左上角横坐标（0~127）
  * @param  Y        左上角纵坐标（0~63）
  * @param  Char     待显示ASCII可见字符
  * @param  FontSize 字号（OLED_8X16 或 OLED_6X8）
  * @retval 无
  */
void OLED_ShowChar(uint8_t X, uint8_t Y, char Char, uint8_t FontSize)
{
    if (FontSize == OLED_8X16)
    {
        OLED_ShowImage(X, Y, 8U, 16U, OLED_F8x16[(uint8_t)(Char - ' ')]);
    }
    else if (FontSize == OLED_6X8)
    {
        OLED_ShowImage(X, Y, 6U, 8U, OLED_F6x8[(uint8_t)(Char - ' ')]);
    }
}

/**
  * @brief  在显存指定坐标绘制ASCII字符串
  * @param  X        左上角横坐标（0~127）
  * @param  Y        左上角纵坐标（0~63）
  * @param  String   以'\0'结尾的ASCII字符串
  * @param  FontSize 字号（OLED_8X16 或 OLED_6X8）
  * @retval 无
  */
void OLED_ShowString(uint8_t X, uint8_t Y, char *String, uint8_t FontSize)
{
    uint8_t i;
    for (i = 0U; String[i] != '\0'; i++)
    {
        OLED_ShowChar((uint8_t)(X + i * FontSize), Y, String[i], FontSize);
    }
}

/**
  * @brief  在显存指定坐标绘制十进制无符号正整数
  * @param  X        左上角横坐标（0~127）
  * @param  Y        左上角纵坐标（0~63）
  * @param  Number   无符号整数（0~4294967295）
  * @param  Length   固定显示位数（1~10）
  * @param  FontSize 字号（OLED_8X16 或 OLED_6X8）
  * @retval 无
  */
void OLED_ShowNum(uint8_t X, uint8_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize)
{
    uint8_t i;
    for (i = 0U; i < Length; i++)
    {
        OLED_ShowChar((uint8_t)(X + i * FontSize), Y,
                      (char)(Number / OLED_Pow(10U, (uint32_t)(Length - i - 1U)) % 10U + '0'), FontSize);
    }
}

/**
  * @brief  在显存指定坐标绘制带正负号的十进制有符号整数
  * @param  X        左上角横坐标（0~127）
  * @param  Y        左上角纵坐标（0~63）
  * @param  Number   有符号整数
  * @param  Length   数值部分显示位数（不含符号位）
  * @param  FontSize 字号（OLED_8X16 或 OLED_6X8）
  * @retval 无
  */
void OLED_ShowSignedNum(uint8_t X, uint8_t Y, int32_t Number, uint8_t Length, uint8_t FontSize)
{
    uint8_t i;
    uint32_t Number1;

    if (Number >= 0)
    {
        OLED_ShowChar(X, Y, '+', FontSize);
        Number1 = (uint32_t)Number;
    }
    else
    {
        OLED_ShowChar(X, Y, '-', FontSize);
        Number1 = (uint32_t)(-Number);
    }

    for (i = 0U; i < Length; i++)
    {
        OLED_ShowChar((uint8_t)(X + (i + 1U) * FontSize), Y,
                      (char)(Number1 / OLED_Pow(10U, (uint32_t)(Length - i - 1U)) % 10U + '0'), FontSize);
    }
}

/**
  * @brief  在显存指定坐标绘制十六进制无符号整数
  * @param  X        左上角横坐标（0~127）
  * @param  Y        左上角纵坐标（0~63）
  * @param  Number   待显示32位整数
  * @param  Length   十六进制位数（1~8）
  * @param  FontSize 字号（OLED_8X16 或 OLED_6X8）
  * @retval 无
  */
void OLED_ShowHexNum(uint8_t X, uint8_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize)
{
    uint8_t i, SingleNumber;
    for (i = 0U; i < Length; i++)
    {
        SingleNumber = (uint8_t)(Number / OLED_Pow(16U, (uint32_t)(Length - i - 1U)) % 16U);
        if (SingleNumber < 10U)
        {
            OLED_ShowChar((uint8_t)(X + i * FontSize), Y, (char)(SingleNumber + '0'), FontSize);
        }
        else
        {
            OLED_ShowChar((uint8_t)(X + i * FontSize), Y, (char)(SingleNumber - 10U + 'A'), FontSize);
        }
    }
}

/**
  * @brief  在显存指定坐标绘制二进制无符号整数
  * @param  X        左上角横坐标（0~127）
  * @param  Y        左上角纵坐标（0~63）
  * @param  Number   待显示整数
  * @param  Length   二进制位数（1~16）
  * @param  FontSize 字号（OLED_8X16 或 OLED_6X8）
  * @retval 无
  */
void OLED_ShowBinNum(uint8_t X, uint8_t Y, uint32_t Number, uint8_t Length, uint8_t FontSize)
{
    uint8_t i;
    for (i = 0U; i < Length; i++)
    {
        OLED_ShowChar((uint8_t)(X + i * FontSize), Y,
                      (char)(Number / OLED_Pow(2U, (uint32_t)(Length - i - 1U)) % 2U + '0'), FontSize);
    }
}

/**
  * @brief  在显存指定坐标绘制带正负号的十进制浮点数
  * @param  X         左上角横坐标（0~127）
  * @param  Y         左上角纵坐标（0~63）
  * @param  Number    双精度浮点数值
  * @param  IntLength 整数部分显示位数
  * @param  FraLength 小数部分显示位数
  * @param  FontSize  字号（OLED_8X16 或 OLED_6X8）
  * @retval 无
  */
void OLED_ShowFloatNum(uint8_t X, uint8_t Y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t FontSize)
{
    uint32_t Temp;

    if (Number >= 0.0)
    {
        OLED_ShowChar(X, Y, '+', FontSize);
    }
    else
    {
        OLED_ShowChar(X, Y, '-', FontSize);
        Number = -Number;
    }

    OLED_ShowNum((uint8_t)(X + FontSize), Y, (uint32_t)Number, IntLength, FontSize);
    OLED_ShowChar((uint8_t)(X + (IntLength + 1U) * FontSize), Y, '.', FontSize);

    Number -= (double)((uint32_t)Number);
    Temp = OLED_Pow(10U, FraLength);
    OLED_ShowNum((uint8_t)(X + (IntLength + 2U) * FontSize), Y,
                 ((uint32_t)(Number * (double)Temp)) % Temp, FraLength, FontSize);
}

/**
  * @brief  在显存指定坐标绘制16x16像素UTF-8中文字符串（检索OLED_CF16x16字模表）
  * @param  X       左上角横坐标（0~127）
  * @param  Y       左上角纵坐标（0~63）
  * @param  Chinese UTF-8编码全中文/全角字符串
  * @retval 无
  */
void OLED_ShowChinese(uint8_t X, uint8_t Y, char *Chinese)
{
    uint8_t pChinese = 0U;
    uint8_t pIndex;
    uint8_t i;
    char SingleChinese[OLED_CHN_CHAR_WIDTH + 1] = {0};

    for (i = 0U; Chinese[i] != '\0'; i++)
    {
        SingleChinese[pChinese] = Chinese[i];
        pChinese++;

        if (pChinese >= OLED_CHN_CHAR_WIDTH)
        {
            pChinese = 0U;
            for (pIndex = 0U; strcmp(OLED_CF16x16[pIndex].Index, "") != 0; pIndex++)
            {
                if (strcmp(OLED_CF16x16[pIndex].Index, SingleChinese) == 0)
                {
                    break;
                }
            }
            OLED_ShowImage((uint8_t)(X + ((i + 1U) / OLED_CHN_CHAR_WIDTH - 1U) * 16U), Y,
                           16U, 16U, OLED_CF16x16[pIndex].Data);
        }
    }
}

/**
  * @brief  在显存指定任意像素坐标绘制位图图像（支持跨页非对齐纵坐标拼接）
  * @param  X      左上角横坐标（0~127）
  * @param  Y      左上角纵坐标（0~63）
  * @param  Width  图像像素宽度（0~128）
  * @param  Height 图像像素高度（0~64）
  * @param  Image  纵向页式取模位图数据首地址
  * @retval 无
  */
void OLED_ShowImage(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, const uint8_t *Image)
{
    uint8_t i, j;

    if (X > 127U || Y > 63U || Width == 0U || Height == 0U)
    {
        return;
    }

    OLED_ClearArea(X, Y, Width, Height);

    for (j = 0U; j < (uint8_t)((Height - 1U) / 8U + 1U); j++)
    {
        for (i = 0U; i < Width; i++)
        {
            if (X + i > 127U)
            {
                break;
            }
            if (Y / 8U + j > 7U)
            {
                return;
            }

            OLED_DisplayBuf[Y / 8U + j][X + i] |= (uint8_t)(Image[j * Width + i] << (Y % 8U));

            if (Y / 8U + j + 1U > 7U)
            {
                continue;
            }

            OLED_DisplayBuf[Y / 8U + j + 1U][X + i] |= (uint8_t)(Image[j * Width + i] >> (8U - Y % 8U));
        }
    }
}

/**
  * @brief  在显存指定坐标执行可变参数格式化打印
  * @param  X        左上角横坐标（0~127）
  * @param  Y        左上角纵坐标（0~63）
  * @param  FontSize 字号（OLED_8X16 或 OLED_6X8）
  * @param  format   格式化字符串
  * @param  ...      可变参数列表
  * @retval 无
  */
void OLED_Printf(uint8_t X, uint8_t Y, uint8_t FontSize, char *format, ...)
{
    char String[30];
    va_list arg;
    va_start(arg, format);
    vsnprintf(String, sizeof(String), format, arg);
    va_end(arg);
    OLED_ShowString(X, Y, String, FontSize);
}

/**
  * @brief  在本地显存指定像素坐标点亮单个像素点
  * @param  X 像素横坐标（0~127）
  * @param  Y 像素纵坐标（0~63）
  * @retval 无
  */
void OLED_DrawPoint(uint8_t X, uint8_t Y)
{
    if (X > 127U || Y > 63U)
    {
        return;
    }
    OLED_DisplayBuf[Y / 8U][X] |= (uint8_t)(0x01U << (Y % 8U));
}

/**
  * @brief  读取本地显存指定像素坐标的当前亮灭状态
  * @param  X 像素横坐标（0~127）
  * @param  Y 像素纵坐标（0~63）
  * @retval uint8_t 1=点亮，0=熄灭
  */
uint8_t OLED_GetPoint(uint8_t X, uint8_t Y)
{
    if (X > 127U || Y > 63U)
    {
        return 0U;
    }
    if (OLED_DisplayBuf[Y / 8U][X] & (0x01U << (Y % 8U)))
    {
        return 1U;
    }
    return 0U;
}

/**
  * @brief  采用Bresenham整数直线算法在两点间绘制线段
  * @param  X0 起点横坐标（0~127）
  * @param  Y0 起点纵坐标（0~63）
  * @param  X1 终点横坐标（0~127）
  * @param  Y1 终点纵坐标（0~63）
  * @retval 无
  */
void OLED_DrawLine(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1)
{
    int16_t x, y, dx, dy, d, incrE, incrNE, temp;
    int16_t x0 = X0, y0 = Y0, x1 = X1, y1 = Y1;
    uint8_t yflag = 0U, xyflag = 0U;

    if (y0 == y1)
    {
        if (x0 > x1)
        {
            temp = x0;
            x0 = x1;
            x1 = temp;
        }
        for (x = x0; x <= x1; x++)
        {
            OLED_DrawPoint((uint8_t)x, (uint8_t)y0);
        }
    }
    else if (x0 == x1)
    {
        if (y0 > y1)
        {
            temp = y0;
            y0 = y1;
            y1 = temp;
        }
        for (y = y0; y <= y1; y++)
        {
            OLED_DrawPoint((uint8_t)x0, (uint8_t)y);
        }
    }
    else
    {
        if (x0 > x1)
        {
            temp = x0;
            x0 = x1;
            x1 = temp;
            temp = y0;
            y0 = y1;
            y1 = temp;
        }
        if (y0 > y1)
        {
            y0 = (int16_t)(-y0);
            y1 = (int16_t)(-y1);
            yflag = 1U;
        }
        if (y1 - y0 > x1 - x0)
        {
            temp = x0;
            x0 = y0;
            y0 = temp;
            temp = x1;
            x1 = y1;
            y1 = temp;
            xyflag = 1U;
        }

        dx = (int16_t)(x1 - x0);
        dy = (int16_t)(y1 - y0);
        incrE = (int16_t)(2 * dy);
        incrNE = (int16_t)(2 * (dy - dx));
        d = (int16_t)(2 * dy - dx);
        x = x0;
        y = y0;

        if (yflag && xyflag)      { OLED_DrawPoint((uint8_t)y, (uint8_t)(-x)); }
        else if (yflag)           { OLED_DrawPoint((uint8_t)x, (uint8_t)(-y)); }
        else if (xyflag)          { OLED_DrawPoint((uint8_t)y, (uint8_t)x); }
        else                      { OLED_DrawPoint((uint8_t)x, (uint8_t)y); }

        while (x < x1)
        {
            x++;
            if (d < 0)
            {
                d = (int16_t)(d + incrE);
            }
            else
            {
                y++;
                d = (int16_t)(d + incrNE);
            }

            if (yflag && xyflag)  { OLED_DrawPoint((uint8_t)y, (uint8_t)(-x)); }
            else if (yflag)       { OLED_DrawPoint((uint8_t)x, (uint8_t)(-y)); }
            else if (xyflag)      { OLED_DrawPoint((uint8_t)y, (uint8_t)x); }
            else                  { OLED_DrawPoint((uint8_t)x, (uint8_t)y); }
        }
    }
}

/**
  * @brief  在显存绘制空心或实心矩形
  * @param  X        矩形左上角横坐标（0~127）
  * @param  Y        矩形左上角纵坐标（0~63）
  * @param  Width    矩形像素宽度
  * @param  Height   矩形像素高度
  * @param  IsFilled 填充模式（OLED_UNFILLED 或 OLED_FILLED）
  * @retval 无
  */
void OLED_DrawRectangle(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height, uint8_t IsFilled)
{
    uint8_t i, j;
    if (!IsFilled)
    {
        for (i = X; i < (uint8_t)(X + Width); i++)
        {
            OLED_DrawPoint(i, Y);
            OLED_DrawPoint(i, (uint8_t)(Y + Height - 1U));
        }
        for (i = Y; i < (uint8_t)(Y + Height); i++)
        {
            OLED_DrawPoint(X, i);
            OLED_DrawPoint((uint8_t)(X + Width - 1U), i);
        }
    }
    else
    {
        for (i = X; i < (uint8_t)(X + Width); i++)
        {
            for (j = Y; j < (uint8_t)(Y + Height); j++)
            {
                OLED_DrawPoint(i, j);
            }
        }
    }
}

/**
  * @brief  在显存绘制空心或实心三角形
  * @param  X0       顶点1横坐标
  * @param  Y0       顶点1纵坐标
  * @param  X1       顶点2横坐标
  * @param  Y1       顶点2纵坐标
  * @param  X2       顶点3横坐标
  * @param  Y2       顶点3纵坐标
  * @param  IsFilled 填充模式（OLED_UNFILLED 或 OLED_FILLED）
  * @retval 无
  */
void OLED_DrawTriangle(uint8_t X0, uint8_t Y0, uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2, uint8_t IsFilled)
{
    uint8_t minx = X0, miny = Y0, maxx = X0, maxy = Y0;
    uint8_t i, j;
    int16_t vx[] = {X0, X1, X2};
    int16_t vy[] = {Y0, Y1, Y2};

    if (!IsFilled)
    {
        OLED_DrawLine(X0, Y0, X1, Y1);
        OLED_DrawLine(X0, Y0, X2, Y2);
        OLED_DrawLine(X1, Y1, X2, Y2);
    }
    else
    {
        if (X1 < minx) { minx = X1; }
        if (X2 < minx) { minx = X2; }
        if (Y1 < miny) { miny = Y1; }
        if (Y2 < miny) { miny = Y2; }
        if (X1 > maxx) { maxx = X1; }
        if (X2 > maxx) { maxx = X2; }
        if (Y1 > maxy) { maxy = Y1; }
        if (Y2 > maxy) { maxy = Y2; }

        for (i = minx; i <= maxx; i++)
        {
            for (j = miny; j <= maxy; j++)
            {
                if (OLED_pnpoly(3U, vx, vy, i, j))
                {
                    OLED_DrawPoint(i, j);
                }
            }
        }
    }
}

/**
  * @brief  采用Bresenham中点圆算法绘制空心或实心圆
  * @param  X        圆心横坐标（0~127）
  * @param  Y        圆心纵坐标（0~63）
  * @param  Radius   圆半径像素值
  * @param  IsFilled 填充模式（OLED_UNFILLED 或 OLED_FILLED）
  * @retval 无
  */
void OLED_DrawCircle(uint8_t X, uint8_t Y, uint8_t Radius, uint8_t IsFilled)
{
    int16_t x = 0, y = Radius, d = (int16_t)(1 - Radius), j;

    OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + y));
    OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y - y));
    OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y + x));
    OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y - x));

    if (IsFilled)
    {
        for (j = (int16_t)(-y); j < y; j++)
        {
            OLED_DrawPoint(X, (uint8_t)(Y + j));
        }
    }

    while (x < y)
    {
        x++;
        if (d < 0)
        {
            d = (int16_t)(d + 2 * x + 1);
        }
        else
        {
            y--;
            d = (int16_t)(d + 2 * (x - y) + 1);
        }

        OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + y));
        OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y + x));
        OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y - y));
        OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y - x));
        OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y - y));
        OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y - x));
        OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + y));
        OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y + x));

        if (IsFilled)
        {
            for (j = (int16_t)(-y); j < y; j++)
            {
                OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + j));
                OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + j));
            }
            for (j = (int16_t)(-x); j < x; j++)
            {
                OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y + j));
                OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y + j));
            }
        }
    }
}

/**
  * @brief  采用中点椭圆算法绘制空心或实心椭圆
  * @param  X        椭圆中心横坐标（0~127）
  * @param  Y        椭圆中心纵坐标（0~63）
  * @param  A        横向半轴像素长度
  * @param  B        纵向半轴像素长度
  * @param  IsFilled 填充模式（OLED_UNFILLED 或 OLED_FILLED）
  * @retval 无
  */
void OLED_DrawEllipse(uint8_t X, uint8_t Y, uint8_t A, uint8_t B, uint8_t IsFilled)
{
    int16_t x = 0, y = B, j;
    int16_t a = A, b = B;
    float d1, d2;

    d1 = (float)(b * b) + (float)(a * a) * ((float)(-b) + 0.5f);

    if (IsFilled)
    {
        for (j = (int16_t)(-y); j < y; j++)
        {
            OLED_DrawPoint(X, (uint8_t)(Y + j));
        }
    }

    OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + y));
    OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y - y));
    OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + y));
    OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y - y));

    while ((float)(b * b * (x + 1)) < (float)(a * a) * ((float)y - 0.5f))
    {
        if (d1 <= 0.0f)
        {
            d1 += (float)(b * b * (2 * x + 3));
        }
        else
        {
            d1 += (float)(b * b * (2 * x + 3) + a * a * (-2 * y + 2));
            y--;
        }
        x++;

        if (IsFilled)
        {
            for (j = (int16_t)(-y); j < y; j++)
            {
                OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + j));
                OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + j));
            }
        }

        OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + y));
        OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y - y));
        OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + y));
        OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y - y));
    }

    d2 = (float)(b * b) * ((float)x + 0.5f) * ((float)x + 0.5f) +
         (float)(a * a * (y - 1) * (y - 1)) - (float)(a * a * b * b);

    while (y > 0)
    {
        if (d2 <= 0.0f)
        {
            d2 += (float)(b * b * (2 * x + 2) + a * a * (-2 * y + 3));
            x++;
        }
        else
        {
            d2 += (float)(a * a * (-2 * y + 3));
        }
        y--;

        if (IsFilled)
        {
            for (j = (int16_t)(-y); j < y; j++)
            {
                OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + j));
                OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + j));
            }
        }

        OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + y));
        OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y - y));
        OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + y));
        OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y - y));
    }
}

/**
  * @brief  在显存绘制指定角度区间的圆弧或实心扇形
  * @param  X          圆心横坐标（0~127）
  * @param  Y          圆心纵坐标（0~63）
  * @param  Radius     圆弧半径
  * @param  StartAngle 起始角度（-180~180度）
  * @param  EndAngle   终止角度（-180~180度）
  * @param  IsFilled   填充模式（OLED_UNFILLED=圆弧，OLED_FILLED=扇形）
  * @retval 无
  */
void OLED_DrawArc(uint8_t X, uint8_t Y, uint8_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled)
{
    int16_t x = 0, y = Radius, d = (int16_t)(1 - Radius), j;

    if (OLED_IsInAngle(x, y, StartAngle, EndAngle))   { OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + y)); }
    if (OLED_IsInAngle(-x, -y, StartAngle, EndAngle)) { OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y - y)); }
    if (OLED_IsInAngle(y, x, StartAngle, EndAngle))   { OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y + x)); }
    if (OLED_IsInAngle(-y, -x, StartAngle, EndAngle)) { OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y - x)); }

    if (IsFilled)
    {
        for (j = (int16_t)(-y); j < y; j++)
        {
            if (OLED_IsInAngle(0, j, StartAngle, EndAngle))
            {
                OLED_DrawPoint(X, (uint8_t)(Y + j));
            }
        }
    }

    while (x < y)
    {
        x++;
        if (d < 0)
        {
            d = (int16_t)(d + 2 * x + 1);
        }
        else
        {
            y--;
            d = (int16_t)(d + 2 * (x - y) + 1);
        }

        if (OLED_IsInAngle(x, y, StartAngle, EndAngle))   { OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + y)); }
        if (OLED_IsInAngle(y, x, StartAngle, EndAngle))   { OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y + x)); }
        if (OLED_IsInAngle(-x, -y, StartAngle, EndAngle)) { OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y - y)); }
        if (OLED_IsInAngle(-y, -x, StartAngle, EndAngle)) { OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y - x)); }
        if (OLED_IsInAngle(x, -y, StartAngle, EndAngle))  { OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y - y)); }
        if (OLED_IsInAngle(y, -x, StartAngle, EndAngle))  { OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y - x)); }
        if (OLED_IsInAngle(-x, y, StartAngle, EndAngle))  { OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + y)); }
        if (OLED_IsInAngle(-y, x, StartAngle, EndAngle))  { OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y + x)); }

        if (IsFilled)
        {
            for (j = (int16_t)(-y); j < y; j++)
            {
                if (OLED_IsInAngle(x, j, StartAngle, EndAngle))  { OLED_DrawPoint((uint8_t)(X + x), (uint8_t)(Y + j)); }
                if (OLED_IsInAngle(-x, j, StartAngle, EndAngle)) { OLED_DrawPoint((uint8_t)(X - x), (uint8_t)(Y + j)); }
            }
            for (j = (int16_t)(-x); j < x; j++)
            {
                if (OLED_IsInAngle(-y, j, StartAngle, EndAngle)) { OLED_DrawPoint((uint8_t)(X - y), (uint8_t)(Y + j)); }
                if (OLED_IsInAngle(y, j, StartAngle, EndAngle))  { OLED_DrawPoint((uint8_t)(X + y), (uint8_t)(Y + j)); }
            }
        }
    }
}
