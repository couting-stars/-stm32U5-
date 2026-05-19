/**
 ******************************************************************************
 * @file    usbd_uac.h
 * @brief   USB UAC（音频设备类）驱动头文件
 *
 * 本模块实现USB UAC音频功能：
 * - SETUP阶段处理（静音、音量控制）
 * - 音频数据发送
 * - 音频流控制
 ******************************************************************************
 */

#ifndef USBD_UAC_H
#define USBD_UAC_H

#include "usbd_conf.h"

/** @brief UAC音频输入端点地址 */
#define UAC_EP_IN                     0x82
/** @brief UAC端点最大数据包大小 */
#define UAC_EP_IN_SIZE                192
/** @brief UAC端点间隔（1ms） */
#define UAC_EP_IN_INTERVAL            1

/** @brief UAC采样率（Hz） */
#define UAC_SAMPLE_RATE              48000
/** @brief UAC位深度 */
#define UAC_BIT_DEPTH                16
/** @brief UAC通道数 */
#define UAC_CHANNEL_COUNT            1

/** @brief UAC最大载荷大小 */
#define UAC_MAX_PAYLOAD_SIZE         192

/** @brief UAC静音控制 */
#define UAC_MUTE_CONTROL             0x01
/** @brief UAC音量控制 */
#define UAC_VOLUME_CONTROL           0x02

/** @brief UAC功能单元请求代码：未定义 */
#define UAC_FU_REQUEST_CODE_UNDEFINED  0x00
/** @brief UAC功能单元请求代码：设置当前值 */
#define UAC_FU_REQUEST_SET_CUR        0x01
/** @brief UAC功能单元请求代码：获取当前值 */
#define UAC_FU_REQUEST_GET_CUR        0x81
/** @brief UAC功能单元请求代码：获取最小值 */
#define UAC_FU_REQUEST_GET_MIN        0x82
/** @brief UAC功能单元请求代码：获取最大值 */
#define UAC_FU_REQUEST_GET_MAX        0x83
/** @brief UAC功能单元请求代码：获取分辨率 */
#define UAC_FU_REQUEST_GET_RES        0x84

/** @brief UAC时钟源实体ID */
#define UAC_CLOCK_SOURCE_ENTITY       0x10
/** @brief UAC输入终端ID */
#define UAC_INPUT_TERMINAL_ID         0x01
/** @brief UAC功能单元ID */
#define UAC_FEATURE_UNIT_ID           0x02
/** @brief UAC输出终端ID */
#define UAC_OUTPUT_TERMINAL_ID        0x03

/** @brief UAC输入终端类型 */
#define UAC_INPUT_TERMINAL_TYPE       0x01
/** @brief UAC麦克风类型 */
#define UAC_MICROPHONE_TYPE          0x0201

/** @brief UAC处理单元 */
#define UAC_PROCESSING_UNIT           0x04
/** @brief UAC版本（1.0） */
#define UAC_UAC_VERSION               0x0100

/**
 * @brief UAC音频流格式类型I描述符
 */
typedef struct {
    uint8_t  bLength;          /**< 描述符长度 */
    uint8_t  bDescriptorType;  /**< 描述符类型 */
    uint16_t bcdADC;          /**< USB音频设备类版本 */
    uint8_t  bChannelCount;   /**< 通道数 */
    uint16_t wChannelConfig;  /**< 通道配置 */
    uint8_t  iChannelNames;   /**< 通道名称字符串索引 */
    uint8_t  bBitResolution;  /**< 位深度 */
    uint8_t  bSamFreqType;    /**< 采样频率类型 */
    uint8_t  tSamFreq[3];     /**< 采样频率 */
} __attribute__((packed)) UAC_AS_FORMAT_TYPE_I_DESC;

/**
 * @brief UAC功能控制结构体
 */
typedef struct {
    uint8_t bmMute;      /**< 静音位掩码 */
    uint16_t bmVolume;   /**< 音量位掩码 */
} __attribute__((packed)) UAC_FEATURE_CONTROL;

/**
 * @brief UAC状态枚举
 */
