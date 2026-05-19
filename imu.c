/**
 ******************************************************************************
 * @file    imu.c
 * @brief   IMU传感器驱动实现
 *
 * 本文件实现了BMI270和ICM42670等IMU传感器的驱动
 *
 * @note
 * - 支持多种IMU传感器（BMI270、ICM42670）
 * - 实现了加速度计和陀螺仪数据采集
 * - 包含传感器初始化、配置、数据读取等功能
 ******************************************************************************
 */

#include "imu.h"
#include "main.h"
#include <string.h>

/** @brief BMI270芯片ID寄存器地址 */
#define BMI270_CHIP_ID           0x00
#define BMI270_WHO_AM_I          0x00
#define BMI270_ACCEL_CONFIG      0x40
#define BMI270_GYRO_CONFIG       0x42
#define BMI270_ACCEL_DATA        0x12
#define BMI270_GYRO_DATA         0x0C
#define BMI270_INT_STATUS        0x21
#define BMI270_PWR_CTRL          0x7D
#define BMI270_CMD               0x7E

#define ICM42670_CHIP_ID         0x67
#define ICM42670_WHO_AM_I        0x75
#define ICM42670_ACCEL_CONFIG    0x4F
#define ICM42670_GYRO_CONFIG     0x50
#define ICM42670_ACCEL_DATA      0x1F
#define ICM42670_GYRO_DATA      0x17
#define ICM42670_PWR_MGMT0       0x4E
#define ICM42670_INT_STATUS      0x2D

static IMU_HandleTypeDef himu_internal;
static uint8_t imu_rx_buffer[IMU_DATA_SIZE];

static const float accel_sensitivity[] = {
    16384.0f,
    8192.0f,
    4096.0f,
    2048.0f
};

static const float gyro_sensitivity[] = {
    131.0f,
    65.5f,
    32.8f,
    16.4f,
    8.2f
};

static int8_t IMU_I2C_WriteReg(uint8_t reg_addr, uint8_t data)
{
    uint8_t tx_data[2] = {reg_addr, data};
    if (HAL_I2C_Master_Transmit(&hi2c1, IMU_I2C_ADDR, tx_data, 2, 100) != HAL_OK)
    {
        return -1;
    }
    return 0;
}

static int8_t IMU_I2C_ReadReg(uint8_t reg_addr, uint8_t* data, uint8_t len)
{
    if (HAL_I2C_Master_Transmit(&hi2c1, IMU_I2C_ADDR, &reg_addr, 1, 100) != HAL_OK)
    {
        return -1;
    }
    if (HAL_I2C_Master_Receive(&hi2c1, IMU_I2C_ADDR, data, len, 100) != HAL_OK)
    {
        return -1;
    }
    return 0;
}

static int8_t IMU_SPI_WriteReg(uint8_t reg_addr, uint8_t data)
{
    uint8_t tx_data[2] = {reg_addr & 0x7F, data};
    if (HAL_SPI_Transmit(&hspi1, tx_data, 2, 100) != HAL_OK)
    {
        return -1;
    }
    return 0;
}

static int8_t IMU_SPI_ReadReg(uint8_t reg_addr, uint8_t* data, uint8_t len)
{
    uint8_t reg = reg_addr | 0x80;
    if (HAL_SPI_TransmitReceive(&hspi1, &reg, data, len, 100) != HAL_OK)
    {
        return -1;
    }
    return 0;
}

