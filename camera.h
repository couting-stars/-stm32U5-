/**
 ******************************************************************************
 * @file    camera.h
 * @brief   摄像头驱动抽象层头文件
 *
 * 本模块提供了摄像头数据采集的通用抽象层，支持多种摄像头配置
 *
 * 支持的功能:
 * - DCMI接口配置
 * - DMA双缓冲传输
 * - 多种分辨率支持 (320x240 到 1920x1080)
 * - 多种格式支持 (JPEG, RGB565, YUV422)
 * - 帧率控制
 * - 图像参数调节 (曝光、亮度、对比度、饱和度)
 *
 * @note
 * - 使用DMA双缓冲避免数据覆盖
 * - 支持JPEG和RGB565格式
 * - 通过回调函数通知新帧数据
 ******************************************************************************
 */

#ifndef CAMERA_H
#define CAMERA_H

#include "main.h"
#include "stdint.h"

/*============================================================================*
 *                              缓冲区大小配置
 *============================================================================*/

/** @brief 全尺寸帧缓冲区大小 (1920x1080 RGB565) */
#define CAMERA_FRAME_BUFFER_SIZE    (1920 * 1080 * 2)

/** @brief 双缓冲模式缓冲区大小 (640x480 RGB565) */
#define CAMERA_DOUBLE_BUFFER_SIZE   (640 * 480 * 2)

/*============================================================================*
 *                              摄像头状态枚举
 *============================================================================*/

/**
 * @brief 摄像头工作状态枚举
 */
typedef enum {
    CAMERA_STATE_UNINIT = 0,  /**< 未初始化 */
    CAMERA_STATE_INIT,         /**< 已初始化但未启动 */
    CAMERA_STATE_IDLE,         /**< 空闲状态 */
    CAMERA_STATE_STREAMING,    /**< 正在采集 */
    CAMERA_STATE_PAUSED,      /**< 已暂停 */
    CAMERA_STATE_ERROR         /**< 错误状态 */
} Camera_State_t;

/*============================================================================*
 *                              摄像头格式枚举
 *============================================================================*/

/**
 * @brief 摄像头输出格式枚举
 */
typedef enum {
    CAMERA_FORMAT_JPEG = 0,   /**< JPEG压缩格式 */
    CAMERA_FORMAT_RGB565,     /**< RGB565 16位原始格式 */
    CAMERA_FORMAT_YUV422      /**< YUV422格式 */
} Camera_Format_t;

/*============================================================================*
 *                              摄像头分辨率枚举
 *============================================================================*/

/**
 * @brief 摄像头分辨率枚举
 */
typedef enum {
    CAMERA_RES_320x240 = 0,   /**< 320x240 (QVGA) */
    CAMERA_RES_640x480,       /**< 640x480 (VGA) */
    CAMERA_RES_800x480,       /**< 800x480 (WVGA) */
    CAMERA_RES_1024x768,      /**< 1024x768 (XGA) */
    CAMERA_RES_1280x720,      /**< 1280x720 (HD) */
    CAMERA_RES_1920x1080      /**< 1920x1080 (Full HD) */
} Camera_Resolution_t;

/*============================================================================*
 *                          摄像头视频模式结构体
 *============================================================================*/

/**
 * @brief 摄像头视频模式配置结构体
 */
typedef struct {
    uint16_t width;              /**< 图像宽度（像素） */
    uint16_t height;             /**< 图像高度（像素） */
    uint32_t pixel_clock;        /**< 像素时钟（MHz） */
    uint8_t fps;                 /**< 帧率（fps） */
    Camera_Format_t format;      /**< 图像格式 */
} Camera_VideoMode_t;

/*============================================================================*
 *                          摄像头缓冲区结构体
 *============================================================================*/

/**
 * @brief 摄像头双缓冲管理结构体
 *
 * 双缓冲工作原理:
 * - buffer0 和 buffer1: 两个物理缓冲区
 * - current_buffer: DMA当前写入的缓冲区
 * - ready_buffer: 已完成采集等待处理的缓冲区
 * - active_buffer: 当前活跃缓冲区索引 (0或1)
 *
 * @note 使用Ping-Pong双缓冲机制避免数据覆盖
 */
