/**
 ******************************************************************************
 * @file    app_tasks.c
 * @brief   FreeRTOS应用任务实现
 *
 * 本文件实现了四个主要任务：
 * - CameraTask: 管理摄像头数据采集，使用双缓冲机制
 * - AudioTask: 管理音频数据采集，使用双缓冲机制
 * - USBTask: 管理USB数据传输，协调UVC/UAC/CDC数据流
 * - IMUTask: 管理IMU传感器数据采集和处理
 *
 * 同时实现了DCMI和SAI的回调函数，用于处理DMA传输完成事件
 ******************************************************************************
 */

#include "app_tasks.h"
#include "buffers.h"
#include "main.h"
#include "stm32u5xx_hal.h"
#include "usbd_uvc.h"
#include "usbd_uac.h"
#include "usbd_cdc.h"
#include "imu.h"

extern DCMI_HandleTypeDef hdcmi;
extern SAI_HandleTypeDef hsai_BlockA1;

/**
 * @brief 摄像头任务入口函数
 * @param argument 任务参数（未使用）
 *
 * 任务流程：
 * 1. 初始化摄像头双缓冲
 * 2. 启动DCMI DMA连续采集
 * 3. 等待帧就绪信号量
 * 4. 将帧数据通过UVC发送
 * 5. 释放缓冲区信号量
 */
void StartCameraTask(void *argument)
{
    (void)argument;

    CameraDoubleBuffer_Init();

    /* 启动DCMI DMA连续采集 */
    if (HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_CONTINUOUS,
                           (uint32_t)cameraBuffer.data[cameraBuffer.writeIndex],
                           cameraBuffer.frameSize / 4) != HAL_OK)
    {
        Error_Handler();
    }

    for (;;)
    {
        if (osSemaphoreAcquire(cameraBuffer.semReady, osWaitForever) == osOK)
        {
            uint8_t readIdx = cameraBuffer.readIndex;
            cameraBuffer.state[readIdx] = BUFFER_PROCESSING;

            /* 通过UVC发送摄像头帧数据 */
            if (UVC_GetState() == UVC_STATE_STREAMING)
            {
                /* 非阻塞发送，端点忙时跳过当前帧 */
                HAL_StatusTypeDef status = UVC_SendFrame(cameraBuffer.data[readIdx], cameraBuffer.frameSize);
                if (status == HAL_BUSY)
                {
                    /* UVC端点忙，跳过当前帧 */
                }
                else if (status != HAL_OK)
                {
                    /* 发送错误，记录错误 */
                }
            }

            /* 标记缓冲区处理完成 */
            cameraBuffer.state[readIdx] = BUFFER_EMPTY;
            
            /* 延迟一小段时间让DMA有机会完成 */
            osDelay(1);
        }
    }
}

/**
 * @brief 音频任务入口函数
 * @param argument 任务参数（未使用）
 *
 * 任务流程：
 * 1. 初始化音频双缓冲
 * 2. 启动SAI DMA接收
 * 3. 等待音频帧就绪信号量
 * 4. 将音频数据通过UAC发送
 * 5. 释放缓冲区信号量
 */
void StartAudioTask(void *argument)
{
    (void)argument;

    AudioDoubleBuffer_Init();

    /* 启动SAI DMA接收 */
    if (HAL_SAI_Receive_DMA(&hsai_BlockA1, audioBuffer.data[audioBuffer.writeIndex],
                             audioBuffer.frameSize / 2) != HAL_OK)
    {
        Error_Handler();
    }

    for (;;)
    {
        if (osSemaphoreAcquire(audioBuffer.semReady, osWaitForever) == osOK)
        {
            uint8_t readIdx = audioBuffer.readIndex;
            audioBuffer.state[readIdx] = BUFFER_PROCESSING;

            /* 通过UAC发送音频数据 */
            if (UAC_GetState() == UAC_STATE_STREAMING)
            {
                /* 非阻塞发送，端点忙时跳过当前帧 */
                HAL_StatusTypeDef status = UAC_SendAudioData((int16_t*)audioBuffer.data[readIdx], 
                                                              audioBuffer.frameSize / 2);
                if (status == HAL_BUSY)
                {
                    /* UAC端点忙，跳过当前帧 */
                }
                else if (status != HAL_OK)
                {
                    /* 发送错误，记录错误 */
                }
            }

            /* 标记缓冲区处理完成 */
            audioBuffer.state[readIdx] = BUFFER_EMPTY;
            
            /* 延迟一小段时间让DMA有机会完成 */
            osDelay(1);
        }
    }
}

/**
 * @brief USB任务入口函数
 * @param argument 任务参数（未使用）
 *
 * 任务流程：
 * 1. 初始化CDC发送和接收环形缓冲区
 * 2. 主循环处理CDC数据和USB事件
 * 3. 处理CDC接收数据并转发
 */
