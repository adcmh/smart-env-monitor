#include "stm32f10x_it.h"

/**
  * @brief  NMI异常处理
  * @param  无
  * @retval 无
  */
void NMI_Handler(void)
{
}

/**
  * @brief  硬件错误异常处理
  * @param  无
  * @retval 无
  */
void HardFault_Handler(void)
{
    while(1);
}

/**
  * @brief  内存管理异常处理
  * @param  无
  * @retval 无
  */
void MemManage_Handler(void)
{
    while(1);
}

/**
  * @brief  总线错误异常处理
  * @param  无
  * @retval 无
  */
void BusFault_Handler(void)
{
    while(1);
}

/**
  * @brief  用法错误异常处理
  * @param  无
  * @retval 无
  */
void UsageFault_Handler(void)
{
    while(1);
}

/**
  * @brief  SVCall异常处理
  * @param  无
  * @retval 无
  */
void SVC_Handler(void)
{
}

/**
  * @brief  调试监视异常处理
  * @param  无
  * @retval 无
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  PendSV异常处理
  * @param  无
  * @retval 无
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  SysTick异常处理
  * @param  无
  * @retval 无
  */
void SysTick_Handler(void)
{
    // 由delay模块处理
}
