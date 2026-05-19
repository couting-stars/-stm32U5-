/**
 ******************************************************************************
 * @file    usbd_uvc.h
 * @brief   USB UVC（视频设备类）驱动头文件
 *
 * 本模块实现USB UVC视频功能：
 * - SETUP阶段处理（Probe/Commit）
 * - 视频数据发送
 * - 视频流控制
 ******************************************************************************
 */

#ifndef USBD_UVC_H
#define USBD_UVC_H

#include "usbd_conf.h"

/** @brief UVC视频输入端点地址 */
#define UVC_EP_IN                     0x81
/** @brief UVC端点最大数据包大小 */
#define UVC_EP_IN_SIZE                512
/** @brief UVC端点间隔（1ms） */
#define UVC_EP_IN_INTERVAL            1

/** @brief UVC最大载荷大小 */
#define UVC_MAX_PAYLOAD_SIZE          512
/** @brief UVC最大帧大小（640x480，16位色） */
#define UVC_MAX_FRAME_SIZE            (640 * 480 * 2)

/** @brief UVC视频流Probe请求 */
#define UVC_VS_PROBE                  0x0100
/** @brief UVC视频流Commit请求 */
#define UVC_VS_COMMIT                 0x0200

/** @brief UVC视频控制请求代码：未定义 */
#define UVC_VC_REQUEST_CODE_UNDEFINED  0x00
/** @brief UVC视频控制请求代码：设置当前值 */
#define UVC_VC_REQUEST_SET_CUR        0x01
/** @brief UVC视频控制请求代码：获取当前值 */
#define UVC_VC_REQUEST_GET_CUR        0x81
/** @brief UVC视频控制请求代码：获取最小值 */
#define UVC_VC_REQUEST_GET_MIN        0x82
/** @brief UVC视频控制请求代码：获取最大值 */
#define UVC_VC_REQUEST_GET_MAX        0x83
/** @brief UVC视频控制请求代码：获取分辨率 */
#define UVC_VC_REQUEST_GET_RES        0x84
/** @brief UVC视频控制请求代码：获取长度 */
#define UVC_VC_REQUEST_GET_LEN        0x85
/** @brief UVC视频控制请求代码：获取信息 */
#define UVC_VC_REQUEST_GET_INFO       0x86
/** @brief UVC视频控制请求代码：获取默认值 */
#define UVC_VC_REQUEST_GET_DEF        0x87

/** @brief UVC Probe控制 */
#define UVC_PROBE_CONTROL             0x01
/** @brief UVC静止图像Probe控制 */
#define UVC_STILL_PROBE_CONTROL       0x02
/** @brief UVC静止图像控制 */
#define UVC_STILL_IMAGE_CONTROL       0x03
/** @brief UVC静止图像错误分辨率 */
#define UVC_STILL_ERROR_RESOLUTION    0x04
/** @brief UVC流错误码 */
#define UVC_STREAM_ERROR_CODE         0x05
/** @brief UVC生成关键帧 */
#define UVC_GENERATE_KEY_FRAME        0x06
/** @brief UVC更新段 */
#define UVC_UPDATE_SEGMENT            0x07
/** @brief UVC同步传感器 */
#define UVC_SYNC_SENSORS              0x08

/** @brief UVC流传输无载荷体 */
#define UVC_STREAMING_NO_BODY         0x00
/** @brief UVC流传输有载荷体 */
#define UVC_STREAMING_BODY            0x01

/** @brief UVC静止图像未压缩 */
#define UVC_STILL_IMAGE_UNCOMPRESSED  0x04
/** @brief UVC静止图像MJPEG */
#define UVC_STILL_IMAGE_MJPEG        0x06

/**
 * @brief UVC视频流Probe控制结构体
 */
typedef struct {
    uint16_t bmHint;                 /**< 提示位掩码 */
    uint8_t  bFormatIndex;           /**< 格式索引 */
    uint8_t  bFrameIndex;            /**< 帧索引 */
    uint32_t dwFrameInterval;        /**< 帧间隔（100ns单位） */
    uint16_t wKeyFrameRate;          /**< 关键帧率 */
    uint16_t wPFrameRate;            /**< P帧率 */
    uint16_t wCompQuality;           /**< 压缩质量 */
    uint16_t wCompWindowSize;        /**< 压缩窗口大小 */
    uint8_t  bUsage;                 /**< 用途 */
    uint8_t  bBitDepthLuma;          /**< 亮度位深度 */
    uint8_t  bBmFeatures;            /**< 特性位掩码 */
    uint8_t  bFormatMJPEG;           /**< MJPEG格式 */
    uint16_t wWidth;                 /**< 宽度 */
    uint16_t wHeight;                /**< 高度 */
    uint32_t dwMinBitRate;           /**< 最小比特率 */
    uint32_t dwMaxBitRate;           /**< 最大比特率 */
    uint32_t dwMaxVideoFrameBufferSize;  /**< 最大视频帧缓冲区大小 */
    uint8_t  bInterfaceNumber;       /**< 接口编号 */
} __attribute__((packed)) UVC_VS_PROBE_CONTROL;

/**
 * @brief UVC视频载荷头结构体
 */
