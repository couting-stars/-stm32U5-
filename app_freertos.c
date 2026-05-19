/**
 ******************************************************************************
 * @file    app_freertos.c
 * @brief   FreeRTOS任务管理和初始化实现
 *
 * 本文件实现了 app_freertos.h 中声明的所有FreeRTOS任务和初始化函数
 *
 * @note
 * - 管理摄像头、音频、USB、IMU等多个任务
 * - 使用消息队列进行任务间通信
 * - 使用信号量进行同步
 * - 使用互斥锁保护共享资源
 * - 静态分配任务堆栈，避免堆内存碎片
 ******************************************************************************
 */

#include "app_freertos.h"
#include "main.h"
#include "camera.h"
#include "imu.h"
#include "imu_sensor.h"
#include "buffers.h"
#include <string.h>

#define UNUSED(x) (void)(x)

/*============================================================================*
 *                              静态分配的FreeRTOS对象
 *============================================================================*/

/** @brief 摄像头任务控制块静态内存 */
static StaticTask_t CameraTaskBuffer;

/** @brief 摄像头任务堆栈 */
static StackType_t CameraTaskStack[CAMERA_TASK_STACK_SIZE];

/** @brief 音频任务控制块静态内存 */
static StaticTask_t AudioTaskBuffer;

/** @brief 音频任务堆栈 */
static StackType_t AudioTaskStack[AUDIO_TASK_STACK_SIZE];

/** @brief USB任务控制块静态内存 */
static StaticTask_t USBTaskBuffer;

/** @brief USB任务堆栈 */
static StackType_t USBTaskStack[USB_TASK_STACK_SIZE];

/** @brief IMU任务控制块静态内存 */
static StaticTask_t IMUTaskBuffer;

/** @brief IMU任务堆栈 */
static StackType_t IMUTaskStack[IMU_TASK_STACK_SIZE];

/** @brief 监控任务控制块静态内存 */
static StaticTask_t MonitorTaskBuffer;

/** @brief 监控任务堆栈 */
static StackType_t MonitorTaskStack[MONITOR_TASK_STACK_SIZE];

/** @brief 摄像头消息队列控制块静态内存 */
static StaticQueue_t CameraQueueBuffer;

/** @brief 摄像头消息队列存储区 */
static uint8_t CameraQueueStorage[CAMERA_QUEUE_SIZE * sizeof(Camera_Frame_t)];

/** @brief 音频消息队列控制块静态内存 */
static StaticQueue_t AudioQueueBuffer;

/** @brief 音频消息队列存储区 */
static uint8_t AudioQueueStorage[AUDIO_QUEUE_SIZE * sizeof(Audio_Frame_t)];

/** @brief CDC命令消息队列控制块静态内存 */
static StaticQueue_t CDCMQueueBuffer;

/** @brief CDC命令消息队列存储区 */
static uint8_t CDCMQueueStorage[USB_CDC_QUEUE_SIZE * sizeof(CDC_Command_t)];

/** @brief IMU数据消息队列控制块静态内存 */
static StaticQueue_t IMUQueueBuffer;

/** @brief IMU数据消息队列存储区 */
static uint8_t IMUQueueStorage[IMU_QUEUE_SIZE * sizeof(IMU_Data_t)];

/** @brief 摄像头信号量控制块静态内存 */
static StaticSemaphore_t CameraSemBuffer;

/** @brief 音频信号量控制块静态内存 */
static StaticSemaphore_t AudioSemBuffer;

/** @brief USB发送信号量控制块静态内存 */
static StaticSemaphore_t USBTxSemBuffer;

/** @brief USB接收信号量控制块静态内存 */
static StaticSemaphore_t USBRxSemBuffer;

/** @brief IMU信号量控制块静态内存 */
static StaticSemaphore_t IMUSemBuffer;

/** @brief 摄像头互斥锁控制块静态内存 */
static StaticMutex_t CameraMutexBuffer;

/** @brief 音频互斥锁控制块静态内存 */
static StaticMutex_t AudioMutexBuffer;

/** @brief USB互斥锁控制块静态内存 */
static StaticMutex_t USBMutexBuffer;

