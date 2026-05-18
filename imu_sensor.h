#ifndef IMU_SENSOR_H
#define IMU_SENSOR_H

#include <stdint.h>
#include "cmsis_os2.h"
#include "imu.h"

#define IMU_TASK_STACK_SIZE      512
#define IMU_TASK_PRIORITY        osPriorityBelowNormal
#define IMU_TASK_NAME            "IMUTask"

#define IMU_DATA_QUEUE_SIZE      32
#define IMU_REPORT_INTERVAL_MS   10

typedef struct {
    IMU_SensorData_t data;
    uint8_t data_valid;
    uint8_t sequence;
} IMU_Data_t;

typedef struct {
    uint32_t packet_type;
    uint32_t timestamp;
    uint16_t sequence;
    uint16_t data_length;
    IMU_SensorData_t sensor_data;
    uint8_t checksum;
} IMU_Packet_t;

typedef struct {
    osThreadId_t task_handle;
    osMessageQueueId_t data_queue;
    osTimerId_t report_timer;
    IMU_HandleTypeDef imu_handle;
    I2C_HandleTypeDef* i2c_handle;
    uint8_t is_running;
    uint16_t sample_interval_ms;
    uint16_t sequence;
} IMU_Manager_t;

HAL_StatusTypeDef IMU_Manager_Init(IMU_Manager_t* manager, I2C_HandleTypeDef* hi2c);
HAL_StatusTypeDef IMU_Manager_Start(IMU_Manager_t* manager);
HAL_StatusTypeDef IMU_Manager_Stop(IMU_Manager_t* manager);

HAL_StatusTypeDef IMU_Manager_Read(IMU_Manager_t* manager, IMU_Data_t* data);
HAL_StatusTypeDef IMU_Manager_GetLatest(IMU_Manager_t* manager, IMU_Data_t* data);

uint32_t IMU_Manager_PackData(IMU_Manager_t* manager, IMU_Packet_t* packet,
                               IMU_SensorData_t* sensor_data);
uint8_t IMU_Manager_CalculateChecksum(IMU_Packet_t* packet);

void IMU_TaskEntry(void* argument);

#endif
