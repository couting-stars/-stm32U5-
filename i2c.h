/**
 ******************************************************************************
 * @file    i2c.h
 * @brief   I2C/SCCB 通信抽象层头文件
 *
 * 本模块提供了I2C总线的抽象层，用于管理多个I2C设备实例
 *
 * 支持的设备:
 * - OV5640 摄像头模块 (I2C1)
 * - ICM42670 IMU传感器 (I2C2)
 *
 * @note
 * - OV5640使用SCCB协议（与I2C兼容）
 * - 所有I2C操作使用HAL库实现，无阻塞延时
 * - 支持错误计数和状态查询
 ******************************************************************************
 */

#ifndef I2C_H
#define I2C_H

#include "main.h"
#include "stdint.h"

/*============================================================================*
 *                              I2C 状态枚举
 *============================================================================*/

/**
 * @brief I2C实例状态枚举
 * @note 用于跟踪每个I2C实例的当前状态
 */
typedef enum {
    I2C_STATE_UNINIT = 0,  /**< 未初始化 */
    I2C_STATE_READY,        /**< 就绪，可接受新请求 */
    I2C_STATE_BUSY,         /**< 忙，正在处理传输 */
    I2C_STATE_ERROR         /**< 错误状态 */
} I2C_State_t;

/*============================================================================*
 *                              I2C 实例枚举
 *============================================================================*/

/**
 * @brief I2C实例枚举
 * @note 定义系统中的I2C设备
 */
typedef enum {
    I2C_INSTANCE_CAMERA = 0,  /**< 摄像头I2C实例 (I2C1) */
    I2C_INSTANCE_IMU,         /**< IMU传感器I2C实例 (I2C2) */
    I2C_INSTANCE_MAX          /**< I2C实例总数 */
} I2C_Instance_t;

/*============================================================================*
 *                          I2C 句柄结构体
 *============================================================================*/

/**
 * @brief I2C实例句柄结构体
 * @note 封装了HAL I2C句柄和额外的状态信息
 *
 * 该结构体用于:
 * - 维护I2C实例的状态
 * - 跟踪传输错误
 * - 判断是否已初始化
 */
typedef struct {
    I2C_HandleTypeDef* handle;    /**< HAL库I2C句柄指针 */
    I2C_State_t state;            /**< 当前I2C状态 */
    uint32_t error_count;         /**< 传输错误计数 */
    uint8_t is_initialized;       /**< 初始化标志 */
} I2C_Handle_t;

/*============================================================================*
 *                              外部变量声明
 *============================================================================*/

/** @brief 摄像头I2C实例（全局） */
extern I2C_Handle_t hi2c_camera;

/** @brief IMU传感器I2C实例（全局） */
extern I2C_Handle_t hi2c_imu;

/*============================================================================*
 *                          I2C 初始化和反初始化
 *============================================================================*/

/**
 * @brief 初始化I2C实例
 * @param instance I2C实例ID (I2C_INSTANCE_CAMERA 或 I2C_INSTANCE_IMU)
 * @param hi2c    指向HAL I2C句柄的指针
 * @return HAL状态码 (HAL_OK, HAL_ERROR, HAL_BUSY, HAL_TIMEOUT)
 * @note 此函数将HAL句柄与抽象层关联，并设置初始状态
 */
HAL_StatusTypeDef I2C_Init(I2C_Instance_t instance, I2C_HandleTypeDef* hi2c);

/**
 * @brief 反初始化I2C实例
 * @param instance I2C实例ID
 * @return HAL状态码
 * @note 释放I2C实例相关资源
 */
HAL_StatusTypeDef I2C_DeInit(I2C_Instance_t instance);

/*============================================================================*
 *                          I2C 数据传输函数
 *============================================================================*/

/**
 * @brief 向I2C设备写入多个寄存器
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址 (7位地址，不含读写位)
 * @param reg_addr  寄存器地址 (16位，支持大地址)
 * @param data      要写入的数据缓冲区指针
 * @param size      要写入的数据字节数
 * @return HAL状态码
 * @note 此函数发送寄存器地址后，再发送数据
 *       适用于连续写入多个字节
 */
