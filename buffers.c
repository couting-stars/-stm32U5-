/**
 ******************************************************************************
 * @file    buffers.c
 * @brief   双缓冲和环形缓冲区管理实现
 *
 * 本文件实现了 buffers.h 中声明的所有缓冲区管理函数
 *
 * @note
 * - 摄像头双缓冲：使用Ping-Pong机制避免数据覆盖
 * - 音频双缓冲：与摄像头类似，用于音频帧同步
 * - 环形缓冲区：用于CDC串口数据的可靠传输
 ******************************************************************************
 */

#include "buffers.h"
#include "main.h"
#include <string.h>

/*============================================================================*
 *                          物理内存缓冲区定义
 *============================================================================*/

/**
 * @brief 摄像头双缓冲物理内存 - 缓冲区0
 * @note 大小: 640 x 480 x 2 = 614,400 字节 (RGB565)
 */
uint8_t cameraBuf0[CAMERA_FRAME_SIZE];

/**
 * @brief 摄像头双缓冲物理内存 - 缓冲区1
 * @note 与cameraBuf0组成双缓冲对
 */
uint8_t cameraBuf1[CAMERA_FRAME_SIZE];

/**
 * @brief 音频双缓冲物理内存 - 缓冲区0
 * @note 大小: 480 x 2 = 960 字节 (单声道16位)
 */
static uint8_t audioBuf0[AUDIO_BUFFER_SIZE];

/**
 * @brief 音频双缓冲物理内存 - 缓冲区1
 * @note 与audioBuf0组成双缓冲对
 */
static uint8_t audioBuf1[AUDIO_BUFFER_SIZE];

/**
 * @brief CDC发送环形缓冲区物理内存
 * @note 大小: 512 字节
 */
static uint8_t cdcTxBufferData[CDC_BUFFER_SIZE];

/**
 * @brief CDC接收环形缓冲区物理内存
 * @note 大小: 512 字节
 */
static uint8_t cdcRxBufferData[CDC_BUFFER_SIZE];

/*============================================================================*
 *                              全局缓冲实例
 *============================================================================*/

/** @brief 摄像头双缓冲实例（传统版本） */
DoubleBuffer_t cameraBuffer;

/** @brief 音频双缓冲实例（传统版本） */
DoubleBuffer_t audioBuffer;

/** @brief CDC发送环形缓冲区实例 */
RingBuffer_t cdcTxBuffer;

/** @brief CDC接收环形缓冲区实例 */
RingBuffer_t cdcRxBuffer;

/** @brief 摄像头双缓冲实例（优化版本） */
static CameraDoubleBuffer_t cameraDoubleBuffer;

/** @brief 音频双缓冲实例（优化版本） */
static AudioDoubleBuffer_t audioDoubleBuffer;

/*============================================================================*
 *                      摄像头双缓冲初始化
 *============================================================================*/

/**
 * @brief 初始化摄像头双缓冲系统
 * @note 此函数初始化两套双缓冲机制:
 *       1. 传统版本(DoubleBuffer_t): 使用两个信号量同步
 *       2. 优化版本(CameraDoubleBuffer_t): 使用单一信号量
 *
 * 信号量初始状态:
 * - semReady = 0 (初始无可用数据)
 * - semDone = 1 (初始缓冲区可用)
 */
void CameraDoubleBuffer_Init(void)
{
    /* 初始化传统版本双缓冲 */
    cameraBuffer.data[0] = cameraBuf0;
    cameraBuffer.data[1] = cameraBuf1;
    cameraBuffer.writeIndex = 0;
    cameraBuffer.readIndex = 0;
    cameraBuffer.state[0] = BUFFER_EMPTY;
    cameraBuffer.state[1] = BUFFER_EMPTY;
    cameraBuffer.frameSize = CAMERA_FRAME_SIZE;
    cameraBuffer.semReady = osSemaphoreNew(1, 0, NULL);  /* 0=无信号，阻止消费者 */
    cameraBuffer.semDone = osSemaphoreNew(1, 1, NULL);   /* 1=有信号，缓冲区可用 */

    /* 初始化优化版本双缓冲 */
    cameraDoubleBuffer.buffer[0] = cameraBuf0;
    cameraDoubleBuffer.buffer[1] = cameraBuf1;
    cameraDoubleBuffer.activeBuffer = 0;
    cameraDoubleBuffer.frameReady = 0;
    cameraDoubleBuffer.frameSize = CAMERA_FRAME_SIZE;
    cameraDoubleBuffer.semaphore = osSemaphoreNew(1, 0, NULL);
}