typedef struct {
    uint8_t* buffer0;               /**< 缓冲区0指针 */
    uint8_t* buffer1;               /**< 缓冲区1指针 */
    uint8_t* current_buffer;        /**< 当前DMA写入缓冲区 */
    uint8_t* ready_buffer;         /**< 已就绪的缓冲区（可读取） */
    uint32_t buffer_size;          /**< 单个缓冲区大小（字节） */
    uint32_t frame_size;           /**< 当前帧实际大小（字节） */
    uint8_t active_buffer;         /**< 当前活跃缓冲区索引 */
    volatile uint8_t frame_ready;   /**< 帧就绪标志 */
    volatile uint8_t capture_in_progress; /**< 采集进行中标志 */
} Camera_Buffer_t;

/*============================================================================*
 *                          摄像头句柄结构体
 *============================================================================*/

/**
 * @brief 摄像头设备句柄结构体
 *
 * 这是摄像头驱动的核心结构体，包含了摄像头的所有状态信息
 */
typedef struct {
    DCMI_HandleTypeDef* hdcmi;      /**< DCMI外设句柄指针 */
    DMA_HandleTypeDef* hdma_dcmi;    /**< DMA外设句柄指针 */
    Camera_State_t state;           /**< 当前摄像头状态 */
    Camera_VideoMode_t video_mode;  /**< 当前视频模式配置 */
    Camera_Buffer_t buffer;         /**< 缓冲区管理结构 */
    uint32_t frame_count;           /**< 累计采集帧数 */
    uint32_t error_count;           /**< 错误计数 */
    uint8_t is_initialized;         /**< 初始化标志 */
} Camera_HandleTypeDef;

/*============================================================================*
 *                          摄像头回调函数结构体
 *============================================================================*/

/**
 * @brief 摄像头回调函数结构体
 *
 * 用于注册用户回调函数，在特定事件发生时调用
 */
typedef struct {
    void (*FrameCallback)(uint8_t* buffer, uint32_t size);  /**< 帧就绪回调 */
    void (*ErrorCallback)(uint32_t error);                   /**< 错误回调 */
} Camera_Callbacks_t;

/*============================================================================*
 *                              外部变量声明
 *============================================================================*/

/** @brief 摄像头设备全局句柄 */
extern Camera_HandleTypeDef hcamera;

/** @brief DCMI DMA句柄（供中断处理使用） */
extern DMA_HandleTypeDef hdma_dcmi;

/*============================================================================*
 *                          摄像头初始化和反初始化
 *============================================================================*/

/**
 * @brief 初始化摄像头驱动
 * @param hdcmi    DCMI外设句柄指针
 * @param hdma_dcmi DMA外设句柄指针
 * @return HAL状态码
 * @note 配置DCMI接口和DMA双缓冲
 */
HAL_StatusTypeDef CAMERA_Init(DCMI_HandleTypeDef* hdcmi, DMA_HandleTypeDef* hdma_dcmi);

/**
 * @brief 反初始化摄像头驱动
 * @return HAL状态码
 * @note 停止采集并释放资源
 */
HAL_StatusTypeDef CAMERA_DeInit(void);

/*============================================================================*
 *                          摄像头采集控制
 *============================================================================*/

/**
 * @brief 开始摄像头数据采集
 * @return HAL状态码
 * @note 启动DCMI和DMA，开始连续采集
 */
HAL_StatusTypeDef CAMERA_StartStreaming(void);

/**
 * @brief 停止摄像头数据采集
 * @return HAL状态码
 * @note 停止DCMI和DMA，采集停止
 */
HAL_StatusTypeDef CAMERA_StopStreaming(void);

/**
 * @brief 暂停摄像头数据采集
 * @return HAL状态码
 * @note 暂停但不完全停止，可恢复
 */
HAL_StatusTypeDef CAMERA_PauseStreaming(void);

/**
 * @brief 恢复摄像头数据采集
 * @return HAL状态码
 * @note 从暂停状态恢复采集
 */
HAL_StatusTypeDef CAMERA_ResumeStreaming(void);

/*============================================================================*
 *                          摄像头模式配置
 *============================================================================*/

/**
 * @brief 设置视频模式参数
 * @param mode 视频模式配置结构体指针
 * @return HAL状态码
 * @note 包括分辨率、帧率、格式等
 */
HAL_StatusTypeDef CAMERA_SetVideoMode(Camera_VideoMode_t* mode);

/**
 * @brief 获取当前视频模式参数
 * @param mode 视频模式输出结构体指针
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_GetVideoMode(Camera_VideoMode_t* mode);

/**
 * @brief 设置摄像头分辨率
 * @param res 分辨率枚举值
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_SetResolution(Camera_Resolution_t res);

/**
 * @brief 获取当前分辨率
 * @return 当前分辨率枚举值
 */