typedef enum {
    UAC_STATE_UNINIT = 0,  /**< 未初始化 */
    UAC_STATE_INIT,        /**< 已初始化 */
    UAC_STATE_IDLE,        /**< 空闲 */
    UAC_STATE_STREAMING,   /**< 流传输中 */
    UAC_STATE_PAUSED,      /**< 已暂停 */
    UAC_STATE_ERROR        /**< 错误 */
} UAC_StateTypeDef;

/**
 * @brief UAC实例结构体
 */
typedef struct {
    UAC_StateTypeDef state;              /**< UAC状态 */
    uint8_t current_alternate;           /**< 当前备用设置 */
    uint8_t is_streaming;                /**< 是否正在传输 */
    uint8_t tx_busy;                     /**< 发送忙标志 */
    uint32_t sample_count;               /**< 采样计数 */
    uint32_t error_count;                /**< 错误计数 */
    uint16_t volume;                     /**< 音量 */
    uint8_t mute;                        /**< 静音状态 */
    uint8_t tx_buffer[UAC_MAX_PAYLOAD_SIZE];  /**< 发送缓冲区 */
    uint32_t tx_length;                  /**< 发送长度 */
} UAC_InstanceTypeDef;

/** @brief UAC USB设备句柄指针 */
extern USBD_HandleTypeDef* pdev_uac;

/**
 * @brief 初始化UAC类
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UAC_Init(USBD_HandleTypeDef* pdev);

/**
 * @brief 反初始化UAC类
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UAC_DeInit(USBD_HandleTypeDef* pdev);

/**
 * @brief 处理UAC SETUP请求
 * @param pdev USB设备句柄指针
 * @param req SETUP请求指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UAC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);

/**
 * @brief 处理UAC数据IN阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UAC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 处理UAC数据OUT阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UAC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 获取当前UAC接口
 * @return 接口编号
 */
uint8_t USBD_UAC_GetInterface(void);

/**
 * @brief 设置UAC接口
 * @param pdev USB设备句柄指针
 * @param interface 接口编号
 */
void USBD_UAC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface);

/**
 * @brief 开始UAC音频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UAC_StartStreaming(void);

/**
 * @brief 停止UAC音频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UAC_StopStreaming(void);

/**
 * @brief 暂停UAC音频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UAC_PauseStreaming(void);

/**
 * @brief 恢复UAC音频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UAC_ResumeStreaming(void);

/**
 * @brief 发送UAC音频数据
 * @param data 音频数据指针（立体声）
 * @param sample_count 采样点数
 * @return HAL状态码
 */
HAL_StatusTypeDef UAC_SendAudioData(int16_t* data, uint32_t sample_count);

/**
 * @brief 发送UAC单声道音频数据
 * @param mono_data 单声道音频数据
 * @return HAL状态码
 */
HAL_StatusTypeDef UAC_SendAudioDataMono(int16_t mono_data);

/**
 * @brief 获取UAC状态
 * @return UAC状态
 */
UAC_StateTypeDef UAC_GetState(void);

/**
 * @brief 获取UAC采样计数
 * @return 采样点数
 */
uint32_t UAC_GetSampleCount(void);

/**
 * @brief 获取UAC错误计数
 * @return 错误次数
 */
uint32_t UAC_GetErrorCount(void);

/**
 * @brief 设置UAC音量
 * @param volume 音量值
 */
void UAC_SetVolume(uint16_t volume);

/**
 * @brief 获取UAC音量
 * @return 音量值
 */
uint16_t UAC_GetVolume(void);

/**
 * @brief 设置UAC静音
 * @param mute 1-静音，0-取消静音
 */
void UAC_SetMute(uint8_t mute);

/**
 * @brief 获取UAC静音状态
 * @return 1-静音，0-未静音
 */
uint8_t UAC_GetMute(void);

/**
 * @brief 处理UAC音频数据
 * @param data 音频数据指针
 * @param sample_count 采样点数
 */
void UAC_ProcessAudioData(int16_t* data, uint32_t sample_count);

#endif
