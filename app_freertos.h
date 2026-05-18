/**
 ******************************************************************************
 * @file    app_freertos.h
 * @brief   FreeRTOS 任务和通信抽象层头文件
 *
 * 本模块定义了智能眼镜系统的FreeRTOS任务架构和任务间通信机制
 *
 * 系统任务:
 * - CameraTask: 摄像头数据采集和处理
 * - AudioTask: 音频数据采集
 * - USBTask: USB数据传输（UVC/UAC/CDC）
 * - IMUTask: IMU传感器数据采集
 * - MonitorTask: 系统状态监控
 *
 * 通信机制:
 * - 消息队列: 帧数据和命令传递
 * - 信号量: 同步和资源访问
 * - 互斥锁: 共享资源保护
 * - 事件标志: 系统事件通知
 *
 * @note
 * - 所有任务使用CMSIS-RTOS2接口
 * - 优先级：Camera > Audio > USB > IMU > Monitor
 * - 摄像头任务优先级最高，确保不丢帧
 ******************************************************************************
 */

#ifndef APP_FREERTOS_H
#define APP_FREERTOS_H

#include "cmsis_os2.h"
#include "stdint.h"

/*============================================================================*
 *                          任务堆栈大小配置
 *============================================================================*/

/** @brief 摄像头任务堆栈大小（字） */
#define CAMERA_TASK_STACK_SIZE    512

/** @brief 音频任务堆栈大小（字） */
#define AUDIO_TASK_STACK_SIZE     512

/** @brief USB任务堆栈大小（字） */
#define USB_TASK_STACK_SIZE       512

/** @brief IMU任务堆栈大小（字） */
#define IMU_TASK_STACK_SIZE       256

/** @brief 系统监控任务堆栈大小（字） */
#define MONITOR_TASK_STACK_SIZE   256

/*============================================================================*
 *                          任务优先级配置
 *============================================================================*/

/** @brief 摄像头任务优先级 - 最高优先级，确保实时采集 */
#define CAMERA_TASK_PRIORITY      osPriorityHigh

/** @brief 音频任务优先级 - 高于普通优先级 */
#define AUDIO_TASK_PRIORITY      osPriorityAboveNormal

/** @brief USB任务优先级 - 普通优先级 */
#define USB_TASK_PRIORITY        osPriorityNormal

/** @brief IMU任务优先级 - 低于普通优先级 */
#define IMU_TASK_PRIORITY        osPriorityBelowNormal

/** @brief 系统监控任务优先级 - 最低优先级 */
#define MONITOR_TASK_PRIORITY    osPriorityLow

/*============================================================================*
 *                          消息队列长度配置
 *============================================================================*/

/** @brief 摄像头任务队列长度 */
#define CAMERA_QUEUE_SIZE         4

/** @brief 音频任务队列长度 */
#define AUDIO_QUEUE_SIZE         8

/** @brief USB CDC命令队列长度 */
#define USB_CDC_QUEUE_SIZE        16

/** @brief IMU数据队列长度 */
#define IMU_QUEUE_SIZE            32

/** @brief 摄像头帧队列长度 */
#define CAMERA_FRAME_QUEUE_SIZE   2

/** @brief 音频帧队列长度 */
#define AUDIO_FRAME_QUEUE_SIZE    4

/*============================================================================*
 *                          系统状态枚举
 *============================================================================*/

/**
 * @brief 系统运行状态枚举
 */
typedef enum {
    SYSTEM_STATE_INIT = 0,      /**< 系统初始化中 */
    SYSTEM_STATE_RUNNING,        /**< 系统正常运行 */
    SYSTEM_STATE_SUSPENDED,     /**< 系统暂停 */
    SYSTEM_STATE_ERROR          /**< 系统错误 */
} System_State_t;

/*============================================================================*
 *                          摄像头事件枚举
 *============================================================================*/

/**
 * @brief 摄像头事件类型枚举
 */
typedef enum {
    CAMERA_EVENT_NEW_FRAME = 0,    /**< 新帧采集完成 */
    CAMERA_EVENT_STREAM_START,      /**< 开始流传输 */
    CAMERA_EVENT_STREAM_STOP,       /**< 停止流传输 */
    CAMERA_EVENT_ERROR              /**< 摄像头错误 */
} Camera_Event_t;

/*============================================================================*
 *                          音频事件枚举
 *============================================================================*/

/**
 * @brief 音频事件类型枚举
 */