/*============================================================================*
 *                      音频双缓冲初始化
 *============================================================================*/

/**
 * @brief 初始化音频双缓冲系统
 * @note 与摄像头双缓冲类似，但使用不同的缓冲区大小
 *
 * 音频帧结构:
 * - 480个采样点/帧
 * - 16位采样深度
 * - 单声道
 * - 帧率 = 48000 / 480 = 100 Hz (每10ms一帧)
 */
void AudioDoubleBuffer_Init(void)
{
    /* 初始化传统版本双缓冲 */
    audioBuffer.data[0] = audioBuf0;
    audioBuffer.data[1] = audioBuf1;
    audioBuffer.writeIndex = 0;
    audioBuffer.readIndex = 0;
    audioBuffer.state[0] = BUFFER_EMPTY;
    audioBuffer.state[1] = BUFFER_EMPTY;
    audioBuffer.frameSize = AUDIO_BUFFER_SIZE;
    audioBuffer.semReady = osSemaphoreNew(1, 0, NULL);
    audioBuffer.semDone = osSemaphoreNew(1, 1, NULL);

    /* 初始化优化版本双缓冲 */
    audioDoubleBuffer.buffer[0] = audioBuf0;
    audioDoubleBuffer.buffer[1] = audioBuf1;
    audioDoubleBuffer.activeBuffer = 0;
    audioDoubleBuffer.frameReady = 0;
    audioDoubleBuffer.frameSize = AUDIO_BUFFER_SIZE;
    audioDoubleBuffer.semaphore = osSemaphoreNew(1, 0, NULL);
}

/*============================================================================*
 *                      环形缓冲区初始化
 *============================================================================*/

/**
 * @brief 初始化环形缓冲区
 * @param rb     环形缓冲区指针
 * @param buffer 物理内存缓冲区指针
 * @param size   缓冲区大小（字节）
 * @note 初始化head和tail为0，表示缓冲区为空
 *       创建两个信号量用于同步
 */
void RingBuffer_Init(RingBuffer_t* rb, uint8_t* buffer, uint32_t size)
{
    rb->data = buffer;
    rb->size = size;
    rb->head = 0;  /* 写入位置初始化 */
    rb->tail = 0;  /* 读取位置初始化 */

    /* 非空信号量：初始为0，缓冲区有数据时释放 */
    rb->semNotEmpty = osSemaphoreNew(1, 0, NULL);

    /* 非满信号量：初始为1，缓冲区未满时可写入 */
    rb->semNotFull = osSemaphoreNew(1, 1, NULL);
}

/*============================================================================*
 *                      环形缓冲区写入
 *============================================================================*/

/**
 * @brief 向环形缓冲区写入数据
 * @param rb   环形缓冲区指针
 * @param data 要写入的数据指针
 * @param len  要写入的数据长度（字节）
 * @return 成功返回true，失败返回false
 *
 * @note 写入流程:
 * 1. 计算写入后的head位置
 * 2. 检查缓冲区是否已满（head回绕到tail）
 * 3. 处理数据跨越缓冲区末尾的情况（两段复制）
 * 4. 更新head位置
 * 5. 释放semNotEmpty信号量，通知消费者有数据
 */
