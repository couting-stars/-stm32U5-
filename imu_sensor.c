/**
 ******************************************************************************
 * @file    imu_sensor.c
 * @brief   IMU传感器管理器实现
 *
 * 本模块实现IMU传感器的高层管理功能：
 * - 初始化和配置IMU
 * - 定时采样
 * - 数据队列管理
 * - 数据打包和校验
 ******************************************************************************
 */

#include "imu_sensor.h"
#include "main.h"
#include "app_tasks.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

/** @brief 最新的IMU数据缓存 */
static IMU_Data_t latest_imu_data;
/** @brief IMU初始化标志 */
static uint8_t imu_initialized = 0;

/**
 * @brief IMU上报定时器回调（未使用）
 * @param argument 回调参数
 */
static void IMU_ReportTimerCallback(void* argument)
{
    (void)argument;
}

/**
 * @brief 初始化IMU管理器
 * @param manager IMU管理器指针
 * @param hi2c I2C句柄指针
 * @return HAL状态码
 *
 * 初始化流程：
 * 1. 清零管理器结构体
 * 2. 创建数据队列
 * 3. 初始化IMU
 * 4. 配置IMU参数（量程、采样率）
 */
HAL_StatusTypeDef IMU_Manager_Init(IMU_Manager_t* manager, I2C_HandleTypeDef* hi2c)
{
    if (manager == NULL || hi2c == NULL)
    {
        return HAL_ERROR;
    }

    memset(manager, 0, sizeof(IMU_Manager_t));

    manager->i2c_handle = hi2c;
    manager->sample_interval_ms = IMU_REPORT_INTERVAL_MS;
    manager->is_running = 0;
    manager->sequence = 0;

    manager->data_queue = osMessageQueueNew(IMU_DATA_QUEUE_SIZE,
                                            sizeof(IMU_Data_t),
                                            NULL);
    if (manager->data_queue == NULL)
    {
        return HAL_ERROR;
    }

    manager->imu_handle.hi2c = hi2c;
    manager->imu_handle.interface = IMU_INTERFACE_I2C;
    manager->imu_handle.status = IMU_UNINIT;

    if (IMU_Init(&manager->imu_handle, hi2c) != HAL_OK)
    {
        return HAL_ERROR;
    }

    IMU_SetAccelRange(&manager->imu_handle, IMU_ACCEL_RANGE_2G);
    IMU_SetGyroRange(&manager->imu_handle, IMU_GYRO_RANGE_250DPS);
    IMU_SetSampleRate(&manager->imu_handle, IMU_SAMPLE_RATE);

    imu_initialized = 1;

    return HAL_OK;
}

/**
 * @brief 启动IMU管理器
 * @param manager IMU管理器指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Manager_Start(IMU_Manager_t* manager)
{
    if (manager == NULL)
    {
        return HAL_ERROR;
    }

    if (!imu_initialized)
    {
        return HAL_ERROR;
    }

    manager->is_running = 1;

    return HAL_OK;
}

/**
 * @brief 停止IMU管理器
 * @param manager IMU管理器指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Manager_Stop(IMU_Manager_t* manager)
{
    if (manager == NULL)
    {
        return HAL_ERROR;
    }

    manager->is_running = 0;

    return HAL_OK;
}

/**
 * @brief 读取一次IMU数据
 * @param manager IMU管理器指针
 * @param data 数据输出指针
 * @return HAL状态码
 *
 * 读取流程：
 * 1. 从IMU传感器读取数据
 * 2. 填充数据结构体
 * 3. 增加序列号
 */
HAL_StatusTypeDef IMU_Manager_Read(IMU_Manager_t* manager, IMU_Data_t* data)
{
    if (manager == NULL || data == NULL)
    {
        return HAL_ERROR;
    }

    if (IMU_ReadSensorData(&manager->imu_handle) != HAL_OK)
    {
        return HAL_ERROR;
    }

    memcpy(&data->data, &manager->imu_handle.sensor_data, sizeof(IMU_SensorData_t));
    data->sequence = manager->sequence++;
    data->data_valid = 1;

    return HAL_OK;
}

