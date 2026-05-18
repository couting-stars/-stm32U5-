/**
 ******************************************************************************
 * @file    stm32u5xx_it.c
 * @brief   STM32U5 中断处理函数实现
 *
 * 本文件实现了所有中断服务程序(ISR)
 *
 * @note
 * - 异常处理进入死循环，便于调试
 * - 使用HAL库的中断处理函数
 * - EXTI中断统一调用HAL库处理
 ******************************************************************************
 */

#include "stm32u5xx_it.h"
#include "main.h"

/* 外部变量声明 - 外设句柄 */
extern PCD_HandleTypeDef hpcd_USB_OTG_FS;
extern DMA_HandleTypeDef hdma_dcmi;
extern DCMI_HandleTypeDef hdcmi;
extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c2;

/*============================================================================*
 *                          异常处理函数实现
 *============================================================================*/

/**
 * @brief 不可屏蔽中断处理
 * @note 进入死循环，通常由看门狗或时钟失效触发
 */
void NMI_Handler(void)
{
    while (1)
    {
    }
}

/**
 * @brief 硬件错误处理
 * @note 通常由访问无效内存地址触发
 */
void HardFault_Handler(void)
{
    while (1)
    {
    }
}

/**
 * @brief 内存管理错误处理
 * @note MPU访问违规触发
 */
void MemManage_Handler(void)
{
    while (1)
    {
    }
}

/**
 * @brief 总线错误处理
 * @note 总线访问错误触发
 */
void BusFault_Handler(void)
{
    while (1)
    {
    }
}

/**
 * @brief 用法错误处理
 * @note 非法指令或状态触发
 */
void UsageFault_Handler(void)
{
    while (1)
    {
    }
}

/**
 * @brief 系统服务调用处理
 * @note ARM SVC指令触发
 */
void SVC_Handler(void)
{
}

/**
 * @brief 调试监视器处理
 * @note 调试相关事件触发
 */
void DebugMon_Handler(void)
{
}

/**
 * @brief 挂起请求处理
 * @note 任务切换请求
 */
void PendSV_Handler(void)
{
}

/**
 * @brief 系统时钟节拍处理
 * @note 调用HAL_IncTick更新系统时间
 *       为FreeRTOS提供时基
 */
void SysTick_Handler(void)
{
    HAL_IncTick();
}

/*============================================================================*
 *                          DMA中断处理实现
 *============================================================================*/

/**
 * @brief DMA1通道1中断处理 (DCMI)
 * @note 处理摄像头DMA传输完成和错误
 */
void DMA1_Channel1_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_dcmi);
}

/**
 * @brief DMA1通道2中断处理 (备用)
 */
void DMA1_Channel2_IRQHandler(void)
{
}

/**
 * @brief DMA1通道3中断处理 (备用)
 */
void DMA1_Channel3_IRQHandler(void)
{
}

/**
 * @brief DMA1通道4中断处理 (备用)
 */
void DMA1_Channel4_IRQHandler(void)
{
}

/**
 * @brief DMA1通道5中断处理 (备用)
 */
void DMA1_Channel5_IRQHandler(void)
{
}

/**
 * @brief DMA1通道6中断处理 (备用)
 */
void DMA1_Channel6_IRQHandler(void)
{
}

/*============================================================================*
 *                          DCMI中断处理实现
 *============================================================================*/

/**
 * @brief DCMI摄像头接口中断处理
 * @note 处理帧同步、行同步和错误事件
 */
void DCMI_IRQHandler(void)
{
    HAL_DCMI_IRQHandler(&hdcmi);
}

/*============================================================================*
 *                          I2C中断处理实现
 *============================================================================*/

/**
 * @brief I2C1事件中断处理
 * @note 处理I2C1的EV事件（地址匹配、发送完成、接收完成等）
 */
void I2C1_EV_IRQHandler(void)
{
    HAL_I2C_EV_IRQHandler(&hi2c1);
}

/**
 * @brief I2C1错误中断处理
 * @note 处理I2C1的ER事件（总线错误、ACK失败、超时等）
 */
void I2C1_ER_IRQHandler(void)
{
    HAL_I2C_ER_IRQHandler(&hi2c1);
}

/**
 * @brief I2C2事件中断处理
 */
void I2C2_EV_IRQHandler(void)
{
    HAL_I2C_EV_IRQHandler(&hi2c2);
}

/**
 * @brief I2C2错误中断处理
 */
void I2C2_ER_IRQHandler(void)
{
    HAL_I2C_ER_IRQHandler(&hi2c2);
}

/*============================================================================*
 *                          USB中断处理实现
 *============================================================================*/

/**
 * @brief USB OTG FS全局中断处理
 * @note 处理USB所有事件:
 *       - 设备模式事件（连接、断开、复位等）
 *       - 端点传输完成事件
 *       - SOF事件
 *       - 挂起/恢复事件
 */
void USB_OTG_FS_IRQHandler(void)
{
    HAL_PCD_IRQHandler(&hpcd_USB_OTG_FS);
}

/*============================================================================*
 *                          EXTI中断处理实现
 *============================================================================*/

/**
 * @brief EXTI线0中断处理
 * @param GPIO_PIN_0 触发源
 */
void EXTI0_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}

/**
 * @brief EXTI线1中断处理
 */
void EXTI1_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_1);
}

/**
 * @brief EXTI线2中断处理
 */
void EXTI2_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_2);
}

/**
 * @brief EXTI线3中断处理
 */
void EXTI3_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_3);
}

/**
 * @brief EXTI线4中断处理
 */
void EXTI4_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_4);
}

/**
 * @brief EXTI线5-9中断处理
 * @note 处理GPIO 5,6,7,8,9的中断
 */
void EXTI9_5_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_5);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_6);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_7);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_8);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_9);
}

/**
 * @brief EXTI线10-15中断处理
 * @note 处理GPIO 10,11,12,13,14,15的中断
 */
void EXTI15_10_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_10);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_11);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_12);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_14);
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_15);
}
