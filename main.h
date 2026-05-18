#ifndef MAIN_H
#define MAIN_H

#include "stdint.h"
#include "stdbool.h"

#ifndef TRUE
#define TRUE  1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#define UNUSED(x) (void)(x)

#if defined(__ICCARM__)
#include <yvals.h>
#endif

#if defined(USE_HAL_DRIVER)
#include "stm32u5xx_hal.h"
#endif

extern void SystemClock_Config(void);
extern void App_FREERTOS_Init(void);
extern void MX_USB_OTG_FS_PCD_Init(void);
extern void MX_USB_Device_Init(void);
extern void MX_I2C1_Init(void);
extern void MX_I2C2_Init(void);
extern void MX_DCMI_Init(void);
extern void MX_DMA_Init(void);
extern void MX_SAI1_Init(void);
extern void MX_GPIO_Init(void);

extern UART_HandleTypeDef huart1;

extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c2;

extern DCMI_HandleTypeDef hdcmi;
extern DMA_HandleTypeDef hdma_dcmi;

extern SAI_HandleTypeDef hsai_BlockA1;
extern SAI_HandleTypeDef hsai_BlockB1;

extern PCD_HandleTypeDef hpcd_USB_OTG_FS;

#endif
