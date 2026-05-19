/**
 ******************************************************************************
 * @file    main.h
 * @brief   系统主头文件
 *
 * 本文件包含了系统的通用宏定义和外部函数声明
 *
 * 包含的内容:
 * - 常用宏定义 (TRUE, FALSE, UNUSED)
 * - HAL库包含
 * - 系统初始化函数声明
 * - 外设句柄声明
 ******************************************************************************
 */

#ifndef MAIN_H
#define MAIN_H

#include "stdint.h"
#include "stdbool.h"

/** @brief 逻辑真 */
#ifndef TRUE
#define TRUE  1
#endif

/** @brief 逻辑假 */
#ifndef FALSE
#define FALSE 0
#endif

/** @brief 标记未使用的变量，避免编译警告 */
#define UNUSED(x) (void)(x)

#if defined(__ICCARM__)
#include <yvals.h>
#endif

#if defined(USE_HAL_DRIVER)
#include "stm32u5xx_hal.h"
#endif

/*============================================================================*
 *                          系统初始化函数声明
 *============================================================================*/

/** @brief 系统时钟配置函数 */
extern void SystemClock_Config(void);

/** @brief FreeRTOS初始化函数 */
extern void App_FREERTOS_Init(void);

/** @brief USB OTG FS PCD初始化函数 */
extern void MX_USB_OTG_FS_PCD_Init(void);

/** @brief USB设备初始化函数 */
extern void MX_USB_Device_Init(void);

/** @brief I2C1初始化函数（摄像头I2C） */
extern void MX_I2C1_Init(void);

/** @brief I2C2初始化函数（IMU I2C） */
extern void MX_I2C2_Init(void);

/** @brief DCMI摄像头接口初始化函数 */
extern void MX_DCMI_Init(void);

/** @brief DMA初始化函数 */
extern void MX_DMA_Init(void);

/** @brief SAI1音频接口初始化函数 */
extern void MX_SAI1_Init(void);

/** @brief GPIO初始化函数 */
extern void MX_GPIO_Init(void);

/*============================================================================*
 *                          外设句柄声明
 *============================================================================*/

/** @brief UART1句柄（调试输出） */
extern UART_HandleTypeDef huart1;

/** @brief I2C1句柄（摄像头I2C） */
extern I2C_HandleTypeDef hi2c1;

/** @brief I2C2句柄（IMU I2C） */
extern I2C_HandleTypeDef hi2c2;

/** @brief DCMI句柄（摄像头接口） */
extern DCMI_HandleTypeDef hdcmi;

/** @brief DMA DCMI句柄（摄像头DMA传输） */
extern DMA_HandleTypeDef hdma_dcmi;

/** @brief SAI1 Block A句柄（音频发送） */
extern SAI_HandleTypeDef hsai_BlockA1;

/** @brief SAI1 Block B句柄（音频接收） */
extern SAI_HandleTypeDef hsai_BlockB1;

/** @brief USB OTG FS PCD句柄 */
extern PCD_HandleTypeDef hpcd_USB_OTG_FS;

#endif
