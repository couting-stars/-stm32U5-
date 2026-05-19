/**
 ******************************************************************************
 * @file    imu.h
 * @brief   IMU（惯性测量单元）驱动头文件
 *
 * 本模块提供IMU传感器的抽象驱动接口，支持：
 * - I2C和SPI通信接口
 * - 加速度计和陀螺仪量程配置
 * - 采样率配置
 * - 低功耗模式
 * - 自检功能
 *
 * 支持的传感器类型：ICM42670、MPU6050、BMI160等
 ******************************************************************************
 */

#ifndef IMU_H
#define IMU_H

#include <stdint.h>
#include "stm32u5xx_hal.h"

/** @brief IMU I2C设备地址（7位） */
#define IMU_I2C_ADDR             0x68
/** @brief IMU SPI片选地址（未使用） */
#define IMU_SPI_ADDR             0x00

/** @brief IMU原始数据大小（字节） */
#define IMU_DATA_SIZE            14
/** @brief IMU默认采样率（Hz） */
#define IMU_SAMPLE_RATE          200
/** @brief IMU采样间隔（毫秒） */
#define IMU_SAMPLE_INTERVAL_MS   (1000 / IMU_SAMPLE_RATE)

/**
 * @brief IMU状态枚举
 */
typedef enum {
    IMU_UNINIT = 0,          /**< 未初始化 */
    IMU_INIT_OK,             /**< 初始化成功 */
    IMU_ERROR                /**< 错误状态 */
} IMU_Status_t;

/**
 * @brief IMU通信接口枚举
 */
typedef enum {
    IMU_INTERFACE_I2C = 0,  /**< I2C通信接口 */
    IMU_INTERFACE_SPI        /**< SPI通信接口 */
} IMU_Interface_t;

/**
 * @brief 加速度计量程枚举
 */
typedef enum {
    IMU_ACCEL_RANGE_2G = 0,  /**< ±2g */
    IMU_ACCEL_RANGE_4G,      /**< ±4g */
    IMU_ACCEL_RANGE_8G,      /**< ±8g */
    IMU_ACCEL_RANGE_16G      /**< ±16g */
} IMU_AccelRange_t;

/**
 * @brief 陀螺仪量程枚举
 */
typedef enum {
    IMU_GYRO_RANGE_125DPS = 0,  /**< ±125°/s */
    IMU_GYRO_RANGE_250DPS,      /**< ±250°/s */
    IMU_GYRO_RANGE_500DPS,      /**< ±500°/s */
    IMU_GYRO_RANGE_1000DPS,     /**< ±1000°/s */
    IMU_GYRO_RANGE_2000DPS      /**< ±2000°/s */
} IMU_GyroRange_t;

/**
 * @brief IMU原始数据结构体
 * @note 直接从传感器寄存器读取的原始ADC值
 */
typedef struct {
    int16_t accel_x;         /**< 加速度计X轴原始值 */
    int16_t accel_y;         /**< 加速度计Y轴原始值 */
    int16_t accel_z;         /**< 加速度计Z轴原始值 */
    int16_t gyro_x;          /**< 陀螺仪X轴原始值 */
    int16_t gyro_y;          /**< 陀螺仪Y轴原始值 */
    int16_t gyro_z;          /**< 陀螺仪Z轴原始值 */
    int16_t temperature;     /**< 温度原始值 */
} IMU_RawData_t;

/**
 * @brief IMU传感器数据结构体（已转换）
 * @note 原始数据经过转换后的物理单位值
 */
typedef struct {
    float accel_x;           /**< 加速度计X轴（g） */
    float accel_y;           /**< 加速度计Y轴（g） */
    float accel_z;           /**< 加速度计Z轴（g） */
    float gyro_x;            /**< 陀螺仪X轴（°/s） */
    float gyro_y;            /**< 陀螺仪Y轴（°/s） */
    float gyro_z;            /**< 陀螺仪Z轴（°/s） */
    float temperature;       /**< 温度（℃） */
    uint32_t timestamp;      /**< 时间戳（毫秒） */
} IMU_SensorData_t;