/** @brief 系统互斥锁控制块静态内存 */
static StaticMutex_t SystemMutexBuffer;

/** @brief 事件组控制块静态内存 */
static StaticEventGroup_t EventGroupBuffer;

/** @brief 全局系统句柄 */
System_Handle_t System;

/** @brief 系统启动时间戳 */
static uint32_t system_start_time = 0;

/*============================================================================*
 *                              FreeRTOS初始化
 *============================================================================*/

/**
 * @brief 初始化FreeRTOS任务和系统对象
 * @return HAL状态码
 *
 * @note 初始化流程:
 *       1. 初始化系统句柄
 *       2. 创建消息队列（摄像头、音频、CDC、IMU）
 *       3. 创建信号量
 *       4. 创建互斥锁
 *       5. 创建事件组
 *       6. 创建并启动所有任务
 */
HAL_StatusTypeDef App_FREERTOS_Init(void)
{
    memset(&System, 0, sizeof(System_Handle_t));

    System.system_state = SYSTEM_STATE_INIT;

    System.camera_frame_queue = osMessageQueueNew(CAMERA_QUEUE_SIZE, sizeof(Camera_Frame_t),
                                                  &(osMessageQueueAttr_t){
                                                      .mq_mem = CameraQueueStorage,
                                                      .mq_size = sizeof(CameraQueueStorage),
                                                      .cb_mem = &CameraQueueBuffer,
                                                      .cb_size = sizeof(CameraQueueBuffer)
                                                  });
    if (System.camera_frame_queue == NULL)
    {
        return HAL_ERROR;
    }

    System.audio_frame_queue = osMessageQueueNew(AUDIO_QUEUE_SIZE, sizeof(Audio_Frame_t),
                                                 &(osMessageQueueAttr_t){
                                                     .mq_mem = AudioQueueStorage,
                                                     .mq_size = sizeof(AudioQueueStorage),
                                                     .cb_mem = &AudioQueueBuffer,
                                                     .cb_size = sizeof(AudioQueueBuffer)
                                                 });
    if (System.audio_frame_queue == NULL)
    {
        return HAL_ERROR;
    }

    System.usb_cdc_queue = osMessageQueueNew(USB_CDC_QUEUE_SIZE, sizeof(CDC_Command_t),
                                              &(osMessageQueueAttr_t){
                                                  .mq_mem = CDCMQueueStorage,
                                                  .mq_size = sizeof(CDCMQueueStorage),
                                                  .cb_mem = &CDCMQueueBuffer,
                                                  .cb_size = sizeof(CDCMQueueBuffer)
                                              });
    if (System.usb_cdc_queue == NULL)
    {
        return HAL_ERROR;
    }

    System.imu_data_queue = osMessageQueueNew(IMU_QUEUE_SIZE, sizeof(IMU_Data_t),
                                              &(osMessageQueueAttr_t){
                                                  .mq_mem = IMUQueueStorage,
                                                  .mq_size = sizeof(IMUQueueStorage),
                                                  .cb_mem = &IMUQueueBuffer,
                                                  .cb_size = sizeof(IMUQueueBuffer)
                                              });
    if (System.imu_data_queue == NULL)
    {
        return HAL_ERROR;
    }

    System.camera_frame_sem = osSemaphoreNew(1, 0,
                                              &(osSemaphoreAttr_t){
                                                  .cb_mem = &CameraSemBuffer,
                                                  .cb_size = sizeof(CameraSemBuffer)
                                              });
    System.audio_frame_sem = osSemaphoreNew(1, 0,
                                             &(osSemaphoreAttr_t){
                                                 .cb_mem = &AudioSemBuffer,
                                                 .cb_size = sizeof(AudioSemBuffer)
                                             });
    System.usb_tx_sem = osSemaphoreNew(1, 1,
                                        &(osSemaphoreAttr_t){
                                            .cb_mem = &USBTxSemBuffer,
                                            .cb_size = sizeof(USBTxSemBuffer)
                                        });
    System.usb_rx_sem = osSemaphoreNew(1, 0,
                                        &(osSemaphoreAttr_t){
                                            .cb_mem = &USBRxSemBuffer,
                                            .cb_size = sizeof(USBRxSemBuffer)
                                        });
    System.imu_data_sem = osSemaphoreNew(1, 0,
                                          &(osSemaphoreAttr_t){
                                              .cb_mem = &IMUSemBuffer,
                                              .cb_size = sizeof(IMUSemBuffer)
                                          });

    System.camera_mutex = osMutexNew(&(osMutexAttr_t){
        .cb_mem = &CameraMutexBuffer,
        .cb_size = sizeof(CameraMutexBuffer)
    });
    System.audio_mutex = osMutexNew(&(osMutexAttr_t){
        .cb_mem = &AudioMutexBuffer,
        .cb_size = sizeof(AudioMutexBuffer)
    });
    System.usb_mutex = osMutexNew(&(osMutexAttr_t){
        .cb_mem = &USBMutexBuffer,
        .cb_size = sizeof(USBMutexBuffer)
    });
    System.system_mutex = osMutexNew(&(osMutexAttr_t){
        .cb_mem = &SystemMutexBuffer,
        .cb_size = sizeof(SystemMutexBuffer)
    });

    System.system_events = osEventFlagsNew(&(osEventFlagsAttr_t){
        .cb_mem = &EventGroupBuffer,
        .cb_size = sizeof(EventGroupBuffer)
    });

    System.camera_task_handle = xTaskCreateStatic(
        (TaskFunction_t)StartCameraTask,
        "CameraTask",
        CAMERA_TASK_STACK_SIZE,
        NULL,
        CAMERA_TASK_PRIORITY,
        CameraTaskStack,
        &CameraTaskBuffer
    );

    System.audio_task_handle = xTaskCreateStatic(
        (TaskFunction_t)StartAudioTask,
        "AudioTask",
        AUDIO_TASK_STACK_SIZE,
        NULL,
        AUDIO_TASK_PRIORITY,
        AudioTaskStack,
        &AudioTaskBuffer
    );

    System.usb_task_handle = xTaskCreateStatic(
        (TaskFunction_t)StartUSBTask,
        "USBTask",
        USB_TASK_STACK_SIZE,
        NULL,
        USB_TASK_PRIORITY,
        USBTaskStack,
        &USBTaskBuffer
    );

    System.imu_task_handle = xTaskCreateStatic(
        (TaskFunction_t)StartIMUTask,
        "IMUTask",
        IMU_TASK_STACK_SIZE,
        NULL,
        IMU_TASK_PRIORITY,
        IMUTaskStack,
        &IMUTaskBuffer
    );

    System.monitor_task_handle = xTaskCreateStatic(
        (TaskFunction_t)StartMonitorTask,
        "MonitorTask",
        MONITOR_TASK_STACK_SIZE,
        NULL,
        MONITOR_TASK_PRIORITY,
        MonitorTaskStack,
        &MonitorTaskBuffer
    );

    system_start_time = HAL_GetTick();
    System.system_state = SYSTEM_STATE_RUNNING;

    return HAL_OK;
}