void StartUSBTask(void *argument)
{
    (void)argument;

    RingBuffer_Init(&cdcTxBuffer, cdcTxBufferData, CDC_BUFFER_SIZE);
    RingBuffer_Init(&cdcRxBuffer, cdcRxBufferData, CDC_BUFFER_SIZE);

    /* CDC接收缓冲区 */
    static uint8_t cdc_rx_data[CDC_DATA_PACKET_SIZE];
    static uint32_t cdc_rx_len = 0;

    for (;;)
    {
        /* 检查CDC是否有数据可发送 */
        if (RingBuffer_Available(&cdcTxBuffer) > 0 && CDC_GetState() == CDC_STATE_IDLE)
        {
            cdc_rx_len = RingBuffer_Available(&cdcTxBuffer);
            if (cdc_rx_len > CDC_DATA_PACKET_SIZE)
            {
                cdc_rx_len = CDC_DATA_PACKET_SIZE;
            }
            
            if (RingBuffer_Read(&cdcTxBuffer, cdc_rx_data, cdc_rx_len))
            {
                CDC_Transmit_FS(cdc_rx_data, (uint16_t)cdc_rx_len);
            }
        }

        /* 检查CDC是否有接收到的数据需要处理 */
        if (CDC_Available_Data() > 0)
        {
            uint8_t rx_buffer[64];
            uint32_t len = CDC_Receive_Data(rx_buffer, sizeof(rx_buffer));
            
            /* 处理CDC命令（示例：可以添加命令解析逻辑） */
            if (len > 0)
            {
                /* 回显接收到的数据（示例） */
                RingBuffer_Write(&cdcTxBuffer, rx_buffer, len);
            }
        }

        osDelay(1);
    }
}

/**
 * @brief IMU任务入口函数
 * @param argument 任务参数（未使用）
 *
 * 任务流程：
 * 1. 初始化IMU传感器
 * 2. 周期性读取IMU传感器数据
 * 3. 处理和过滤传感器数据
 * 4. 将数据通过CDC发送（或放入队列供其他任务使用）
 */
void StartIMUTask(void *argument)
{
    (void)argument;

    /* 初始化IMU传感器 */
    if (IMU_Init() != HAL_OK)
    {
        Error_Handler();
    }

    /* IMU数据结构体 */
    IMU_SensorData_t imu_data;
    /* 用于发送的缓冲区 */
    uint8_t imu_tx_buffer[32];

    for (;;)
    {
        /* 读取IMU数据 */
        if (IMU_ReadData(&imu_data) == HAL_OK)
        {
            /* 格式化IMU数据为文本格式通过CDC发送 */
            /* 格式: "AX:xxx AY:xxx AZ:xxx GX:xxx GY:xxx GZ:xxx T:xxx\r\n" */
            int len = snprintf((char*)imu_tx_buffer, sizeof(imu_tx_buffer),
                              "AX:%.2f AY:%.2f AZ:%.2f GX:%.2f GY:%.2f GZ:%.2f T:%.1f\r\n",
                              imu_data.accel_x, imu_data.accel_y, imu_data.accel_z,
                              imu_data.gyro_x, imu_data.gyro_y, imu_data.gyro_z,
                              imu_data.temperature);
            
            /* 将数据写入CDC发送缓冲区 */
            RingBuffer_Write(&cdcTxBuffer, imu_tx_buffer, (uint32_t)len);
        }

        /* 10ms采样周期 */
        osDelay(10);
    }
}

/**
 * @brief DCMI帧事件回调函数
 * @param hdcmi DCMI外设句柄
 *
 * 回调流程：
 * 1. 检查是否为DCMI外设
 * 2. 标记当前缓冲区为满
 * 3. 切换读写缓冲区索引
 * 4. 启动下一次DMA传输
 * 5. 释放帧就绪信号量通知任务
 *
 * @note 此回调在DCMI帧中断中调用
 */
void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi)
{
    if (hdcmi->Instance == DCMI)
    {
        uint8_t currentIdx = cameraBuffer.writeIndex;

        cameraBuffer.state[currentIdx] = BUFFER_FULL;

        /* 切换缓冲区索引 */
        cameraBuffer.writeIndex = 1 - cameraBuffer.writeIndex;
        cameraBuffer.readIndex = currentIdx;

        /* 启动下一次DMA传输 */
        if (HAL_DCMI_Start_DMA(hdcmi, DCMI_MODE_CONTINUOUS,
                                (uint32_t)cameraBuffer.data[cameraBuffer.writeIndex],
                                cameraBuffer.frameSize / 4) == HAL_OK)
        {
            /* 释放信号量通知摄像头任务 */
            osSemaphoreRelease(cameraBuffer.semReady);
        }
    }
}

/**
 * @brief SAI接收完成回调函数
 * @param hsai SAI外设句柄
 *
 * 回调流程：
 * 1. 检查是否为SAI1_Block_A外设
 * 2. 标记当前缓冲区为满
 * 3. 切换读写缓冲区索引
 * 4. 启动下一次DMA接收
 * 5. 释放帧就绪信号量通知任务
 *
 * @note 此回调在SAI DMA传输完成中断中调用
 */
void HAL_SAI_RxCpltCallback(SAI_HandleTypeDef *hsai)
{
    if (hsai->Instance == SAI1_Block_A)
    {
        uint8_t currentIdx = audioBuffer.writeIndex;

        audioBuffer.state[currentIdx] = BUFFER_FULL;

        /* 切换缓冲区索引 */
        audioBuffer.writeIndex = 1 - audioBuffer.writeIndex;
        audioBuffer.readIndex = currentIdx;

        /* 启动下一次DMA接收 */
        if (HAL_SAI_Receive_DMA(&hsai_BlockA1, audioBuffer.data[audioBuffer.writeIndex],
                                 audioBuffer.frameSize / 2) == HAL_OK)
        {
            /* 释放信号量通知音频任务 */
            osSemaphoreRelease(audioBuffer.semReady);
        }
    }
}

/**
 * @brief 错误处理函数
 * @note 当发生致命错误时调用此函数
 */
void Error_Handler(void)
{
    /* 用户可以在此添加错误处理逻辑 */
    /* 例如：记录错误日志、触发LED指示、进入死循环等 */
    while (1)
    {
        /* 保持循环，防止程序继续执行 */
    }
}