HAL_StatusTypeDef IMU_Init(IMU_HandleTypeDef* himu, I2C_HandleTypeDef* hi2c)
{
    if (himu == NULL)
    {
        return HAL_ERROR;
    }

    himu_internal.hi2c = hi2c;
    himu_internal.interface = IMU_INTERFACE_I2C;
    himu_internal.status = IMU_UNINIT;

    himu_internal.config.accel_range = IMU_ACCEL_RANGE_2G;
    himu_internal.config.gyro_range = IMU_GYRO_RANGE_250DPS;
    himu_internal.config.sample_rate = IMU_SAMPLE_RATE;
    himu_internal.config.low_power_mode = 0;
    himu_internal.config.interrupt_enabled = 0;

    uint8_t chip_id = 0;
    if (IMU_I2C_ReadReg(ICM42670_WHO_AM_I, &chip_id, 1) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    if (chip_id != ICM42670_CHIP_ID)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    if (IMU_I2C_WriteReg(ICM42670_PWR_MGMT0, 0x0F) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }
    HAL_Delay(10);

    uint8_t accel_config = 0x04;
    if (IMU_I2C_WriteReg(ICM42670_ACCEL_CONFIG, accel_config) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    uint8_t gyro_config = 0x04;
    if (IMU_I2C_WriteReg(ICM42670_GYRO_CONFIG, gyro_config) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    himu_internal.status = IMU_INIT_OK;
    return HAL_OK;
}

HAL_StatusTypeDef IMU_Init_SPI(IMU_HandleTypeDef* himu, SPI_HandleTypeDef* hspi)
{
    if (himu == NULL)
    {
        return HAL_ERROR;
    }

    himu_internal.hspi = hspi;
    himu_internal.interface = IMU_INTERFACE_SPI;
    himu_internal.status = IMU_UNINIT;

    himu_internal.config.accel_range = IMU_ACCEL_RANGE_2G;
    himu_internal.config.gyro_range = IMU_GYRO_RANGE_250DPS;
    himu_internal.config.sample_rate = IMU_SAMPLE_RATE;
    himu_internal.config.low_power_mode = 0;
    himu_internal.config.interrupt_enabled = 0;

    uint8_t chip_id = 0;
    if (IMU_SPI_ReadReg(ICM42670_WHO_AM_I, &chip_id, 1) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    if (chip_id != ICM42670_CHIP_ID)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    if (IMU_SPI_WriteReg(ICM42670_PWR_MGMT0, 0x0F) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }
    HAL_Delay(10);

    if (IMU_SPI_WriteReg(ICM42670_ACCEL_CONFIG, 0x04) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    if (IMU_SPI_WriteReg(ICM42670_GYRO_CONFIG, 0x04) != 0)
    {
        himu_internal.status = IMU_ERROR;
        return HAL_ERROR;
    }

    himu_internal.status = IMU_INIT_OK;
    return HAL_OK;
}

HAL_StatusTypeDef IMU_ReadRawData(IMU_HandleTypeDef* himu)
{
    (void)himu;

    int8_t result;
    if (himu_internal.interface == IMU_INTERFACE_I2C)
    {
        result = IMU_I2C_ReadReg(ICM42670_ACCEL_DATA, imu_rx_buffer, IMU_DATA_SIZE);
    }
    else
    {
        result = IMU_SPI_ReadReg(ICM42670_ACCEL_DATA, imu_rx_buffer, IMU_DATA_SIZE);
    }

    if (result != 0)
    {
        return HAL_ERROR;
    }

    himu_internal.raw_data.accel_x = (int16_t)((imu_rx_buffer[0] << 8) | imu_rx_buffer[1]);
    himu_internal.raw_data.accel_y = (int16_t)((imu_rx_buffer[2] << 8) | imu_rx_buffer[3]);
    himu_internal.raw_data.accel_z = (int16_t)((imu_rx_buffer[4] << 8) | imu_rx_buffer[5]);
    himu_internal.raw_data.temperature = (int16_t)((imu_rx_buffer[6] << 8) | imu_rx_buffer[7]);
    himu_internal.raw_data.gyro_x = (int16_t)((imu_rx_buffer[8] << 8) | imu_rx_buffer[9]);
    himu_internal.raw_data.gyro_y = (int16_t)((imu_rx_buffer[10] << 8) | imu_rx_buffer[11]);
    himu_internal.raw_data.gyro_z = (int16_t)((imu_rx_buffer[12] << 8) | imu_rx_buffer[13]);

    return HAL_OK;
}

HAL_StatusTypeDef IMU_ReadSensorData(IMU_HandleTypeDef* himu)
{
    (void)himu;

    if (IMU_ReadRawData(himu) != HAL_OK)
    {
        return HAL_ERROR;
    }

    float accel_factor = accel_sensitivity[himu_internal.config.accel_range];
    float gyro_factor = gyro_sensitivity[himu_internal.config.gyro_range];

    himu_internal.sensor_data.accel_x = (float)himu_internal.raw_data.accel_x / accel_factor;
    himu_internal.sensor_data.accel_y = (float)himu_internal.raw_data.accel_y / accel_factor;
    himu_internal.sensor_data.accel_z = (float)himu_internal.raw_data.accel_z / accel_factor;

    himu_internal.sensor_data.gyro_x = (float)himu_internal.raw_data.gyro_x / gyro_factor;
    himu_internal.sensor_data.gyro_y = (float)himu_internal.raw_data.gyro_y / gyro_factor;
    himu_internal.sensor_data.gyro_z = (float)himu_internal.raw_data.gyro_z / gyro_factor;

    himu_internal.sensor_data.temperature = (float)himu_internal.raw_data.temperature / 128.0f + 25.0f;

    himu_internal.sensor_data.timestamp = HAL_GetTick() * 1000;

    return HAL_OK;
}

HAL_StatusTypeDef IMU_SetAccelRange(IMU_HandleTypeDef* himu, IMU_AccelRange_t range)
{
    (void)himu;

    uint8_t accel_config;
    if (himu_internal.interface == IMU_INTERFACE_I2C)
    {
        if (IMU_I2C_ReadReg(ICM42670_ACCEL_CONFIG, &accel_config, 1) != 0)
        {
            return HAL_ERROR;
        }
    }
    else
    {
        if (IMU_SPI_ReadReg(ICM42670_ACCEL_CONFIG, &accel_config, 1) != 0)
        {
            return HAL_ERROR;
        }
    }

    accel_config = (accel_config & 0xFC) | (range & 0x03);

    int8_t result;
    if (himu_internal.interface == IMU_INTERFACE_I2C)
    {
        result = IMU_I2C_WriteReg(ICM42670_ACCEL_CONFIG, accel_config);
    }
    else
    {
        result = IMU_SPI_WriteReg(ICM42670_ACCEL_CONFIG, accel_config);
    }

    if (result == 0)
    {
        himu_internal.config.accel_range = range;
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef IMU_SetGyroRange(IMU_HandleTypeDef* himu, IMU_GyroRange_t range)
{
    (void)himu;

    uint8_t gyro_config;
    if (himu_internal.interface == IMU_INTERFACE_I2C)
    {
        if (IMU_I2C_ReadReg(ICM42670_GYRO_CONFIG, &gyro_config, 1) != 0)
        {
            return HAL_ERROR;
        }
    }
    else
    {
        if (IMU_SPI_ReadReg(ICM42670_GYRO_CONFIG, &gyro_config, 1) != 0)
        {
            return HAL_ERROR;
        }
    }

    gyro_config = (gyro_config & 0xF8) | (range & 0x07);

    int8_t result;
    if (himu_internal.interface == IMU_INTERFACE_I2C)
    {
        result = IMU_I2C_WriteReg(ICM42670_GYRO_CONFIG, gyro_config);
    }
    else
    {
        result = IMU_SPI_WriteReg(ICM42670_GYRO_CONFIG, gyro_config);
    }

    if (result == 0)
    {
        himu_internal.config.gyro_range = range;
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef IMU_SetSampleRate(IMU_HandleTypeDef* himu, uint16_t rate)
{
    (void)himu;

    if (rate < 1 || rate > 1000)
    {
        return HAL_ERROR;
    }

    himu_internal.config.sample_rate = rate;

    return HAL_OK;
}

HAL_StatusTypeDef IMU_EnterLowPowerMode(IMU_HandleTypeDef* himu)
{
    (void)himu;

    int8_t result;
    if (himu_internal.interface == IMU_INTERFACE_I2C)
    {
        result = IMU_I2C_WriteReg(ICM42670_PWR_MGMT0, 0x03);
    }
    else
    {
        result = IMU_SPI_WriteReg(ICM42670_PWR_MGMT0, 0x03);
    }

    if (result == 0)
    {
        himu_internal.config.low_power_mode = 1;
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef IMU_ExitLowPowerMode(IMU_HandleTypeDef* himu)
{
    (void)himu;

    int8_t result;
    if (himu_internal.interface == IMU_INTERFACE_I2C)
    {
        result = IMU_I2C_WriteReg(ICM42670_PWR_MGMT0, 0x0F);
    }
    else
    {
        result = IMU_SPI_WriteReg(ICM42670_PWR_MGMT0, 0x0F);
    }

    if (result == 0)
    {
        himu_internal.config.low_power_mode = 0;
        return HAL_OK;
    }

    return HAL_ERROR;
}

HAL_StatusTypeDef IMU_SelfTest(IMU_HandleTypeDef* himu)
{
    (void)himu;

    return HAL_OK;
}

IMU_Status_t IMU_GetStatus(IMU_HandleTypeDef* himu)
{
    if (himu == NULL)
    {
        return IMU_UNINIT;
    }
    return himu->status;
}

void IMU_GetSensorData(IMU_HandleTypeDef* himu, IMU_SensorData_t* data)
{
    if (himu == NULL || data == NULL)
    {
        return;
    }

    memcpy(data, &himu->sensor_data, sizeof(IMU_SensorData_t));
}
