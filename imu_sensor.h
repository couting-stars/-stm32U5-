/**
 ******************************************************************************
 * @file    imu_sensor.h
 * @brief   IMU传感器管理器头文件
 *
 * 本模块提供IMU传感器的高层管理接口，包括：
 * - FreeRTOS任务管理
 * - 数据队列管理
 * - 定时采样
 * - 数据打包和校验
 ******************************************************************************
 */

#ifndef IMU_SENSOR_H
#define IMU_SENSOR_H

#include <stdint.h>
#include "cmsis_os2.h"
#include "imu.h"

/** @brief IMU任务栈大小（字） */
#define IMU_TASK_STACK_SIZE      512
/** @brief IMU任务优先级 */
#define IMU_TASK_PRIORITY        osPriorityBelowNormal
/** @brief IMU任务名称 */
#define IMU_TASK_NAME            "IMUTask"

/** @brief IMU数据队列大小 */
#define IMU_DATA_QUEUE_SIZE      32
/** @brief IMU数据上报间隔（毫秒） */
#define IMU_REPORT_INTERVAL_MS   10

/**
 * @brief IMU数据结构体
 */
typedef struct {
    IMU_SensorData_t data;      /**< 传感器数据 */
    uint8_t data_valid;          /**< 数据有效标志 */
    uint8_t sequence;            /**< 序列号 */
} IMU_Data_t;

/**
 * @brief IMU数据包结构体（用于传输）
 */
typedef struct {
    uint32_t packet_type;        /**< 数据包类型 */
    uint32_t timestamp;          /**< 时间戳 */
    uint16_t sequence;           /**< 序列号 */
    uint16_t data_length;        /**< 数据长度 */
    IMU_SensorData_t sensor_data;/**< 传感器数据 */
    uint8_t checksum;            /**< 校验和 */
} IMU_Packet_t;

/**
 * @brief IMU管理器结构体
 */
typedef struct {
    osThreadId_t task_handle;             /**< IMU任务句柄 */
    osMessageQueueId_t data_queue;        /**< 数据队列 */
    osTimerId_t report_timer;            /**< 上报定时器 */
    IMU_HandleTypeDef imu_handle;        /**< IMU句柄 */
    I2C_HandleTypeDef* i2c_handle;       /**< I2C句柄 */
    uint8_t is_running;                   /**< 运行状态 */
    uint16_t sample_interval_ms;          /**< 采样间隔（毫秒） */
    uint16_t sequence;                    /**< 序列号 */
} IMU_Manager_t;

/**
 * @brief 初始化IMU管理器
 * @param manager IMU管理器指针
 * @param hi2c I2C句柄指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Manager_Init(IMU_Manager_t* manager, I2C_HandleTypeDef* hi2c);

/**
 * @brief 启动IMU管理器
 * @param manager IMU管理器指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Manager_Start(IMU_Manager_t* manager);

/**
 * @brief 停止IMU管理器
 * @param manager IMU管理器指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Manager_Stop(IMU_Manager_t* manager);

/**
 * @brief 读取一次IMU数据
 * @param manager IMU管理器指针
 * @param data 数据输出指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Manager_Read(IMU_Manager_t* manager, IMU_Data_t* data);

/**
 * @brief 获取最新的IMU数据
 * @param manager IMU管理器指针
 * @param data 数据输出指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Manager_GetLatest(IMU_Manager_t* manager, IMU_Data_t* data);

/**
 * @brief 打包IMU数据
 * @param manager IMU管理器指针
 * @param packet 数据包输出指针
 * @param sensor_data 传感器数据指针
 * @return 数据包大小（字节）
 */
uint32_t IMU_Manager_PackData(IMU_Manager_t* manager, IMU_Packet_t* packet,
                               IMU_SensorData_t* sensor_data);

/**
 * @brief 计算IMU数据包校验和
 * @param packet 数据包指针
 * @return 校验和
 */
uint8_t IMU_Manager_CalculateChecksum(IMU_Packet_t* packet);

/**
 * @brief IMU任务入口
 * @param argument 任务参数（IMU管理器指针）
 */
void IMU_TaskEntry(void* argument);

#endif
