/**
 ******************************************************************************
 * @file    stm32u5xx_it.h
 * @brief   STM32U5 中断处理函数声明头文件
 *
 * 本文件声明了所有中断服务程序(ISR)的函数原型
 *
 * @note
 * - 异常处理函数 (NMI、HardFault等)
 * - DMA中断处理 (DCMI、备用通道)
 * - DCMI摄像头中断
 * - I2C事件和错误中断
 * - USB OTG FS中断
 * - GPIO外部中断 (EXTI)
 ******************************************************************************
 */

#ifndef STM32U5xx_IT_H
#define STM32U5xx_IT_H

#include "main.h"

/*============================================================================*
 *                          异常处理函数声明
 *============================================================================*/

/** @brief 不可屏蔽中断 (NMI)处理函数 */
void NMI_Handler(void);

/** @brief 硬件错误处理函数 */
void HardFault_Handler(void);

/** @brief 内存管理错误处理函数 */
void MemManage_Handler(void);

/** @brief 总线错误处理函数 */
void BusFault_Handler(void);

/** @brief 用法错误处理函数 */
void UsageFault_Handler(void);

/** @brief 系统服务调用处理函数 */
void SVC_Handler(void);

/** @brief 调试监视器处理函数 */
void DebugMon_Handler(void);

/** @brief 挂起请求处理函数 */
void PendSV_Handler(void);

/** @brief 系统时钟节拍处理函数 */
void SysTick_Handler(void);

/*============================================================================*
 *                          DMA中断处理函数声明
 *============================================================================*/

/** @brief DMA1通道1中断处理函数 (DCMI摄像头数据) */
void DMA1_Channel1_IRQHandler(void);

/** @brief DMA1通道2中断处理函数 (备用) */
void DMA1_Channel2_IRQHandler(void);

/** @brief DMA1通道3中断处理函数 (备用) */
void DMA1_Channel3_IRQHandler(void);

/** @brief DMA1通道4中断处理函数 (备用) */
void DMA1_Channel4_IRQHandler(void);

/** @brief DMA1通道5中断处理函数 (备用) */
void DMA1_Channel5_IRQHandler(void);

/** @brief DMA1通道6中断处理函数 (备用) */
void DMA1_Channel6_IRQHandler(void);

/*============================================================================*
 *                          DCMI中断处理函数声明
 *============================================================================*/

/** @brief DCMI摄像头接口中断处理函数 */
void DCMI_IRQHandler(void);

/*============================================================================*
 *                          I2C中断处理函数声明
 *============================================================================*/

/** @brief I2C1事件中断处理函数 */
void I2C1_EV_IRQHandler(void);

/** @brief I2C1错误中断处理函数 */
void I2C1_ER_IRQHandler(void);

/** @brief I2C2事件中断处理函数 */
void I2C2_EV_IRQHandler(void);

/** @brief I2C2错误中断处理函数 */
void I2C2_ER_IRQHandler(void);

/*============================================================================*
 *                          USB中断处理函数声明
 *============================================================================*/

/** @brief USB OTG FS全局中断处理函数 */
void USB_OTG_FS_IRQHandler(void);

/*============================================================================*
 *                          EXTI外部中断处理函数声明
 *============================================================================*/

/** @brief EXTI线0中断处理函数 */
void EXTI0_IRQHandler(void);

/** @brief EXTI线1中断处理函数 */
void EXTI1_IRQHandler(void);

/** @brief EXTI线2中断处理函数 */
void EXTI2_IRQHandler(void);

/** @brief EXTI线3中断处理函数 */
void EXTI3_IRQHandler(void);

/** @brief EXTI线4中断处理函数 */
void EXTI4_IRQHandler(void);

/** @brief EXTI线5-9中断处理函数 */
void EXTI9_5_IRQHandler(void);

/** @brief EXTI线10-15中断处理函数 */
void EXTI15_10_IRQHandler(void);

#endif /* STM32U5xx_IT_H */