HAL_StatusTypeDef I2C_Write(I2C_Instance_t instance, uint16_t dev_addr,
                            uint16_t reg_addr, uint8_t* data, uint16_t size);

/**
 * @brief 从I2C设备读取多个寄存器
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址 (7位地址，不含读写位)
 * @param reg_addr  寄存器地址 (16位)
 * @param data      数据接收缓冲区指针
 * @param size      要读取的数据字节数
 * @return HAL状态码
 * @note 此函数先发送寄存器地址，然后读取数据
 *       适用于连续读取多个字节
 */
HAL_StatusTypeDef I2C_Read(I2C_Instance_t instance, uint16_t dev_addr,
                           uint16_t reg_addr, uint8_t* data, uint16_t size);

/*============================================================================*
 *                          I2C 单寄存器操作函数
 *============================================================================*/

/**
 * @brief 向I2C设备写入单个寄存器
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址 (7位地址)
 * @param reg_addr  寄存器地址 (16位)
 * @param value     要写入的字节值
 * @return HAL状态码
 * @note 这是最常用的寄存器写入函数，用于配置设备
 */
HAL_StatusTypeDef I2C_WriteReg(I2C_Instance_t instance, uint16_t dev_addr,
                               uint16_t reg_addr, uint8_t value);

/**
 * @brief 从I2C设备读取单个寄存器
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址 (7位地址)
 * @param reg_addr  寄存器地址 (16位)
 * @return 读取到的寄存器值 (0-255)
 * @note 这是最常用的寄存器读取函数
 */
uint8_t I2C_ReadReg(I2C_Instance_t instance, uint16_t dev_addr, uint16_t reg_addr);

/*============================================================================*
 *                          I2C 设备检测函数
 *============================================================================*/

/**
 * @brief 检查I2C设备是否就绪
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址 (7位地址)
 * @return HAL状态码 (HAL_OK=设备存在，其他=不存在)
 * @note 使用ACK检测方式确认设备是否存在
 *       常用于I2C设备初始化前的检测
 */
HAL_StatusTypeDef I2C_IsDeviceReady(I2C_Instance_t instance, uint16_t dev_addr);

/*============================================================================*
 *                          I2C 句柄和状态查询函数
 *============================================================================*/

/**
 * @brief 获取I2C实例的HAL句柄
 * @param instance I2C实例ID
 * @return 指向HAL I2C句柄的指针
 * @note 用于需要直接访问HAL句柄的场景
 */
I2C_HandleTypeDef* I2C_GetHandle(I2C_Instance_t instance);

/**
 * @brief 获取I2C实例的当前状态
 * @param instance I2C实例ID
 * @return I2C_State_t 状态枚举值
 * @note 可用于查询I2C是否忙碌或出错
 */
I2C_State_t I2C_GetState(I2C_Instance_t instance);

/**
 * @brief 获取摄像头I2C的HAL句柄
 * @return 指向hi2c1的指针
 * @note 便捷函数，专门用于摄像头I2C操作
 */
I2C_HandleTypeDef* I2C_GetCameraHandle(void);

/**
 * @brief 获取IMU I2C的HAL句柄
 * @return 指向hi2c2的指针
 * @note 便捷函数，专门用于IMU I2C操作
 */
I2C_HandleTypeDef* I2C_GetIMUHandle(void);

/*============================================================================*
 *                          I2C 错误处理函数
 *============================================================================*/

/**
 * @brief 获取I2C实例的错误计数
 * @param instance I2C实例ID
 * @return 累计传输错误次数
 * @note 可用于诊断I2C通信质量
 */
uint32_t I2C_GetErrorCount(I2C_Instance_t instance);

/**
 * @brief 重置I2C实例
 * @param instance I2C实例ID
 * @note 清除错误标志，重置状态为READY
 *       不会关闭I2C外设
 */
void I2C_Reset(I2C_Instance_t instance);

#endif /* I2C_H */
