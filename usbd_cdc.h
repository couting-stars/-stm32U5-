/**
 ******************************************************************************
 * @file    usbd_cdc.h
 * @brief   USB CDC（通信设备类）驱动头文件
 *
 * 本模块实现USB CDC虚拟串口功能：
 * - SETUP阶段处理（设置波特率、数据位等）
 * - 数据收发处理
 * - 回调函数注册
 ******************************************************************************
 */

#ifndef USBD_CDC_H
#define USBD_CDC_H

#include "usbd_conf.h"

/** @brief CDC数据输入端点地址 */
#define CDC_EP_IN                      0x83
/** @brief CDC数据输出端点地址 */
#define CDC_EP_OUT                     0x03
/** @brief CDC命令端点地址 */
#define CDC_EP_CMD                     0x84

/** @brief CDC输入端点最大数据包大小 */
#define CDC_EP_IN_SIZE                 256
/** @brief CDC输出端点最大数据包大小 */
#define CDC_EP_OUT_SIZE                256
/** @brief CDC命令端点最大数据包大小 */
#define CDC_EP_CMD_SIZE                16
/** @brief CDC命令端点间隔 */
#define CDC_EP_CMD_INTERVAL            255

/** @brief CDC命令包大小 */
#define CDC_CMD_PACKET_SIZE            16
/** @brief CDC数据包大小 */
#define CDC_DATA_PACKET_SIZE           256

/** @brief CDC行编码长度 */
#define CDC_LINE_CODING_LENGTH         0x07
/** @brief CDC默认波特率 */
#define CDC_DEFAULT_BAUD_RATE          115200

/** @brief CDC发送封装命令 */
#define CDC_SEND_ENCAPSULATED_COMMAND  0x00
/** @brief CDC获取封装响应 */
#define CDC_GET_ENCAPSULATED_RESPONSE   0x01
/** @brief CDC设置通信特性 */
#define CDC_SET_COMM_FEATURE           0x02
/** @brief CDC获取通信特性 */
#define CDC_GET_COMM_FEATURE           0x03
/** @brief CDC清除通信特性 */
#define CDC_CLEAR_COMM_FEATURE        0x04
/** @brief CDC设置行编码 */
#define CDC_SET_LINE_CODING           0x20
/** @brief CDC获取行编码 */
#define CDC_GET_LINE_CODING           0x21
/** @brief CDC设置控制线状态 */
#define CDC_SET_CONTROL_LINE_STATE    0x22
/** @brief CDC发送Break信号 */
#define CDC_SEND_BREAK                0x23

/** @brief CDC行编码默认波特率 */
#define CDC_LINE_CODING_DTERATE        115200
/** @brief CDC行编码默认字符格式（1停止位） */
#define CDC_LINE_CODING_CHARFORMAT     0x00
/** @brief CDC行编码默认校验类型（无校验） */
#define CDC_LINE_CODING_PARITYTYPE     0x00
/** @brief CDC行编码默认数据位（8位） */
#define CDC_LINE_CODING_DATABITS       0x08

/**
 * @brief CDC行编码结构体
 */
typedef struct {
    uint32_t dwDTERate;      /**< 波特率 */
    uint8_t bCharFormat;     /**< 字符格式（停止位） */
    uint8_t bParityType;     /**< 校验类型 */
    uint8_t bDataBits;       /**< 数据位 */
} __attribute__((packed)) CDC_LineCodingTypeDef;

/**
 * @brief CDC状态枚举
 */
typedef enum {
    CDC_STATE_UNINIT = 0,  /**< 未初始化 */
    CDC_STATE_INIT,        /**< 已初始化 */
    CDC_STATE_IDLE,        /**< 空闲 */
    CDC_STATE_BUSY,        /**< 忙 */
    CDC_STATE_ERROR        /**< 错误 */
} CDC_StateTypeDef;

/**
 * @brief CDC实例结构体
 */
typedef struct {
    CDC_StateTypeDef state;              /**< CDC状态 */
    CDC_LineCodingTypeDef line_coding;   /**< 行编码配置 */
    uint16_t control_line_state;         /**< 控制线状态 */
    uint8_t data_interface;              /**< 数据接口编号 */
    uint32_t tx_count;                   /**< 发送计数 */
    uint32_t rx_count;                   /**< 接收计数 */
    uint32_t error_count;                /**< 错误计数 */
} CDC_InstanceTypeDef;

/** @brief CDC USB设备句柄指针 */
extern USBD_HandleTypeDef* pdev_cdc;

/**
 * @brief 初始化CDC类
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_Init(USBD_HandleTypeDef* pdev);

/**
 * @brief 反初始化CDC类
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_DeInit(USBD_HandleTypeDef* pdev);

/**
 * @brief 处理CDC SETUP请求
 * @param pdev USB设备句柄指针
 * @param req SETUP请求指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);

/**
 * @brief 处理CDC数据IN阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 处理CDC数据OUT阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief CDC端点0接收就绪处理
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_EP0_RxReady(USBD_HandleTypeDef* pdev);

/**
 * @brief 获取当前CDC接口
 * @return 接口编号
 */
uint8_t USBD_CDC_GetInterface(void);

/**
 * @brief 设置CDC接口
 * @param pdev USB设备句柄指针
 * @param interface 接口编号
 */
void USBD_CDC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface);

/**
 * @brief 通过CDC发送数据
 * @param data 数据指针
 * @param length 数据长度
 * @return HAL状态码
 */
HAL_StatusTypeDef CDC_Transmit_FS(uint8_t* data, uint16_t length);

/**
 * @brief 从CDC接收数据
 * @param data 数据输出指针
 * @param length 最大接收长度
 * @return 实际接收长度
 */
uint32_t CDC_Receive_Data(uint8_t* data, uint32_t length);

/**
 * @brief 获取CDC可用数据量
 * @return 可用数据字节数
 */
uint32_t CDC_Available_Data(void);

/**
 * @brief 查看CDC接收数据（不删除）
 * @param data 数据输出指针
 * @param length 查看长度
 * @return 实际查看长度
 */
uint32_t CDC_Receive_Peek(uint8_t* data, uint32_t length);

/**
 * @brief 获取CDC状态
 * @return CDC状态
 */
CDC_StateTypeDef CDC_GetState(void);

/**
 * @brief 获取CDC行编码
 * @param line_coding 行编码输出指针
 */
void CDC_GetLineCoding(CDC_LineCodingTypeDef* line_coding);

/**
 * @brief 设置CDC行编码
 * @param line_coding 行编码指针
 */
void CDC_SetLineCoding(CDC_LineCodingTypeDef* line_coding);

/**
 * @brief 设置CDC发送完成回调
 * @param callback 回调函数指针
 */
void CDC_SetTxCallback(void (*callback)(uint8_t* data, uint32_t length));

/**
 * @brief 设置CDC接收回调
 * @param callback 回调函数指针
 */
void CDC_SetRxCallback(void (*callback)(uint8_t* data, uint32_t length));

/**
 * @brief 获取CDC发送计数
 * @return 发送字节数
 */
uint32_t CDC_GetTxCount(void);

/**
 * @brief 获取CDC接收计数
 * @return 接收字节数
 */
uint32_t CDC_GetRxCount(void);

/**
 * @brief 获取CDC错误计数
 * @return 错误次数
 */
uint32_t CDC_GetErrorCount(void);

/**
 * @brief 处理CDC接收数据
 * @param data 数据指针
 * @param length 数据长度
 */
void CDC_ProcessReceivedData(uint8_t* data, uint32_t length);

#endif
