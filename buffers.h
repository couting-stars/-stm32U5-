/**
 ******************************************************************************
 * @file    buffers.h
 * @brief   双缓冲和环形缓冲区管理头文件
 *
 * 本模块实现了用于摄像头和音频数据流的双缓冲机制（Ping-Pong Buffer）
 * 以及用于CDC虚拟串口通信的环形缓冲区（Ring Buffer）
 *
 * @note
 * - 双缓冲机制：两个缓冲区交替使用，一个用于DMA传输，一个用于数据处理
 * - 环形缓冲区：FIFO结构，适用于生产者-消费者模式的数据传输
 ******************************************************************************
 */

#ifndef BUFFERS_H
#define BUFFERS_H

#include <stdint.h>
#include <stdbool.h>
#include "cmsis_os2.h"

/*============================================================================*
 *                              缓冲区容量配置
 *============================================================================*/

/** @brief 摄像头帧缓冲区宽度（像素） */
#define CAMERA_FRAME_WIDTH  640

/** @brief 摄像头帧缓冲区高度（像素） */
#define CAMERA_FRAME_HEIGHT 480

/**
 * @brief 摄像头帧缓冲区大小（字节）
 * @note RGB565格式: 640 x 480 x 2 = 614,400 字节
 *       JPEG格式通常更小，此处按最大可能大小分配
 */
#define CAMERA_FRAME_SIZE   (CAMERA_FRAME_WIDTH * CAMERA_FRAME_HEIGHT * 2)

/** @brief 音频采样率（Hz）- 48kHz是USB音频标准采样率 */
#define AUDIO_SAMPLE_RATE   48000

/**
 * @brief 音频帧大小（采样点数）
 * @note 每帧480个采样点，配合48kHz采样率，约10ms一帧
 */
#define AUDIO_FRAME_SIZE    480

/**
 * @brief 音频缓冲区大小（字节）
 * @note 16位音频，双声道：480 x 2 x 2 = 1920 字节
 */
#define AUDIO_BUFFER_SIZE   (AUDIO_FRAME_SIZE * 2)

/** @brief CDC串口缓冲区大小（字节） */
#define CDC_BUFFER_SIZE     512

/*============================================================================*
 *                              缓冲区状态枚举
 *============================================================================*/

/**
 * @brief 缓冲区状态枚举
 * @note 用于跟踪双缓冲区的当前状态
 */
typedef enum {
    BUFFER_EMPTY = 0,      /**< 缓冲区为空，可写入 */
    BUFFER_FILLING,        /**< 缓冲区正在填充数据（DMA传输中） */
    BUFFER_FULL,           /**< 缓冲区已满，数据可读 */
    BUFFER_PROCESSING      /**< 缓冲区正在被处理 */
} BufferState_t;

/*============================================================================*
 *                              双缓冲结构体
 *============================================================================*/

/**
 * @brief 双缓冲结构体（传统版本，保留兼容）
 * @note 用于FreeRTOS信号量同步的双缓冲机制
 *       - 两个缓冲区交替使用
 *       - semReady: 缓冲区数据就绪信号量
 *       - semDone: 缓冲区处理完成信号量
 */
typedef struct {
    uint8_t* data[2];              /**< 指向两个缓冲区的指针数组 */
    uint16_t writeIndex;           /**< 当前写入缓冲区索引（0或1） */
    uint16_t readIndex;            /**< 当前读取缓冲区索引（0或1） */
    BufferState_t state[2];        /**< 两个缓冲区的状态 */
    osSemaphoreId_t semReady;      /**< 数据就绪信号量（消费者等待） */
    osSemaphoreId_t semDone;       /**< 处理完成信号量（生产者等待） */
    uint32_t frameSize;            /**< 帧数据大小（字节） */
} DoubleBuffer_t;

/*============================================================================*
 *                          摄像头双缓冲结构体
 *============================================================================*/

/**
 * @brief 摄像头双缓冲结构体
 * @note 针对摄像头数据采集优化的双缓冲机制
 *
 * 工作流程:
 * 1. DMA将摄像头数据写入buffer[activeBuffer]
 * 2. 一帧结束后，切换activeBuffer
 * 3. USB任务从另一个缓冲区读取数据发送
 */
typedef struct {
    uint8_t* buffer[2];            /**< 两个摄像头数据缓冲区指针 */
    uint8_t activeBuffer;          /**< 当前活跃缓冲区索引（0或1） */
    volatile uint8_t frameReady;   /**< 帧就绪标志（volatile防止编译器优化） */
    uint32_t frameSize;            /**< 当前帧大小（字节） */
    osSemaphoreId_t semaphore;     /**< 帧完成信号量 */
} CameraDoubleBuffer_t;

/*============================================================================*
 *                          音频双缓冲结构体
 *============================================================================*/

/**
 * @brief 音频双缓冲结构体
 * @note 针对音频数据采集优化的双缓冲机制
 *       结构与CameraDoubleBuffer_t相同，工作原理一致
 */
typedef struct {
    uint8_t* buffer[2];            /**< 两个音频数据缓冲区指针 */
    uint8_t activeBuffer;          /**< 当前活跃缓冲区索引（0或1） */
    volatile uint8_t frameReady;   /**< 帧就绪标志 */
    uint32_t frameSize;            /**< 当前帧大小（字节） */
    osSemaphoreId_t semaphore;     /**< 帧完成信号量 */
} AudioDoubleBuffer_t;

/*============================================================================*
 *                          环形缓冲区结构体
 *============================================================================*/