Camera_Resolution_t CAMERA_GetResolution(void);

/**
 * @brief 设置图像格式
 * @param format 格式枚举值
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_SetFormat(Camera_Format_t format);

/**
 * @brief 获取当前图像格式
 * @return 当前格式枚举值
 */
Camera_Format_t CAMERA_GetFormat(void);

/**
 * @brief 设置帧率
 * @param fps 目标帧率
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_SetFrameRate(uint8_t fps);

/**
 * @brief 获取当前帧率
 * @return 当前帧率
 */
uint8_t CAMERA_GetFrameRate(void);

/*============================================================================*
 *                          摄像头图像参数调节
 *============================================================================*/

/**
 * @brief 设置曝光值
 * @param exposure 曝光值
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_SetExposure(uint16_t exposure);

/**
 * @brief 设置亮度
 * @param brightness 亮度值 (0-255)
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_SetBrightness(uint8_t brightness);

/**
 * @brief 设置对比度
 * @param contrast 对比度值 (0-255)
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_SetContrast(uint8_t contrast);

/**
 * @brief 设置饱和度
 * @param saturation 饱和度值 (0-255)
 * @return HAL状态码
 */
HAL_StatusTypeDef CAMERA_SetSaturation(uint8_t saturation);

/*============================================================================*
 *                          摄像头状态查询
 *============================================================================*/

/**
 * @brief 获取累计采集帧数
 * @return 帧计数
 */
uint32_t CAMERA_GetFrameCount(void);

/**
 * @brief 获取错误计数
 * @return 错误计数
 */
uint32_t CAMERA_GetErrorCount(void);

/**
 * @brief 获取摄像头当前状态
 * @return 摄像头状态枚举
 */
Camera_State_t CAMERA_GetState(void);

/*============================================================================*
 *                          摄像头缓冲区操作
 *============================================================================*/

/**
 * @brief 获取已就绪的帧缓冲区指针
 * @return 就绪缓冲区指针（包含最新一帧数据）
 * @note 返回后buffer由调用者管理
 */
uint8_t* CAMERA_GetReadyBuffer(void);

/**
 * @brief 获取已就绪帧的大小
 * @return 帧数据大小（字节）
 */
uint32_t CAMERA_GetReadyFrameSize(void);

/**
 * @brief 释放当前缓冲区
 * @return HAL状态码
 * @note 通知驱动缓冲区已处理完成，可重新使用
 */
HAL_StatusTypeDef CAMERA_ReleaseBuffer(void);

/*============================================================================*
 *                          摄像头回调函数注册
 *============================================================================*/

/**
 * @brief 注册帧就绪回调函数
 * @param callback 回调函数指针 (buffer地址, 帧大小)
 * @note 每当有新帧就绪时调用
 */
void CAMERA_RegisterFrameCallback(void (*callback)(uint8_t*, uint32_t));

/**
 * @brief 注册错误回调函数
 * @param callback 回调函数指针 (错误码)
 * @note 发生错误时调用
 */
void CAMERA_RegisterErrorCallback(void (*callback)(uint32_t));

/*============================================================================*
 *                          摄像头中断处理
 *============================================================================*/

/**
 * @brief DCMI中断处理函数
 * @note 在DCMI_IRQHandler中调用
 */
void CAMERA_DCMI_IRQHandler(void);

/**
 * @brief DMA中断处理函数
 * @note 在DMA_IRQHandler中调用，处理传输完成和错误
 */
void CAMERA_DMA_IRQHandler(void);

/*============================================================================*
 *                          摄像头单帧采集
 *============================================================================*/

/**
 * @brief 采集单帧到指定缓冲区（阻塞）
 * @param buffer  目标缓冲区指针
 * @param timeout 超时时间（毫秒）
 * @return HAL状态码
 * @note 等待一帧数据采集完成
 */
HAL_StatusTypeDef CAMERA_CaptureFrame(uint8_t* buffer, uint32_t timeout);

/**
 * @brief 采集帧到指定缓冲区（双缓冲模式）
 * @param buffer_index 缓冲区索引 (0或1)
 * @return HAL状态码
 * @note 非阻塞，根据buffer_index选择目标缓冲区
 */
HAL_StatusTypeDef CAMERA_CaptureToBuffer(uint8_t buffer_index);

#endif /* CAMERA_H */
