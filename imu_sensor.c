#include "imu_sensor.h"
#include "main.h"
#include "app_tasks.h"
#include <string.h>

extern I2C_HandleTypeDef hi2c1;

static IMU_Data_t latest_imu_data;
static uint8_t imu_initialized = 0;

static void IMU_ReportTimerCallback(void* argument)
{
    (void)argument;
}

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

HAL_StatusTypeDef IMU_Manager_Stop(IMU_Manager_t* manager)
{
    if (manager == NULL)
    {
        return HAL_ERROR;
    }

    manager->is_running = 0;

    return HAL_OK;
}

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

IMU_SensorData_t* IMU_GetLatestData(void)
{
    return &latest_imu_data.data;
}

uint8_t IMU_IsDataValid(void)
{
    return latest_imu_data.data_valid;
}