/**
 * @brief 获取最新的IMU数据
 * @param manager IMU管理器指针
 * @param data 数据输出指针
 * @return HAL状态码
 * @note 直接从缓存中获取最新数据
 */
HAL_StatusTypeDef IMU_Manager_GetLatest(IMU_Manager_t* manager, IMU_Data_t* data)
{
    (void)manager;

    if (data == NULL)
    {
        return HAL_ERROR;
    }

    memcpy(data, &latest_imu_data, sizeof(IMU_Data_t));

    return HAL_OK;
}

/**
 * @brief 打包IMU数据
 * @param manager IMU管理器指针
 * @param packet 数据包输出指针
 * @param sensor_data 传感器数据指针
 * @return 数据包大小（字节）
 *
 * 打包内容：
 * - 数据包类型
 * - 时间戳
 * - 序列号
 * - 数据长度
 * - 传感器数据
 * - 校验和
 */
uint32_t IMU_Manager_PackData(IMU_Manager_t* manager, IMU_Packet_t* packet,
                               IMU_SensorData_t* sensor_data)
{
    (void)manager;

    if (packet == NULL || sensor_data == NULL)
    {
        return 0;
    }

    packet->packet_type = 0x01;
    packet->timestamp = sensor_data->timestamp;
    packet->sequence = manager->sequence++;
    packet->data_length = sizeof(IMU_SensorData_t);
    memcpy(&packet->sensor_data, sensor_data, sizeof(IMU_SensorData_t));
    packet->checksum = IMU_Manager_CalculateChecksum(packet);

    return sizeof(IMU_Packet_t);
}

/**
 * @brief 计算IMU数据包校验和
 * @param packet 数据包指针
 * @return 校验和
 * @note 计算除checksum字段外所有字节的累加和
 */
uint8_t IMU_Manager_CalculateChecksum(IMU_Packet_t* packet)
{
    uint8_t checksum = 0;
    uint8_t* data = (uint8_t*)packet;
    uint32_t len = sizeof(IMU_Packet_t) - 1;

    for (uint32_t i = 0; i < len; i++)
    {
        checksum += data[i];
    }

    return checksum;
}

/**
 * @brief IMU任务入口
 * @param argument 任务参数（IMU管理器指针）
 *
 * 任务流程：
 * 1. 启动IMU管理器
 * 2. 主循环：
 *    - 定时采样
 *    - 更新最新数据缓存
 *    - 将数据放入队列
 */
void IMU_TaskEntry(void* argument)
{
    IMU_Manager_t* manager = (IMU_Manager_t*)argument;

    if (manager == NULL)
    {
        for (;;)
        {
            osDelay(1000);
        }
    }

    IMU_Manager_Start(manager);

    IMU_Data_t imu_data;
    uint32_t last_sample_time = 0;
    uint32_t current_time;

    for (;;)
    {
        current_time = osKernelGetTickCount();

        if (current_time - last_sample_time >= manager->sample_interval_ms)
        {
            if (IMU_Manager_Read(manager, &imu_data) == HAL_OK)
            {
                memcpy(&latest_imu_data, &imu_data, sizeof(IMU_Data_t));

                if (osMessageQueuePut(manager->data_queue, &imu_data, 0, 0) != osOK)
                {
                }
            }

            last_sample_time = current_time;
        }

        osDelay(1);
    }
}

/**
 * @brief 获取最新IMU数据指针
 * @return 最新数据指针
 */
IMU_SensorData_t* IMU_GetLatestData(void)
{
    return &latest_imu_data.data;
}

/**
 * @brief 检查IMU数据是否有效
 * @return 有效返回1，无效返回0
 */
uint8_t IMU_IsDataValid(void)
{
    return latest_imu_data.data_valid;
}