HAL_StatusTypeDef App_FREERTOS_Start(void)
{
    if (System.camera_task_handle == NULL ||
        System.audio_task_handle == NULL ||
        System.usb_task_handle == NULL ||
        System.imu_task_handle == NULL)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef App_FREERTOS_SendCameraFrame(Camera_Frame_t* frame)
{
    if (frame == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueuePut(System.camera_frame_queue, frame, 0, 0) == osOK)
    {
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef App_FREERTOS_ReceiveCameraFrame(Camera_Frame_t* frame, uint32_t timeout)
{
    if (frame == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueueGet(System.camera_frame_queue, frame, NULL, timeout) == osOK)
    {
        return HAL_OK;
    }

    return HAL_TIMEOUT;
}

HAL_StatusTypeDef App_FREERTOS_SendAudioFrame(Audio_Frame_t* frame)
{
    if (frame == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueuePut(System.audio_frame_queue, frame, 0, 0) == osOK)
    {
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef App_FREERTOS_ReceiveAudioFrame(Audio_Frame_t* frame, uint32_t timeout)
{
    if (frame == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueueGet(System.audio_frame_queue, frame, NULL, timeout) == osOK)
    {
        return HAL_OK;
    }

    return HAL_TIMEOUT;
}

HAL_StatusTypeDef App_FREERTOS_SendCDCCommand(CDC_Command_t* cmd)
{
    if (cmd == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueuePut(System.usb_cdc_queue, cmd, 0, 0) == osOK)
    {
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef App_FREERTOS_ReceiveCDCCommand(CDC_Command_t* cmd, uint32_t timeout)
{
    if (cmd == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueueGet(System.usb_cdc_queue, cmd, NULL, timeout) == osOK)
    {
        return HAL_OK;
    }

    return HAL_TIMEOUT;
}

HAL_StatusTypeDef App_FREERTOS_SendIMUData(IMU_Data_t* data)
{
    if (data == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueuePut(System.imu_data_queue, data, 0, 0) == osOK)
    {
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef App_FREERTOS_ReceiveIMUData(IMU_Data_t* data, uint32_t timeout)
{
    if (data == NULL)
    {
        return HAL_ERROR;
    }

    if (osMessageQueueGet(System.imu_data_queue, data, NULL, timeout) == osOK)
    {
        return HAL_OK;
    }

    return HAL_TIMEOUT;
}

void App_FREERTOS_GetSystemStats(System_Stats_t* stats)
{
    if (stats == NULL)
    {
        return;
    }

    osMutexAcquire(System.system_mutex, osWaitForever);
    memcpy(stats, &System.system_stats, sizeof(System_Stats_t));
    osMutexRelease(System.system_mutex);
}

System_State_t App_FREERTOS_GetSystemState(void)
{
    return System.system_state;
}

HAL_StatusTypeDef App_FREERTOS_SetSystemState(System_State_t state)
{
    osMutexAcquire(System.system_mutex, osWaitForever);
    System.system_state = state;
    osMutexRelease(System.system_mutex);

    return HAL_OK;
}

/*============================================================================*
 *                              FreeRTOS任务实现
 *============================================================================*/

/**
 * @brief 摄像头数据处理任务
 * @param argument 任务参数（未使用）
 * @note 等待摄像头帧信号，将帧数据放入消息队列
 */
void StartCameraTask(void* argument)
{
    UNUSED(argument);

    CameraDoubleBuffer_Init();

    Camera_Frame_t camera_frame;
    uint32_t frame_count = 0;

    for (;;)
    {
        if (osSemaphoreAcquire(System.camera_frame_sem, osWaitForever) == osOK)
        {
            osMutexAcquire(System.camera_mutex, osWaitForever);

            camera_frame.frame_buffer = cameraBuffer.data[cameraBuffer.readIndex];
            camera_frame.frame_size = cameraBuffer.frameSize;
            camera_frame.timestamp = HAL_GetTick();
            camera_frame.sequence = frame_count++;
            camera_frame.frame_type = 0;

            if (osMessageQueuePut(System.camera_frame_queue, &camera_frame, 0, 0) != osOK)
            {
                System.system_stats.errors_detected++;
            }
            else
            {
                System.system_stats.camera_frames_processed++;
            }

            osMutexRelease(System.camera_mutex);
        }
    }
}

/**
 * @brief 音频数据处理任务
 * @param argument 任务参数（未使用）
 * @note 等待音频帧信号，将音频数据放入消息队列
 */
void StartAudioTask(void* argument)
{
    UNUSED(argument);

    AudioDoubleBuffer_Init();

    Audio_Frame_t audio_frame;
    uint32_t frame_count = 0;

    for (;;)
    {
        if (osSemaphoreAcquire(System.audio_frame_sem, osWaitForever) == osOK)
        {
            osMutexAcquire(System.audio_mutex, osWaitForever);

            audio_frame.audio_buffer = (int16_t*)audioBuffer.data[audioBuffer.readIndex];
            audio_frame.sample_count = AUDIO_FRAME_SIZE;
            audio_frame.timestamp = HAL_GetTick();
            audio_frame.channel_count = 1;
            audio_frame.bit_depth = 16;

            if (osMessageQueuePut(System.audio_frame_queue, &audio_frame, 0, 0) != osOK)
            {
                System.system_stats.errors_detected++;
            }
            else
            {
                System.system_stats.audio_frames_processed++;
            }

            osMutexRelease(System.audio_mutex);
        }
    }
}

/**
 * @brief USB数据传输任务
 * @param argument 任务参数（未使用）
 * @note 处理CDC命令，接收摄像头和音频数据，通过USB发送
 */
void StartUSBTask(void* argument)
{
    UNUSED(argument);

    RingBuffer_Init(&cdcTxBuffer, cdcTxBufferData, CDC_BUFFER_SIZE);
    RingBuffer_Init(&cdcRxBuffer, cdcRxBufferData, CDC_BUFFER_SIZE);

    CDC_Command_t cdc_cmd;
    Camera_Frame_t cam_frame;
    Audio_Frame_t aud_frame;

    for (;;)
    {
        if (osMessageQueueGet(System.usb_cdc_queue, &cdc_cmd, NULL, 10) == osOK)
        {
            System.system_stats.cdc_commands_received++;
        }

        if (osMessageQueueGet(System.camera_frame_queue, &cam_frame, NULL, 0) == osOK)
        {
            osMutexAcquire(System.usb_mutex, osWaitForever);
            System.system_stats.usb_packets_sent++;
            osMutexRelease(System.usb_mutex);
        }

        if (osMessageQueueGet(System.audio_frame_queue, &aud_frame, NULL, 0) == osOK)
        {
            osMutexAcquire(System.usb_mutex, osWaitForever);
            System.system_stats.usb_packets_sent++;
            osMutexRelease(System.usb_mutex);
        }

        osDelay(1);
    }
}

/**
 * @brief IMU数据采集任务
 * @param argument 任务参数（未使用）
 * @note 定时采集IMU传感器数据，放入消息队列
 */
void StartIMUTask(void* argument)
{
    UNUSED(argument);

    IMU_Manager_t imu_manager;
    extern I2C_HandleTypeDef hi2c1;

    if (IMU_Manager_Init(&imu_manager, &hi2c1) != HAL_OK)
    {
        for (;;)
        {
            osDelay(1000);
        }
    }

    IMU_Manager_Start(&imu_manager);

    IMU_Data_t imu_data;
    uint32_t last_send_time = 0;
    const uint32_t send_interval = 10;

    for (;;)
    {
        uint32_t current_time = osKernelGetTickCount();

        if (current_time - last_send_time >= send_interval)
        {
            if (IMU_Manager_Read(&imu_manager, (IMU_Data_t*)&imu_data) == HAL_OK)
            {
                imu_data.sequence = System.system_stats.imu_samples_collected;

                if (osMessageQueuePut(System.imu_data_queue, &imu_data, 0, 0) == osOK)
                {
                    System.system_stats.imu_samples_collected++;
                }
            }

            last_send_time = current_time;
        }

        osDelay(1);
    }
}

/**
 * @brief 系统监控任务
 * @param argument 任务参数（未使用）
 * @note 定时统计系统状态，计算CPU使用率
 */
void StartMonitorTask(void* argument)
{
    UNUSED(argument);

    System_Stats_t stats;
    uint32_t last_report_time = 0;
    const uint32_t report_interval = 1000;

    for (;;)
    {
        uint32_t current_time = HAL_GetTick();

        if (current_time - last_report_time >= report_interval)
        {
            App_FREERTOS_GetSystemStats(&stats);

            uint32_t total_time = current_time - system_start_time;
            float cpu_usage = 100.0f - ((float)stats.idle_time_ms / total_time * 100.0f);

            osMutexAcquire(System.system_mutex, osWaitForever);
            System.system_stats.cpu_usage_percent = (uint32_t)cpu_usage;
            osMutexRelease(System.system_mutex);

            last_report_time = current_time;
        }

        osDelay(100);
    }
}

/**
 * @brief 空闲钩子函数
 * @note 在CPU空闲时调用，用于统计空闲时间
 */
void vApplicationIdleHook(void)
{
    System.system_stats.idle_time_ms++;
}
