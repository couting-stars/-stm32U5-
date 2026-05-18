/**
 ******************************************************************************
 * @file    main.c
 * @brief   STM32U5 主程序入口和初始化
 *
 * 本文件是智能眼镜项目的入口点，负责:
 * 1. 系统时钟配置
 * 2. GPIO初始化（USB、摄像头等）
 * 3. 外设初始化（I2C、DCMI、SAI、USB）
 * 4. 启动FreeRTOS调度器
 *
 * @note
 * - 使用HSE晶振（8MHz）作为PLL输入
 * - 系统时钟配置为160MHz
 * - I2C1用于摄像头SCCB通信
 * - I2C2用于IMU传感器通信
 * - DCMI用于摄像头数据采集
 * - SAI1用于音频采集
 * - USB OTG FS用于复合设备通信
 ******************************************************************************
 */

#include "main.h"
#include "app_freertos.h"
#include "i2c.h"
#include "camera.h"
#include "usbd_conf.h"

/*============================================================================*
 *                              全局外设句柄
 *============================================================================*/

/** @brief UART1句柄（调试串口） */
UART_HandleTypeDef huart1;

/** @brief I2C1句柄 - 摄像头SCCB通信 */
I2C_HandleTypeDef hi2c1;

/** @brief I2C2句柄 - IMU传感器通信 */
I2C_HandleTypeDef hi2c2;

/** @brief DCMI句柄 - 摄像头数据采集接口 */
DCMI_HandleTypeDef hdcmi;

/** @brief DCMI DMA句柄 - 摄像头数据传输 */
DMA_HandleTypeDef hdma_dcmi;

/** @brief SAI1 Block A句柄 - 音频采集 */
SAI_HandleTypeDef hsai_BlockA1;

/** @brief SAI1 Block B句柄 - 音频采集（备用） */
SAI_HandleTypeDef hsai_BlockB1;

/** @brief USB PCD句柄 - USB OTG FS控制器 */
PCD_HandleTypeDef hpcd_USB_OTG_FS;

/*============================================================================*
 *                              静态函数声明
 *============================================================================*/

/** @brief 系统时钟配置函数 */
static void SystemClock_Config(void);

/** @brief GPIO初始化函数 */
static void MX_GPIO_Init(void);

/** @brief I2C1初始化函数 */
static void MX_I2C1_Init(void);

/** @brief I2C2初始化函数 */
static void MX_I2C2_Init(void);

/** @brief DCMI初始化函数 */
static void MX_DCMI_Init(void);

/** @brief DMA初始化函数 */
static void MX_DMA_Init(void);

/** @brief SAI1初始化函数 */
static void MX_SAI1_Init(void);

/** @brief USB OTG FS PCD初始化函数 */
static void MX_USB_OTG_FS_PCD_Init(void);

/*============================================================================*
 *                              主函数入口
 *============================================================================*/

/**
 * @brief 主函数入口
 * @note 程序执行流程:
 *       1. HAL库初始化
 *       2. 配置系统时钟
 *       3. 初始化所有外设
 *       4. 初始化I2C抽象层
 *       5. 启动FreeRTOS调度器（永不返回）
 */
int main(void)
{
    /* 初始化HAL库 */
    HAL_Init();

    /* 配置系统时钟: PLL -> 160MHz */
    SystemClock_Config();

    /* 初始化GPIO */
    MX_GPIO_Init();

    /* 初始化I2C1 - 摄像头通信 */
    MX_I2C1_Init();

    /* 初始化I2C2 - IMU通信 */
    MX_I2C2_Init();

    /* 初始化DMA */
    MX_DMA_Init();

    /* 初始化DCMI - 摄像头接口 */
    MX_DCMI_Init();

    /* 初始化SAI1 - 音频接口 */
    MX_SAI1_Init();

    /* 初始化USB OTG FS - USB复合设备 */
    MX_USB_OTG_FS_PCD_Init();

    /* 初始化I2C抽象层 */
    I2C_Init(I2C_INSTANCE_CAMERA, &hi2c1);
    I2C_Init(I2C_INSTANCE_IMU, &hi2c2);

    /* 启动FreeRTOS调度器 */
    App_FREERTOS_Init();

    /* 正常情况下不会执行到这里 */
    for (;;)
    {
    }
}

/*============================================================================*
 *                          系统时钟配置
 *============================================================================*/