bool RingBuffer_Write(RingBuffer_t* rb, const uint8_t* data, uint32_t len)
{
    /* 计算写入后的head位置 */
    uint32_t nextHead = (rb->head + len) % rb->size;

    /* 检查缓冲区是否已满 */
    /* 条件：写入后head会等于tail（表示重叠） */
    if (nextHead == rb->tail) {
        return false;  /* 缓冲区满，写入失败 */
    }

    /* 处理数据复制（考虑回绕情况） */
    if (nextHead > rb->head) {
        /* 情况1：不需要回绕，直接复制 */
        memcpy(&rb->data[rb->head], data, len);
    } else {
        /* 情况2：需要回绕，分两段复制 */
        uint32_t firstPart = rb->size - rb->head;  /* 第一段长度 */
        memcpy(&rb->data[rb->head], data, firstPart);
        memcpy(rb->data, &data[firstPart], len - firstPart);
    }

    /* 更新head位置 */
    rb->head = nextHead;

    /* 释放非空信号量，通知消费者可以读取 */
    osSemaphoreRelease(rb->semNotEmpty);

    return true;
}

/*============================================================================*
 *                      环形缓冲区读取
 *============================================================================*/

/**
 * @brief 从环形缓冲区读取数据
 * @param rb   环形缓冲区指针
 * @param data 数据输出缓冲区指针
 * @param len  要读取的数据长度（字节）
 * @return 成功返回true，失败返回false
 *
 * @note 读取流程:
 * 1. 检查缓冲区是否为空
 * 2. 计算可用数据量（不能超过请求长度）
 * 3. 处理数据跨越缓冲区末尾的情况
 * 4. 更新tail位置
 * 5. 释放semNotFull信号量，通知生产者可以写入
 */
bool RingBuffer_Read(RingBuffer_t* rb, uint8_t* data, uint32_t len)
{
    /* 检查缓冲区是否为空 */
    if (rb->head == rb->tail) {
        return false;
    }

    /* 计算可用数据量 */
    uint32_t available;
    if (rb->head >= rb->tail) {
        available = rb->head - rb->tail;
    } else {
        available = rb->size - rb->tail + rb->head;
    }

    /* 如果请求的长度超过可用数据量，只读取可用的部分 */
    if (len > available) {
        len = available;
    }

    /* 处理数据复制（考虑回绕情况） */
    if (rb->head > rb->tail) {
        /* 情况1：不需要回绕，直接复制 */
        memcpy(data, &rb->data[rb->tail], len);
    } else {
        /* 情况2：需要回绕，分两段复制 */
        uint32_t firstPart = rb->size - rb->tail;
        if (len <= firstPart) {
            memcpy(data, &rb->data[rb->tail], len);
        } else {
            memcpy(data, &rb->data[rb->tail], firstPart);
            memcpy(&data[firstPart], rb->data, len - firstPart);
        }
    }

    /* 更新tail位置（环形回绕） */
    rb->tail = (rb->tail + len) % rb->size;

    /* 释放非满信号量，通知生产者可以继续写入 */
    osSemaphoreRelease(rb->semNotFull);

    return true;
}

/*============================================================================*
 *                      环形缓冲区状态查询
 *============================================================================*/

/**
 * @brief 获取环形缓冲区可用数据长度
 * @param rb 环形缓冲区指针
 * @return 可读取的数据字节数
 * @note 考虑了环形缓冲区的回绕特性
 */
uint32_t RingBuffer_Available(RingBuffer_t* rb)
{
    if (rb->head >= rb->tail) {
        /* 情况1：head未回绕，直接计算差值 */
        return rb->head - rb->tail;
    } else {
        /* 情况2：head已回绕，计算实际数据长度 */
        return rb->size - rb->tail + rb->head;
    }
}

/**
 * @brief 获取环形缓冲区可用数据长度（别名）
 * @param rb 环形缓冲区指针
 * @return 可读取的数据字节数
 * @note 提供一个更直观的函数名
 */
uint32_t RingBuffer_GetAvailable(RingBuffer_t* rb)
{
    return RingBuffer_Available(rb);
}

/*============================================================================*
 *                      环形缓冲区数据预览
 *============================================================================*/

/**
 * @brief 预览环形缓冲区中的数据（不取出）
 * @param rb     环形缓冲区指针
 * @param offset 偏移量（从读取位置开始，0表示第一个数据）
 * @param data   数据输出变量指针
 * @return 成功返回true，失败返回false
 * @note 用于查看数据而不实际消费它们，常用于数据分析
 */