typedef struct {
    uint8_t  header_length;          /**< 头部长度 */
    uint8_t  header_bit_field;       /**< 头部位字段 */
    uint32_t dwPresentationTime;     /**< 显示时间戳 */
    uint8_t  source_clock_ref[6];    /**< 源时钟参考 */
    uint8_t  capture_latency[4];     /**< 捕获延迟 */
    uint8_t  reserved[2];            /**< 保留 */
} __attribute__((packed)) UVC_VIDEO_PAYLOAD_HEADER;

/**
 * @brief UVC句柄结构体
 */
typedef struct {
    uint8_t* video_buffer;           /**< 视频缓冲区指针 */
    uint32_t video_buffer_size;      /**< 视频缓冲区大小 */
    uint32_t video_data_length;      /**< 视频数据长度 */
    uint16_t current_frame_id;       /**< 当前帧ID */
    uint32_t timestamp;              /**< 时间戳 */
    uint8_t is_frame_complete;       /**< 帧是否完成 */
    uint8_t payload_type;            /**< 载荷类型 */
} UVC_HandleTypeDef;

/**
 * @brief UVC状态枚举
 */
typedef enum {
    UVC_STATE_UNINIT = 0,  /**< 未初始化 */
    UVC_STATE_INIT,        /**< 已初始化 */
    UVC_STATE_IDLE,        /**< 空闲 */
    UVC_STATE_STREAMING,   /**< 流传输中 */
    UVC_STATE_PAUSED,      /**< 已暂停 */
    UVC_STATE_ERROR        /**< 错误 */
} UVC_StateTypeDef;

/**
 * @brief UVC实例结构体
 */
typedef struct {
    UVC_StateTypeDef state;              /**< UVC状态 */
    UVC_VS_PROBE_CONTROL probe;          /**< Probe控制 */
    UVC_VS_PROBE_CONTROL commit;         /**< Commit控制 */
    uint8_t current_alternate;           /**< 当前备用设置 */
    uint8_t is_streaming;                /**< 是否正在传输 */
    uint8_t tx_busy;                     /**< 发送忙标志 */
    uint32_t frame_count;                /**< 帧计数 */
    uint32_t error_count;                /**< 错误计数 */
    uint8_t header_buffer[UVC_MAX_PAYLOAD_SIZE];  /**< 头部缓冲区 */
    uint8_t tx_buffer[UVC_MAX_PAYLOAD_SIZE];      /**< 发送缓冲区 */
    uint32_t tx_length;                  /**< 发送数据长度 */
} UVC_InstanceTypeDef;

/** @brief UVC USB设备句柄指针 */
extern USBD_HandleTypeDef* pdev_uvc;

/**
 * @brief 初始化UVC类
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UVC_Init(USBD_HandleTypeDef* pdev);

/**
 * @brief 反初始化UVC类
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UVC_DeInit(USBD_HandleTypeDef* pdev);

/**
 * @brief 处理UVC SETUP请求
 * @param pdev USB设备句柄指针
 * @param req SETUP请求指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UVC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);

/**
 * @brief 处理UVC数据IN阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UVC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 处理UVC数据OUT阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UVC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 获取当前UVC接口
 * @return 接口编号
 */
uint8_t USBD_UVC_GetInterface(void);

/**
 * @brief 设置UVC接口
 * @param pdev USB设备句柄指针
 * @param interface 接口编号
 */
void USBD_UVC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface);

/**
 * @brief 开始UVC视频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UVC_StartStreaming(void);

/**
 * @brief 停止UVC视频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UVC_StopStreaming(void);

/**
 * @brief 暂停UVC视频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UVC_PauseStreaming(void);

/**
 * @brief 恢复UVC视频流传输
 * @return HAL状态码
 */
HAL_StatusTypeDef UVC_ResumeStreaming(void);

/**
 * @brief 发送UVC视频帧
 * @param data 视频数据指针
 * @param size 数据大小
 * @return HAL状态码
 */
HAL_StatusTypeDef UVC_SendFrame(uint8_t* data, uint32_t size);

/**
 * @brief 发送UVC视频帧（带时间戳）
 * @param data 视频数据指针
 * @param size 数据大小
 * @param timestamp 时间戳
 * @return HAL状态码
 */
HAL_StatusTypeDef UVC_SendFrameWithHeader(uint8_t* data, uint32_t size, uint32_t timestamp);

/**
 * @brief 获取UVC状态
 * @return UVC状态
 */
UVC_StateTypeDef UVC_GetState(void);

/**
 * @brief 获取UVC帧计数
 * @return 帧数
 */
uint32_t UVC_GetFrameCount(void);

/**
 * @brief 获取UVC错误计数
 * @return 错误次数
 */
uint32_t UVC_GetErrorCount(void);

/**
 * @brief 设置UVC视频格式
 * @param width 宽度
 * @param height 高度
 * @param frame_interval 帧间隔
 */
void UVC_SetVideoFormat(uint16_t width, uint16_t height, uint32_t frame_interval);

/**
 * @brief 获取UVC视频格式
 * @param width 宽度输出指针
 * @param height 高度输出指针
 * @param frame_interval 帧间隔输出指针
 */
void UVC_GetVideoFormat(uint16_t* width, uint16_t* height, uint32_t* frame_interval);

/**
 * @brief 处理UVC视频数据
 * @param data 视频数据指针
 * @param size 数据大小
 */
void UVC_ProcessVideoData(uint8_t* data, uint32_t size);

#endif