/**
 * @brief 配置系统时钟
 * @note 时钟树:
 *       - HSE = 8MHz (外部晶振)
 *       - PLLCLK = 160MHz (8MHz * 40 / 2 / 2)
 *       - HCLK = 160MHz (AHB总线)
 *       - PCLK1 = 160MHz (APB1总线)
 *       - PCLK2 = 160MHz (APB2总线)
 *
 *       PLL参数:
 *       - PLL输入分频: PLLM = 2
 *       - PLL倍频: PLLN = 40
 *       - PLL输出分频: PLLP = 2
 *       - PLL R输出分频: PLLR = 2
 */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /* 使能电源时钟 */
    __HAL_RCC_PWR_CLK_ENABLE();

    /* 配置电压调节器为SCALE1模式（高性能） */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    /* 配置HSE晶振 */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;                    /* 外部晶振使能 */
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;               /* PLL使能 */
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;       /* PLL输入源: HSE */

    /* PLL分频和倍频配置 */
    RCC_OscInitStruct.PLL.PLLM = 2;    /* PLLM = 2, 输入分频 */
    RCC_OscInitStruct.PLL.PLLN = 40;   /* PLLN = 40, 倍频 */
    RCC_OscInitStruct.PLL.PLLP = 2;    /* PLLP = 2, P输出分频 */
    RCC_OscInitStruct.PLL.PLLQ = 2;    /* PLLQ = 2, Q输出分频 */
    RCC_OscInitStruct.PLL.PLLR = 2;    /* PLLR = 2, R输出分频 */

    /* PLL相位域选择 */
    RCC_OscInitStruct.PLL.PLLRGE = RCC_PLLVCIRANGE_1;  /* 频率范围1 */
    RCC_OscInitStruct.PLL.PLLVCOL = RCC_PLLVCORANGE_WIDE; /* 宽电压范围 */

    /* 配置振荡器 */
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        /* 振荡器配置失败处理 */
    }

    /* 配置时钟分配 */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK   |  /* AHB时钟 */
                                  RCC_CLOCKTYPE_SYSCLK |  /* 系统时钟 */
                                  RCC_CLOCKTYPE_PCLK1  |  /* APB1时钟 */
                                  RCC_CLOCKTYPE_PCLK2;   /* APB2时钟 */
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK; /* 系统时钟源: PLL */
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;        /* HCLK = SYSCLK / 1 = 160MHz */
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;         /* PCLK1 = HCLK / 1 = 160MHz */
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;         /* PCLK2 = HCLK / 1 = 160MHz */

    /* 配置Flash访问延迟（160MHz需要6个等待周期） */
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, 0x00000004U) != HAL_OK)
    {
        /* 时钟配置失败处理 */
    }
}

/*============================================================================*
 *                          GPIO初始化
 *============================================================================*/

/**
 * @brief 初始化GPIO
 * @note 配置的GPIO:
 *       - PA4: USB DM (AF10 OTG_FS)
 *       - PA5: USB DP (AF10 OTG_FS) + LED (如果需要)
 *       - PA11: USB D- (AF10 OTG_FS)
 *       - PA12: USB D+ (AF10 OTG_FS)
 */
static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* 使能GPIO时钟 */
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();

    /* 配置PA5为推挽输出（LED指示） */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 配置PA4为复用功能 (USB SOF) */
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF10_OTG_FS;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 配置PA5为复用功能 (USB其他) */
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF10_OTG_FS;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 配置PA11 (USB D-) */
    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF10_OTG_FS;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* 配置PA12 (USB D+) */
    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF10_OTG_FS;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/*============================================================================*
 *                          I2C1初始化 - 摄像头
 *============================================================================*/

/**
 * @brief 初始化I2C1用于摄像头SCCB通信
 * @note I2C1配置:
 *       - 通信速率: 400kHz (Fast Mode)
 *       - 7位地址模式
 *       - 无通用呼叫
 *       - 无时钟延展
 *
 *       引脚:
 *       - I2C1_SCL: PB6 (可能需要重映射)
 *       - I2C1_SDA: PB7 (可能需要重映射)
 */
static void MX_I2C1_Init(void)
{
    hi2c1.Instance = I2C1;
    hi2c1.Init.Timing = 0x20303E5D;           /* 400kHz @ 160MHz */
    hi2c1.Init.OwnAddress1 = 0;                /* 不使用自身地址 */
    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;  /* 7位地址 */
    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE; /* 单地址 */
    hi2c1.Init.OwnAddress2 = 0;
    hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;  /* 禁用通用呼叫 */
    hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;      /* 启用时钟延展 */

    if (HAL_I2C_Init(&hi2c1) != HAL_OK)
    {
        /* I2C初始化失败处理 */
    }
}