/**
 * @brief IMU配置结构体
 */
typedef struct {
    IMU_Interface_t interface;      /**< 通信接口类型 */
    IMU_AccelRange_t accel_range;   /**< 加速度计量程 */
    IMU_GyroRange_t gyro_range;     /**< 陀螺仪量程 */
    uint16_t sample_rate;           /**< 采样率（Hz） */
    uint8_t low_power_mode;         /**< 低功耗模式使能 */
    uint8_t interrupt_enabled;      /**< 中断使能 */
} IMU_Config_t;

/**
 * @brief IMU句柄结构体
 */
typedef struct {
    I2C_HandleTypeDef* hi2c;        /**< I2C外设句柄指针 */
    SPI_HandleTypeDef* hspi;        /**< SPI外设句柄指针 */
    IMU_Interface_t interface;      /**< 当前使用的通信接口 */
    IMU_Status_t status;            /**< IMU状态 */
    IMU_Config_t config;            /**< IMU配置 */
    IMU_RawData_t raw_data;         /**< 原始数据缓存 */
    IMU_SensorData_t sensor_data;   /**< 传感器数据缓存 */
} IMU_HandleTypeDef;

/**
 * @brief 初始化IMU（I2C接口）
 * @param himu IMU句柄指针
 * @param hi2c I2C外设句柄指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Init(IMU_HandleTypeDef* himu, I2C_HandleTypeDef* hi2c);

/**
 * @brief 初始化IMU（SPI接口）
 * @param himu IMU句柄指针
 * @param hspi SPI外设句柄指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_Init_SPI(IMU_HandleTypeDef* himu, SPI_HandleTypeDef* hspi);

/**
 * @brief 读取IMU原始数据
 * @param himu IMU句柄指针
 * @return HAL状态码
 * @note 数据存储在himu->raw_data中
 */
HAL_StatusTypeDef IMU_ReadRawData(IMU_HandleTypeDef* himu);

/**
 * @brief 读取并转换IMU传感器数据
 * @param himu IMU句柄指针
 * @return HAL状态码
 * @note 数据存储在himu->sensor_data中
 */
HAL_StatusTypeDef IMU_ReadSensorData(IMU_HandleTypeDef* himu);

/**
 * @brief 设置加速度计量程
 * @param himu IMU句柄指针
 * @param range 量程枚举值
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_SetAccelRange(IMU_HandleTypeDef* himu, IMU_AccelRange_t range);

/**
 * @brief 设置陀螺仪量程
 * @param himu IMU句柄指针
 * @param range 量程枚举值
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_SetGyroRange(IMU_HandleTypeDef* himu, IMU_GyroRange_t range);

/**
 * @brief 设置采样率
 * @param himu IMU句柄指针
 * @param rate 采样率（Hz）
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_SetSampleRate(IMU_HandleTypeDef* himu, uint16_t rate);

/**
 * @brief 进入低功耗模式
 * @param himu IMU句柄指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_EnterLowPowerMode(IMU_HandleTypeDef* himu);

/**
 * @brief 退出低功耗模式
 * @param himu IMU句柄指针
 * @return HAL状态码
 */
HAL_StatusTypeDef IMU_ExitLowPowerMode(IMU_HandleTypeDef* himu);

/**
 * @brief IMU自检
 * @param himu IMU句柄指针
 * @return HAL状态码
 * @note 自检成功返回HAL_OK，失败返回HAL_ERROR
 */
HAL_StatusTypeDef IMU_SelfTest(IMU_HandleTypeDef* himu);

/**
 * @brief 获取IMU状态
 * @param himu IMU句柄指针
 * @return IMU状态枚举值
 */
IMU_Status_t IMU_GetStatus(IMU_HandleTypeDef* himu);

/**
 * @brief 获取传感器数据
 * @param himu IMU句柄指针
 * @param data 数据输出结构体指针
 */
void IMU_GetSensorData(IMU_HandleTypeDef* himu, IMU_SensorData_t* data);

#endif
