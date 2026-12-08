/**
  ******************************************************************************
  * @file    system_stm32f1xx.c
  * @brief   CMSIS Cortex-M3系统底层启动初始化与SystemCoreClock主频同步更新文件
  ******************************************************************************
  */

#include "stm32f1xx.h"

#if !defined (HSE_VALUE)
  #define HSE_VALUE    8000000U /*!< 默认外部高速晶振频率：8MHz */
#endif

#if !defined (HSI_VALUE)
  #define HSI_VALUE    8000000U /*!< 默认内部高速RC振荡器频率：8MHz */
#endif

uint32_t SystemCoreClock = 8000000U; /*!< 当前CPU核心时钟HCLK频率全局变量（上电复位默认HSI 8MHz，HAL_RCC_ClockConfig后更新为72MHz） */
const uint8_t AHBPrescTable[16U] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9}; /*!< AHB总线分频移位查找表 */
const uint8_t APBPrescTable[8U]  = {0, 0, 0, 0, 1, 2, 3, 4};                         /*!< APB总线分频移位查找表 */

/**
  * @brief  芯片上电复位后由启动汇编startup_stm32f103xb.s在进入main()前调用的系统初始化函数
  * @note   初始化中断向量表基址配置，具体72MHz PLL锁相环时钟树由main()中的SystemClock_Config()配置
  * @param  无
  * @retval 无
  */
void SystemInit(void)
{
#if defined(USER_VECT_TAB_ADDRESS)
  SCB->VTOR = VECT_TAB_BASE_ADDRESS | VECT_TAB_OFFSET;
#endif
}

/**
  * @brief  读取RCC时钟配置寄存器CFGR的实时分频与倍频状态，重新计算并更新全局变量SystemCoreClock
  * @param  无
  * @retval 无
  */
void SystemCoreClockUpdate(void)
{
  uint32_t tmp = 0U, pllmull = 0U, pllsource = 0U;

  tmp = RCC->CFGR & RCC_CFGR_SWS;

  switch (tmp)
  {
    case 0x00U: /* HSI作为系统时钟源 */
      SystemCoreClock = HSI_VALUE;
      break;
    case 0x04U: /* HSE作为系统时钟源 */
      SystemCoreClock = HSE_VALUE;
      break;
    case 0x08U: /* PLL锁相环输出作为系统时钟源 */
      pllmull = RCC->CFGR & RCC_CFGR_PLLMULL;
      pllsource = RCC->CFGR & RCC_CFGR_PLLSRC;
      pllmull = (pllmull >> 18U) + 2U;

      if (pllsource == 0x00U)
      {
        SystemCoreClock = (HSI_VALUE >> 1U) * pllmull;
      }
      else
      {
        if ((RCC->CFGR & RCC_CFGR_PLLXTPRE) != (uint32_t)RESET)
        {
          SystemCoreClock = (HSE_VALUE >> 1U) * pllmull;
        }
        else
        {
          SystemCoreClock = HSE_VALUE * pllmull;
        }
      }
      break;
    default:
      SystemCoreClock = HSI_VALUE;
      break;
  }

  /* 根据AHB预分频系数计算最终HCLK核心频率 */
  tmp = AHBPrescTable[((RCC->CFGR & RCC_CFGR_HPRE) >> 4U)];
  SystemCoreClock >>= tmp;
}