/*============================================================================*
 *                          I2C2初始化 - IMU
 *============================================================================*/

/**
 * @brief 初始化I2C2用于IMU传感器通信
 * @note I2C2配置与I2C1相同
 *       引脚:
 *       - I2C2_SCL: PB10
 *       - I2C2_SDA: PB11
 */
static void MX_I2C2_Init(void)
{
    hi2c2.Instance = I2C2;
    hi2c2.Init.Timing = 0x20303E5D;           /* 400kHz @ 160MHz */
    hi2c2.Init.OwnAddress1 = 0;
    hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c2.Init.OwnAddress2 = 0;
    hi2c2.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
    hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

    if (HAL_I2C_Init(&hi2c2) != HAL_OK)
    {
        /* I2C初始化失败处理 */
    }
}

/*============================================================================*
 *                          DMA初始化
 *============================================================================*/

/**
 * @brief 初始化DMA用于数据传输
 * @note DMA通道分配:
 *       - DMA1_Channel1: DCMI数据传输
 *       - DMA1_Channel2: 备用
 *       - DMA1_Channel3: 备用
 *
 *       中断优先级: 6 (中等优先级)
 */
static void MX_DMA_Init(void)
{
    /* 使能DMAMUX和DMA1时钟 */
    __HAL_RCC_DMAMUX1_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();

    /* 配置DMA1_Channel1中断 (DCMI) */
    HAL_NVIC_SetPriority(DMA1_Channel1_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel1_IRQn);

    /* 配置DMA1_Channel2中断 */
    HAL_NVIC_SetPriority(DMA1_Channel2_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel2_IRQn);

    /* 配置DMA1_Channel3中断 */
    HAL_NVIC_SetPriority(DMA1_Channel3_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel3_IRQn);
}

/*============================================================================*
 *                          DCMI初始化
 *============================================================================*/

/**
 * @brief 初始化DCMI接口用于摄像头数据采集
 * @note DCMI配置:
 *       - 硬件同步模式 (VSYNC/HSYNC)
 *       - 上升沿采样
 *       - 8位数据宽度
 *       - JPEG模式使能
 *       - 捕获所有帧
 *
 *       DCMI引脚 (摄像头接口):
 *       - DCMI_D0-D7: 数据总线
 *       - DCMI_HSYNC: 行同步
 *       - DCMI_VSYNC: 帧同步
 *       - DCMI_PCLK: 像素时钟
 */
static void MX_DCMI_Init(void)
{
    hdcmi.Instance = DCMI;
    hdcmi.Init.SynchroMode = DCMI_SYNCHRO_HARDWARE;    /* 硬件同步 */
    hdcmi.Init.PCKPolarity = DCMI_PCKPOLARITY_RISING;   /* 上升沿采样 */
    hdcmi.Init.VSPolarity = DCMI_VSPOLARITY_LOW;        /* 低电平VSYNC */
    hdcmi.Init.HSPolarity = DCMI_HSPOLARITY_LOW;        /* 低电平HSYNC */
    hdcmi.Init.CaptureRate = DCMI_CR_ALL_FRAME;          /* 捕获所有帧 */
    hdcmi.Init.ExtendedDataMode = DCMI_EXTEND_DATA_8B;   /* 8位数据模式 */
    hdcmi.Init.JPEGMode = DCMI_JPEG_ENABLE;              /* JPEG模式使能 */
    hdcmi.Init.ByteSelectMode = DCMI_BSM_ALL;            /* 捕获所有字节 */
    hdcmi.Init.ByteSelectStart = DCMI_BSS_ODD;           /* 从奇数字节开始 */
    hdcmi.Init.LineSelectMode = DCMI_LSM_ALL;             /* 捕获所有行 */
    hdcmi.Init.LineSelectStart = DCMI_LSS_ODD;           /* 从奇数行开始 */

    if (HAL_DCMI_Init(&hdcmi) != HAL_OK)
    {
        /* DCMI初始化失败处理 */
    }
}

/*============================================================================*
 *                          SAI1初始化
 *============================================================================*/

/**
 * @brief 初始化SAI1用于音频采集
 * @note SAI1配置:
 *       - 主设备发送模式
 *       - 异步模式
 *       - 48kHz采样率
 *       - I2S标准协议
 *       - 16位数据宽度
 *       - 双声道 (2个声道)
 *
 *       SAI1引脚:
 *       - SAI1_SCK: 串行时钟
 *       - SAI1_FS: 帧同步 (左右声道选择)
 *       - SAI1_SD: 串行数据
 */