typedef enum {
    AUDIO_EVENT_NEW_SAMPLE = 0,    /**< 新音频采样 */
    AUDIO_EVENT_STREAM_START,       /**< 开始音频流 */
    AUDIO_EVENT_STREAM_STOP,        /**< 停止音频流 */
    AUDIO_EVENT_OVERFLOW,          /**< 音频缓冲区溢出 */
    AUDIO_EVENT_ERROR              /**< 音频错误 */
} Audio_Event_t;

/*============================================================================*
 *                          USB事件枚举
 *============================================================================*/

/**
 * @brief USB事件类型枚举
 */
typedef enum {
    USB_EVENT_CONNECTED = 0,        /**< USB连接 */
    USB_EVENT_DISCONNECTED,         /**< USB断开 */
    USB_EVENT_CDC_RX,               /**< CDC接收数据 */
    USB_EVENT_CDC_TX_COMPLETE,      /**< CDC发送完成 */
    USB_EVENT_UVC_START,            /**< UVC视频开始 */
    USB_EVENT_UVC_STOP,             /**< UVC视频停止 */
    USB_EVENT_UAC_START,            /**< UAC音频开始 */
    USB_EVENT_UAC_STOP              /**< UAC音频停止 */
} USB_Event_t;

/*============================================================================*
 *                          摄像头帧结构体
 *============================================================================*/

/**
 * @brief 摄像头帧数据结构体
 */
typedef struct {
    uint8_t* frame_buffer;        /**< 帧数据缓冲区指针 */
    uint32_t frame_size;           /**< 帧数据大小（字节） */
    uint32_t timestamp;           /**< 时间戳 */
    uint8_t frame_type;           /**< 帧类型（JPEG/RGB565） */
    uint8_t sequence;             /**< 帧序列号 */
} Camera_Frame_t;

/*============================================================================*
 *                          音频帧结构体
 *============================================================================*/

/**
 * @brief 音频帧数据结构体
 */
typedef struct {
    int16_t* audio_buffer;        /**< 音频数据缓冲区指针 */
    uint32_t sample_count;        /**< 采样点数量 */
    uint32_t timestamp;           /**< 时间戳 */
    uint8_t channel_count;        /**< 声道数 */
    uint8_t bit_depth;            /**< 位深度（16/24/32） */
} Audio_Frame_t;

/*============================================================================*
 *                          CDC命令结构体
 *============================================================================*/

/**
 * @brief CDC虚拟串口命令结构体
 */
typedef struct {
    uint8_t command;              /**< 命令码 */
    uint8_t param1;              /**< 参数1 */
    uint8_t param2;              /**< 参数2 */
    uint8_t data[60];            /**< 命令数据 payload */
    uint32_t timestamp;           /**< 时间戳 */
} CDC_Command_t;

/*============================================================================*
 *                          IMU数据结构体
 *============================================================================*/

/**
 * @brief IMU传感器数据结构体
 */
typedef struct {
    float accel_x;               /**< 加速度计X轴 */
    float accel_y;               /**< 加速度计Y轴 */
    float accel_z;               /**< 加速度计Z轴 */
    float gyro_x;                /**< 陀螺仪X轴 */
    float gyro_y;                /**< 陀螺仪Y轴 */
    float gyro_z;                /**< 陀螺仪Z轴 */
    float temperature;            /**< 温度值 */
    uint32_t timestamp;           /**< 时间戳 */
    uint16_t sequence;            /**< 序列号 */
    uint8_t valid;               /**< 数据有效标志 */
} IMU_Data_t;

/*============================================================================*
 *                          系统统计结构体
 *============================================================================*/

/**
 * @brief 系统运行统计结构体
 */
typedef struct {
    uint32_t camera_frames_processed;   /**< 已处理摄像头帧数 */
    uint32_t audio_frames_processed;    /**< 已处理音频帧数 */
    uint32_t usb_packets_sent;          /**< 已发送USB包数 */
    uint32_t imu_samples_collected;     /**< 已采集IMU样本数 */
    uint32_t cdc_commands_received;     /**< 已接收CDC命令数 */
    uint32_t errors_detected;           /**< 检测到的错误数 */
    uint32_t idle_time_ms;              /**< 空闲时间（毫秒） */
    uint32_t cpu_usage_percent;         /**< CPU使用率 */
} System_Stats_t;

/*============================================================================*
 *                          系统句柄结构体
 *============================================================================*/

/**
 * @brief 系统全局句柄结构体
 *
 * 包含所有FreeRTOS内核对象的句柄
 */