/**
 * @brief 环形缓冲区结构体（FIFO队列）
 * @note 用于CDC虚拟串口的数据缓冲
 *
 * 特性:
 * - 线程安全：使用信号量实现空/满状态同步
 * - 覆盖式写入：当缓冲区满时，新数据会覆盖旧数据
 * - 高效寻址：head指向写入位置，tail指向读取位置
 */
typedef struct {
    uint8_t* data;                 /**< 缓冲区数据指针 */
    uint32_t size;                /**< 缓冲区总大小（字节） */
    uint32_t head;                 /**< 写入位置索引 */
    uint32_t tail;                 /**< 读取位置索引 */
    osSemaphoreId_t semNotEmpty;   /**< 非空信号量（读者等待） */
    osSemaphoreId_t semNotFull;    /**< 非满信号量（写者等待） */
} RingBuffer_t;

/*============================================================================*
 *                              外部变量声明
 *============================================================================*/

/** @brief 摄像头双缓冲实例（传统版本） */
extern DoubleBuffer_t cameraBuffer;

/** @brief 音频双缓冲实例（传统版本） */
extern DoubleBuffer_t audioBuffer;

/** @brief CDC发送环形缓冲区 */
extern RingBuffer_t cdcTxBuffer;

/** @brief CDC接收环形缓冲区 */
extern RingBuffer_t cdcRxBuffer;

/** @brief 摄像头缓冲区0（物理内存） */
extern uint8_t cameraBuf0[CAMERA_FRAME_SIZE];

/** @brief 摄像头缓冲区1（物理内存） */
extern uint8_t cameraBuf1[CAMERA_FRAME_SIZE];

/*============================================================================*
 *                              函数声明
 *============================================================================*/

/**
 * @brief 初始化摄像头双缓冲
 * @note 初始化双缓冲结构、信号量，为DMA传输做准备
 */
void CameraDoubleBuffer_Init(void);

/**
 * @brief 初始化音频双缓冲
 * @note 初始化音频双缓冲结构、信号量，为SAI DMA传输做准备
 */
void AudioDoubleBuffer_Init(void);

/**
 * @brief 初始化环形缓冲区
 * @param rb     环形缓冲区指针
 * @param buffer 数据缓冲区指针
 * @param size   缓冲区大小（字节）
 * @note 为环形缓冲区分配内存并初始化信号量
 */
void RingBuffer_Init(RingBuffer_t* rb, uint8_t* buffer, uint32_t size);

/**
 * @brief 向环形缓冲区写入数据
 * @param rb   环形缓冲区指针
 * @param data 数据指针
 * @param len  数据长度（字节）
 * @return 成功返回true，失败返回false
 * @note 如果缓冲区满，写入会失败
 */
bool RingBuffer_Write(RingBuffer_t* rb, const uint8_t* data, uint32_t len);

/**
 * @brief 从环形缓冲区读取数据
 * @param rb   环形缓冲区指针
 * @param data 数据输出缓冲区指针
 * @param len  要读取的数据长度（字节）
 * @return 成功返回true，失败返回false
 * @note 读取后数据从缓冲区移除
 */
bool RingBuffer_Read(RingBuffer_t* rb, uint8_t* data, uint32_t len);

/**
 * @brief 获取环形缓冲区可用数据长度
 * @param rb 环形缓冲区指针
 * @return 可读取的数据字节数
 * @note 用于检查缓冲区中有多少数据可读
 */
uint32_t RingBuffer_Available(RingBuffer_t* rb);

/**
 * @brief 获取环形缓冲区可用数据长度（别名）
 * @param rb 环形缓冲区指针
 * @return 可读取的数据字节数
 */
uint32_t RingBuffer_GetAvailable(RingBuffer_t* rb);

/**
 * @brief 预览环形缓冲区数据（不移除）
 * @param rb     环形缓冲区指针
 * @param offset 偏移量（从读取位置开始）
 * @param data   数据输出变量指针
 * @return 成功返回true，失败返回false
 * @note 用于查看数据而不实际读取（消费）它们
 */
bool RingBuffer_Peek(RingBuffer_t* rb, uint32_t offset, uint8_t* data);

/**
 * @brief 切换摄像头双缓冲到另一个缓冲区
 * @param db 摄像头双缓冲指针
 * @note 切换activeBuffer，同时重置frameReady标志
 */
void CameraDoubleBuffer_Switch(CameraDoubleBuffer_t* db);

/**
 * @brief 获取摄像头双缓冲的写缓冲区指针
 * @param db 摄像头双缓冲指针
 * @return 当前应该写入的缓冲区指针
 * @note DMA应该向此缓冲区写入数据
 */
uint8_t* CameraDoubleBuffer_GetWriteBuffer(CameraDoubleBuffer_t* db);

/**
 * @brief 获取摄像头双缓冲的读缓冲区指针
 * @param db 摄像头双缓冲指针
 * @return 包含已接收数据的缓冲区指针
 * @note USB任务应该从此缓冲区读取数据发送
 */
uint8_t* CameraDoubleBuffer_GetReadBuffer(CameraDoubleBuffer_t* db);

/**
 * @brief 标记摄像头双缓冲帧数据就绪
 * @param db 摄像头双缓冲指针
 * @note 一帧数据接收完成后调用，释放信号量通知消费者
 */
void CameraDoubleBuffer_MarkReady(CameraDoubleBuffer_t* db);

#endif /* BUFFERS_H */