bool RingBuffer_Peek(RingBuffer_t* rb, uint32_t offset, uint8_t* data)
{
    /* 检查缓冲区是否为空 */
    if (rb->head == rb->tail) {
        return false;
    }

    /* 获取可用数据量 */
    uint32_t available = RingBuffer_Available(rb);

    /* 检查偏移量是否超出范围 */
    if (offset >= available) {
        return false;
    }

    /* 计算实际数据位置（考虑环形回绕） */
    uint32_t peekPos = (rb->tail + offset) % rb->size;

    /* 读取数据（不移动tail） */
    *data = rb->data[peekPos];

    return true;
}

/*============================================================================*
 *                      摄像头双缓冲操作函数
 *============================================================================*/

/**
 * @brief 切换摄像头双缓冲到另一个缓冲区
 * @param db 摄像头双缓冲指针
 * @note 当一帧数据采集完成后调用此函数切换缓冲区
 *
 * 切换流程:
 * 1. activeBuffer从0切换到1，或从1切换到0
 * 2. 重置frameReady标志为0
 * 3. DMA开始向新的activeBuffer写入
 * 4. USB任务从另一个缓冲区读取
 */
void CameraDoubleBuffer_Switch(CameraDoubleBuffer_t* db)
{
    if (db == NULL) return;

    /* 切换活跃缓冲区（0->1 或 1->0） */
    db->activeBuffer = (db->activeBuffer == 0) ? 1 : 0;

    /* 重置帧就绪标志 */
    db->frameReady = 0;
}

/**
 * @brief 获取摄像头双缓冲的写缓冲区指针
 * @param db 摄像头双缓冲指针
 * @return 当前应该写入的缓冲区指针
 * @note DMA中断或DMA轮询中应该使用此函数获取写缓冲区
 */
uint8_t* CameraDoubleBuffer_GetWriteBuffer(CameraDoubleBuffer_t* db)
{
    if (db == NULL) return NULL;

    /* 返回当前活跃缓冲区指针（用于DMA写入） */
    return db->buffer[db->activeBuffer];
}

/**
 * @brief 获取摄像头双缓冲的读缓冲区指针
 * @param db 摄像头双缓冲指针
 * @return 包含已接收数据的缓冲区指针
 * @note USB任务应该使用此函数获取可发送的数据
 */
uint8_t* CameraDoubleBuffer_GetReadBuffer(CameraDoubleBuffer_t* db)
{
    if (db == NULL) return NULL;

    /* 返回非活跃缓冲区指针（包含已接收的数据） */
    return db->buffer[(db->activeBuffer == 0) ? 1 : 0];
}

/**
 * @brief 标记摄像头双缓冲帧数据就绪
 * @param db 摄像头双缓冲指针
 * @note 当一帧完全接收后调用此函数
 *
 * 调用时机:
 * - DCMI帧中断中
 * - DMA传输完成回调中
 *
 * 后续操作:
 * - 设置frameReady标志
 * - 释放信号量通知USB任务可以读取
 */
void CameraDoubleBuffer_MarkReady(CameraDoubleBuffer_t* db)
{
    if (db == NULL) return;

    /* 设置帧就绪标志 */
    db->frameReady = 1;

    /* 释放信号量，唤醒等待中的USB任务 */
    osSemaphoreRelease(db->semaphore);
}

/*============================================================================*
 *                      缓冲区句柄获取函数
 *============================================================================*/

/**
 * @brief 获取摄像头双缓冲句柄
 * @return 指向cameraDoubleBuffer实例的指针
 * @note 供其他模块访问摄像头双缓冲
 */
CameraDoubleBuffer_t* CameraDoubleBuffer_GetHandle(void)
{
    return &cameraDoubleBuffer;
}

/**
 * @brief 获取音频双缓冲句柄
 * @return 指向audioDoubleBuffer实例的指针
 * @note 供其他模块访问音频双缓冲
 */
AudioDoubleBuffer_t* AudioDoubleBuffer_GetHandle(void)
{
    return &audioDoubleBuffer;
}
