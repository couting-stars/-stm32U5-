/**
 ******************************************************************************
 * @file    ov5640.h
 * @brief   OV5640摄像头驱动头文件
 *
 * 本模块提供OV5640摄像头的驱动接口，支持：
 * - 多种分辨率
 * - JPEG/RGB565/YUV422输出格式
 * - 帧率设置
 * - 图像质量调整（曝光、亮度、对比度、饱和度）
 * - 自动对焦
 * - 水平/垂直翻转
 ******************************************************************************
 */

#ifndef OV5640_H
#define OV5640_H

#include "main.h"
#include "stdint.h"

/** @brief OV5640 I2C地址（8位，实际7位地址为0x3C） */
#define OV5640_I2C_ADDR                 0x78
/** @brief OV5640芯片ID */
#define OV5640_CHIP_ID                  0x5640
/** @brief 芯片ID高字节寄存器地址 */
#define OV5640_REG_CHIP_ID_HIGH         0x300A
/** @brief 芯片ID低字节寄存器地址 */
#define OV5640_REG_CHIP_ID_LOW          0x300B

/**
 * @brief OV5640分辨率枚举
 */
typedef enum {
    OV5640_320x240 = 0,    /**< 320x240 */
    OV5640_640x480,        /**< 640x480 */
    OV5640_800x480,        /**< 800x480 */
    OV5640_1024x768,       /**< 1024x768 */
    OV5640_1280x720,       /**< 1280x720 (720p) */
    OV5640_1920x1080       /**< 1920x1080 (1080p) */
} OV5640_Resolution_t;

/**
 * @brief OV5640工作模式枚举
 */
typedef enum {
    OV5640_MODE_STILL = 0,    /**< 静态拍照模式 */
    OV5640_MODE_VIDEO,         /**< 视频模式 */
    OV5640_MODE_VIDEO_HIF      /**< 高速接口视频模式 */
} OV5640_Mode_t;

/**
 * @brief OV5640电源状态枚举
 */
typedef enum {
    OV5640_POWER_OFF = 0,    /**< 关机 */
    OV5640_POWER_ON,         /**< 开机 */
    OV5640_POWER_STANDBY     /**< 待机 */
} OV5640_PowerState_t;

/**
 * @brief OV5640句柄结构体
 */
typedef struct {
    OV5640_Resolution_t resolution;    /**< 当前分辨率 */
    OV5640_Mode_t mode;                 /**< 当前工作模式 */
    OV5640_PowerState_t power_state;    /**< 电源状态 */
    uint8_t is_initialized;             /**< 初始化标志 */
    uint32_t frame_count;               /**< 帧计数 */
} OV5640_HandleTypeDef;

/**
 * @brief 初始化OV5640摄像头
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Init(void);

/**
 * @brief 反初始化OV5640摄像头
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_DeInit(void);

/**
 * @brief 复位OV5640摄像头
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Reset(void);

/**
 * @brief 设置睡眠模式
 * @param enable 1-睡眠，0-唤醒
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Sleep(uint8_t enable);

/**
 * @brief 设置分辨率
 * @param res 分辨率枚举
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_Resolution(OV5640_Resolution_t res);

/**
 * @brief 获取当前分辨率
 * @return 分辨率枚举
 */
OV5640_Resolution_t OV5640_Get_Resolution(void);

/**
 * @brief 设置JPEG输出模式
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_JPEG_Mode(void);

/**
 * @brief 设置RGB565输出模式
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_RGB565_Mode(void);

/**
 * @brief 设置YUV422输出模式
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_YUV422_Mode(void);

/**
 * @brief 设置帧率
 * @param fps 帧率（帧/秒）
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_Frame_Rate(uint8_t fps);

/**
 * @brief 获取当前帧率
 * @return 帧率（帧/秒）
 */
uint8_t OV5640_Get_Frame_Rate(void);

/**
 * @brief 设置曝光值
 * @param exposure 曝光值
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_Exposure(uint16_t exposure);

/**
 * @brief 设置亮度
 * @param brightness 亮度值（0-255）
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_Brightness(uint8_t brightness);

/**
 * @brief 设置对比度
 * @param contrast 对比度值（0-255）
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_Contrast(uint8_t contrast);

/**
 * @brief 设置饱和度
 * @param saturation 饱和度值（0-255）
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_Saturation(uint8_t saturation);

/**
 * @brief 设置特殊效果
 * @param effect 效果值
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_Special_Effects(uint8_t effect);

/**
 * @brief 设置水平翻转
 * @param enable 1-开启，0-关闭
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_HFlip(uint8_t enable);

/**
 * @brief 设置垂直翻转
 * @param enable 1-开启，0-关闭
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Set_VFlip(uint8_t enable);

/**
 * @brief 初始化自动对焦
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Auto_Focus_Init(void);

/**
 * @brief 触发自动对焦
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Auto_Focus_Trigger(void);

/**
 * @brief 写OV5640寄存器
 * @param reg 寄存器地址（16位）
 * @param data 数据（8位）
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Write_Reg(uint16_t reg, uint8_t data);

/**
 * @brief 读OV5640寄存器
 * @param reg 寄存器地址（16位）
 * @return 寄存器值（8位）
 */
uint8_t OV5640_Read_Reg(uint16_t reg);

/**
 * @brief 读取芯片ID
 * @param chip_id 芯片ID输出指针
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Read_ID(uint16_t* chip_id);

/**
 * @brief 检查摄像头是否就绪
 * @return 1-就绪，0-未就绪
 */
uint8_t OV5640_Is_Ready(void);

#endif
