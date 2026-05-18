#ifndef IMU_H
#define IMU_H

#include <stdint.h>
#include "stm32u5xx_hal.h"

#define IMU_I2C_ADDR             0x68
#define IMU_SPI_ADDR             0x00

#define IMU_DATA_SIZE            14
#define IMU_SAMPLE_RATE          200
#define IMU_SAMPLE_INTERVAL_MS   (1000 / IMU_SAMPLE_RATE)

typedef enum {
    IMU_UNINIT = 0,
    IMU_INIT_OK,
    IMU_ERROR
} IMU_Status_t;

typedef enum {
    IMU_INTERFACE_I2C = 0,
    IMU_INTERFACE_SPI
} IMU_Interface_t;

typedef enum {
    IMU_ACCEL_RANGE_2G = 0,
    IMU_ACCEL_RANGE_4G,
    IMU_ACCEL_RANGE_8G,
    IMU_ACCEL_RANGE_16G
} IMU_AccelRange_t;

typedef enum {
    IMU_GYRO_RANGE_125DPS = 0,
    IMU_GYRO_RANGE_250DPS,
    IMU_GYRO_RANGE_500DPS,
    IMU_GYRO_RANGE_1000DPS,
    IMU_GYRO_RANGE_2000DPS
} IMU_GyroRange_t;

typedef struct {
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;
    int16_t temperature;
} IMU_RawData_t;

typedef struct {
    float accel_x;
    float accel_y;
    float accel_z;
    float gyro_x;
    float gyro_y;
    float gyro_z;
    float temperature;
    uint32_t timestamp;
} IMU_SensorData_t;

typedef struct {
    IMU_Interface_t interface;
    IMU_AccelRange_t accel_range;
    IMU_GyroRange_t gyro_range;
    uint16_t sample_rate;
    uint8_t low_power_mode;
    uint8_t interrupt_enabled;
} IMU_Config_t;

typedef struct {
    I2C_HandleTypeDef* hi2c;
    SPI_HandleTypeDef* hspi;
    IMU_Interface_t interface;
    IMU_Status_t status;
    IMU_Config_t config;
    IMU_RawData_t raw_data;
    IMU_SensorData_t sensor_data;
} IMU_HandleTypeDef;

HAL_StatusTypeDef IMU_Init(IMU_HandleTypeDef* himu, I2C_HandleTypeDef* hi2c);
HAL_StatusTypeDef IMU_Init_SPI(IMU_HandleTypeDef* himu, SPI_HandleTypeDef* hspi);

HAL_StatusTypeDef IMU_ReadRawData(IMU_HandleTypeDef* himu);
HAL_StatusTypeDef IMU_ReadSensorData(IMU_HandleTypeDef* himu);

HAL_StatusTypeDef IMU_SetAccelRange(IMU_HandleTypeDef* himu, IMU_AccelRange_t range);
HAL_StatusTypeDef IMU_SetGyroRange(IMU_HandleTypeDef* himu, IMU_GyroRange_t range);
HAL_StatusTypeDef IMU_SetSampleRate(IMU_HandleTypeDef* himu, uint16_t rate);

HAL_StatusTypeDef IMU_EnterLowPowerMode(IMU_HandleTypeDef* himu);
HAL_StatusTypeDef IMU_ExitLowPowerMode(IMU_HandleTypeDef* himu);

HAL_StatusTypeDef IMU_SelfTest(IMU_HandleTypeDef* himu);

IMU_Status_t IMU_GetStatus(IMU_HandleTypeDef* himu);
void IMU_GetSensorData(IMU_HandleTypeDef* himu, IMU_SensorData_t* data);

#endif
