/**
 ******************************************************************************
 * @file    app_tasks.h
 * @brief   FreeRTOS应用任务头文件
 *
 * 本文件定义了系统的四个主要FreeRTOS任务：
 * - CameraTask: 摄像头数据采集任务
 * - AudioTask: 音频数据采集任务
 * - USBTask: USB数据传输任务
 * - IMUTask: IMU传感器数据采集任务
 ******************************************************************************
 */

#ifndef APP_TASKS_H
#define APP_TASKS_H

#include "cmsis_os2.h"

/**
 * @brief 摄像头任务入口函数
 * @param argument 任务参数（未使用）
 * @note 初始化摄像头双缓冲，启动DCMI DMA传输，处理帧数据
 */
void StartCameraTask(void *argument);

/**
 * @brief 音频任务入口函数
 * @param argument 任务参数（未使用）
 * @note 初始化音频双缓冲，启动SAI DMA传输，处理音频数据
 */
void StartAudioTask(void *argument);

/**
 * @brief USB任务入口函数
 * @param argument 任务参数（未使用）
 * @note 初始化CDC环形缓冲区，处理USB数据传输
 */
void StartUSBTask(void *argument);

/**
 * @brief IMU任务入口函数
 * @param argument 任务参数（未使用）
 * @note 周期性读取IMU传感器数据
 */
void StartIMUTask(void *argument);

#endif