typedef struct {
    /* 任务句柄 */
    osThreadId_t camera_task_handle;    /**< 摄像头任务句柄 */
    osThreadId_t audio_task_handle;     /**< 音频任务句柄 */
    osThreadId_t usb_task_handle;       /**< USB任务句柄 */
    osThreadId_t imu_task_handle;       /**< IMU任务句柄 */
    osThreadId_t monitor_task_handle;   /**< 监控任务句柄 */

    /* 消息队列句柄 */
    osMessageQueueId_t camera_frame_queue;  /**< 摄像头帧队列 */
    osMessageQueueId_t audio_frame_queue;   /**< 音频帧队列 */
    osMessageQueueId_t usb_cdc_queue;      /**< USB CDC命令队列 */
    osMessageQueueId_t imu_data_queue;     /**< IMU数据队列 */

    /* 信号量句柄 */
    osSemaphoreId_t camera_frame_sem;   /**< 摄像头帧信号量 */
    osSemaphoreId_t audio_frame_sem;    /**< 音频帧信号量 */
    osSemaphoreId_t usb_tx_sem;         /**< USB发送信号量 */
    osSemaphoreId_t usb_rx_sem;         /**< USB接收信号量 */
    osSemaphoreId_t imu_data_sem;       /**< IMU数据信号量 */

    /* 互斥锁句柄 */
    osMutexId_t camera_mutex;            /**< 摄像头互斥锁 */
    osMutexId_t audio_mutex;             /**< 音频互斥锁 */
    osMutexId_t usb_mutex;              /**< USB互斥锁 */
    osMutexId_t system_mutex;            /**< 系统互斥锁 */

    /* 事件标志句柄 */
    osEventFlagsId_t system_events;      /**< 系统事件标志 */

    /* 系统状态 */
    System_State_t system_state;         /**< 当前系统状态 */
    System_Stats_t system_stats;        /**< 系统统计信息 */
} System_Handle_t;

/** @brief 系统全局句柄实例 */
extern System_Handle_t System;

/*============================================================================*
 *                          FreeRTOS初始化函数
 *============================================================================*/

/**
 * @brief 初始化FreeRTOS系统
 * @return HAL状态码
 * @note 创建所有任务、队列、信号量和互斥锁
 */
HAL_StatusTypeDef App_FREERTOS_Init(void);

/**
 * @brief 启动FreeRTOS调度器
 * @return HAL状态码
 * @note 调用后任务开始执行
 */
HAL_StatusTypeDef App_FREERTOS_Start(void);

/*============================================================================*
 *                          摄像头帧数据传输API
 *============================================================================*/

/**
 * @brief 发送摄像头帧到队列
 * @param frame 摄像头帧指针
 * @return HAL状态码
 */
HAL_StatusTypeDef App_FREERTOS_SendCameraFrame(Camera_Frame_t* frame);

/**
 * @brief 从队列接收摄像头帧
 * @param frame 摄像头帧指针
 * @param timeout 超时时间（毫秒）
 * @return HAL状态码
 */
HAL_StatusTypeDef App_FREERTOS_ReceiveCameraFrame(Camera_Frame_t* frame, uint32_t timeout);

/*============================================================================*
 *                          音频帧数据传输API
 *============================================================================*/

/**
 * @brief 发送音频帧到队列
 * @param frame 音频帧指针
 * @return HAL状态码
 */
HAL_StatusTypeDef App_FREERTOS_SendAudioFrame(Audio_Frame_t* frame);

/**
 * @brief 从队列接收音频帧
 * @param frame 音频帧指针
 * @param timeout 超时时间（毫秒）
 * @return HAL状态码
 */
HAL_StatusTypeDef App_FREERTOS_ReceiveAudioFrame(Audio_Frame_t* frame, uint32_t timeout);

/*============================================================================*
 *                          CDC命令数据传输API
 *============================================================================*/

/**
 * @brief 发送CDC命令到队列
 * @param cmd CDC命令指针
 * @return HAL状态码
 */
HAL_StatusTypeDef App_FREERTOS_SendCDCCommand(CDC_Command_t* cmd);

/**
 * @brief 从队列接收CDC命令
 * @param cmd CDC命令指针
 * @param timeout 超时时间（毫秒）
 * @return HAL状态码
 */
HAL_StatusTypeDef App_FREERTOS_ReceiveCDCCommand(CDC_Command_t* cmd, uint32_t timeout);

#endif /* APP_FREERTOS_H */