static void MX_SAI1_Init(void)
{
    hsai_BlockA1.Instance = SAI1_Block_A;
    hsai_BlockA1.Init.AudioMode = SAI_MODEMASTER_TX;        /* 主设备发送 */
    hsai_BlockA1.Init.Synchro = SAI_ASYNCHRONOUS;           /* 异步模式 */
    hsai_BlockA1.Init.OutputDrive = SAI_OUTPUTDRIVE_DISABLE;  /* 禁用输出驱动 */
    hsai_BlockA1.Init.NoDivider = SAI_MASTERDIVIDER_ENABLE;   /* 使能主时钟分频器 */
    hsai_BlockA1.Init.FIFOThreshold = SAI_FIFOTHRESHOLD_EMPTY; /* FIFO阈值 */
    hsai_BlockA1.Init.AudioFrequency = 48000;                 /* 48kHz采样率 */
    hsai_BlockA1.Init.MonoStereoMode = SAI_MONOMODE;         /* 单声道模式 */
    hsai_BlockA1.Init.CompandingMode = SAI_NOCOMPANDING;      /* 无压扩 */
    hsai_BlockA1.Init.TriState = SAI_OUTPUT_NOT_RELEASED;     /* 输出状态 */

    if (HAL_SAI_InitProtocol(&hsai_BlockA1, SAI_I2S_STANDARD, SAI_PROTOCOL_DATASIZE_16BIT, 2) != HAL_OK)
    {
        /* SAI初始化失败处理 */
    }
}

/*============================================================================*
 *                          USB OTG FS初始化
 *============================================================================*/

/**
 * @brief 初始化USB OTG FS控制器
 * @note USB配置:
 *       - 全速模式 (12Mbps)
 *       - 内置PHY
 *       - 6个端点
 *       - 禁用VBUS检测
 *       - 禁用低功耗模式
 *
 *       USB引脚:
 *       - PA11: USB_D- (DM)
 *       - PA12: USB_D+ (DP)
 */
static void MX_USB_OTG_FS_PCD_Init(void)
{
    hpcd_USB_OTG_FS.Instance = USB_OTG_FS;
    hpcd_USB_OTG_FS.Init.dev_endpoints = 6;                    /* 6个端点 */
    hpcd_USB_OTG_FS.Init.speed = PCD_SPEED_FULL;               /* 全速 */
    hpcd_USB_OTG_FS.Init.phy_itface = PCD_PHY_EMBEDDED;       /* 内置PHY */
    hpcd_USB_OTG_FS.Init.Sof_enable = DISABLE;                  /* 禁用SOF中断 */
    hpcd_USB_OTG_FS.Init.low_power_enable = DISABLE;            /* 禁用低功耗 */
    hpcd_USB_OTG_FS.Init.lpm_enable = DISABLE;                  /* 禁用LPM */
    hpcd_USB_OTG_FS.Init.battery_charging_enable = DISABLE;      /* 禁用充电检测 */
    hpcd_USB_OTG_FS.Init.vbus_sensing_enable = DISABLE;         /* 禁用VBUS检测 */
    hpcd_USB_OTG_FS.Init.use_dedicated_ep1 = DISABLE;          /* 禁用专用EP1 */

    if (HAL_PCD_Init(&hpcd_USB_OTG_FS) != HAL_OK)
    {
        /* USB初始化失败处理 */
    }
}

/*============================================================================*
 *                          HAL库回调函数
 *============================================================================*/

/**
 * @brief MSP初始化回调
 * @note 在HAL库外设初始化时自动调用
 *       可在此配置GPIO、中断等
 */
void HAL_MspInit(void)
{
    /* 在此添加外设的低级初始化代码 */
}

/**
 * @brief MSP反初始化回调
 * @note 在HAL库外设反初始化时自动调用
 */
void HAL_MspDeInit(void)
{
    /* 在此添加外设的低级反初始化代码 */
}

/*============================================================================*
 *                          中断处理函数
 *============================================================================*/

/**
 * @brief DMA1_Channel1中断处理 (DCMI DMA)
 * @note 处理摄像头数据的DMA传输完成和错误
 */
void DMA1_Channel1_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_dcmi);
}

/**
 * @brief DCMI中断处理
 * @note 处理摄像头同步信号和错误
 */
void DCMI_IRQHandler(void)
{
    HAL_DCMI_IRQHandler(&hdcmi);
}

/**
 * @brief USB OTG FS中断处理
 * @note 处理USB传输、复位、挂起等事件
 */
void USB_OTG_FS_IRQHandler(void)
{
    HAL_PCD_IRQHandler(&hpcd_USB_OTG_FS);
}
