/**
 ******************************************************************************
 * @file    usbd_conf.h
 * @brief   USB复合设备配置头文件
 *
 * 本模块定义USB复合设备配置：
 * - 设备VID/PID和字符串描述符
 * - 端点配置（UVC、UAC、CDC）
 * - USB描述符结构
 * - 设备状态管理
 * - USB底层驱动接口
 ******************************************************************************
 */

#ifndef USBD_CONF_H
#define USBD_CONF_H

#include "main.h"

/** @brief USB厂商ID */
#define USBD_VID                      0x1209
/** @brief USB产品ID */
#define USBD_LID                      0x0001

/** @brief 产品字符串描述符 */
#define USBD_PRODUCT_STRING           "Smart Glasses U5"
/** @brief 制造商字符串描述符 */
#define USBD_MANUFACTURER_STRING      "SmartGlasses"
/** @brief 序列号字符串描述符 */
#define USBD_SERIALNUMBER_STRING      "SG-U5-2024-001"
/** @brief 配置字符串描述符 */
#define USBD_CONFIGURATION_STRING     "Composite Config"
/** @brief 接口字符串描述符 */
#define USBD_INTERFACE_STRING         "SmartGlasses Interface"

/** @brief 端点0最大数据包大小 */
#define USB_MAX_EP0_PACKET_SIZE       64
/** @brief 最大数据包大小 */
#define USB_MAX_PACKET_SIZE           512

/** @brief UVC视频输入端点地址 */
#define UVC_EP_IN                     0x81
/** @brief UVC端点最大数据包大小 */
#define UVC_EP_IN_SIZE                512
/** @brief UVC端点间隔（1ms） */
#define UVC_EP_IN_INTERVAL            1

/** @brief UAC音频输入端点地址 */
#define UAC_EP_IN                     0x82
/** @brief UAC端点最大数据包大小 */
#define UAC_EP_IN_SIZE                256
/** @brief UAC端点间隔（1ms） */
#define UAC_EP_IN_INTERVAL            1

/** @brief CDC数据输入端点地址 */
#define CDC_EP_IN                     0x83
/** @brief CDC数据输出端点地址 */
#define CDC_EP_OUT                    0x03
/** @brief CDC命令端点地址 */
#define CDC_EP_CMD                    0x84
/** @brief CDC输入端点大小 */
#define CDC_EP_IN_SIZE                256
/** @brief CDC输出端点大小 */
#define CDC_EP_OUT_SIZE               256
/** @brief CDC命令端点大小 */
#define CDC_EP_CMD_SIZE               16
/** @brief CDC命令端点间隔 */
#define CDC_EP_CMD_INTERVAL           255

/** @brief 配置描述符总大小 */
#define USBD_CONFIG_DESC_SIZE         123
/** @brief IAD（接口关联描述符）大小 */
#define USBD_IAD_DESC_SIZE            34

/** @brief 视频设备类 */
#define DEVICE_CLASS_VIDEO             0x0E
/** @brief 视频设备子类 */
#define DEVICE_SUBCLASS_VIDEO          0x02
/** @brief 视频设备协议 */
#define DEVICE_PROTOCOL_VIDEO          0x00

/** @brief 视频接口类 */
#define VIDEO_INTERFACE_CLASS          0x0E
/** @brief 视频接口子类 */
#define VIDEO_INTERFACE_SUBCLASS       0x02
/** @brief 视频接口协议 */
#define VIDEO_INTERFACE_PROTOCOL       0x00

/** @brief 音频接口类 */
#define AUDIO_INTERFACE_CLASS         0x01
/** @brief 音频接口子类 */
#define AUDIO_INTERFACE_SUBCLASS      0x02
/** @brief 音频接口协议 */
#define AUDIO_INTERFACE_PROTOCOL       0x00

/** @brief CDC接口类 */
#define CDC_INTERFACE_CLASS           0x02
/** @brief CDC接口子类 */
#define CDC_INTERFACE_SUBCLASS       0x02
/** @brief CDC接口协议 */
#define CDC_INTERFACE_PROTOCOL        0x01

/** @brief 设备限定描述符大小 */
#define DEVICE_QUALIFIER_DESC_SIZE    10
/** @brief 其他速度配置描述符大小 */
#define OTHER_SPEED_CONFIG_DESC_SIZE  9

/**
 * @brief USB设备描述符结构
 */
typedef struct {
    uint8_t bLength;              /**< 描述符长度 */
    uint8_t bDescriptorType;      /**< 描述符类型 */
    uint16_t bcdUSB;              /**< USB规范版本（BCD码） */
    uint8_t bDeviceClass;         /**< 设备类 */
    uint8_t bDeviceSubClass;      /**< 设备子类 */
    uint8_t bDeviceProtocol;      /**< 设备协议 */
    uint8_t bMaxPacketSize0;      /**< 端点0最大数据包大小 */
    uint16_t idVendor;            /**< 厂商ID */
    uint16_t idProduct;           /**< 产品ID */
    uint16_t bcdDevice;           /**< 设备版本（BCD码） */
    uint8_t iManufacturer;        /**< 制造商字符串索引 */
    uint8_t iProduct;             /**< 产品字符串索引 */
    uint8_t iSerialNumber;        /**< 序列号字符串索引 */
    uint8_t bNumConfigurations;   /**< 配置描述符数量 */
} USBD_DeviceDescTypeDef;

/**
 * @brief USB配置描述符结构
 */
typedef struct {
    uint8_t bLength;              /**< 描述符长度 */
    uint8_t bDescriptorType;      /**< 描述符类型 */
    uint16_t wTotalLength;        /**< 配置描述符总长度 */
    uint8_t bNumInterfaces;       /**< 接口数量 */
    uint8_t bConfigurationValue;  /**< 配置值 */
    uint8_t iConfiguration;       /**< 配置字符串索引 */
    uint8_t bmAttributes;         /**< 配置属性 */
    uint8_t bMaxPower;            /**< 最大功耗（2mA单位） */
} USBD_ConfigDescTypeDef;

/**
 * @brief USB接口描述符结构
 */
typedef struct {
    uint8_t bLength;              /**< 描述符长度 */
    uint8_t bDescriptorType;      /**< 描述符类型 */
    uint8_t bInterfaceNumber;     /**< 接口编号 */
    uint8_t bAlternateSetting;    /**< 备用设置 */
    uint8_t bNumEndpoints;        /**< 端点数量 */
    uint8_t bInterfaceClass;      /**< 接口类 */
    uint8_t bInterfaceSubClass;   /**< 接口子类 */
    uint8_t bInterfaceProtocol;   /**< 接口协议 */
    uint8_t iInterface;           /**< 接口字符串索引 */
} USBD_InterfaceDescTypeDef;

/**
 * @brief USB端点描述符结构
 */
typedef struct {
    uint8_t bLength;              /**< 描述符长度 */
    uint8_t bDescriptorType;      /**< 描述符类型 */
    uint8_t bEndpointAddress;     /**< 端点地址 */
    uint8_t bmAttributes;         /**< 端点属性 */
    uint16_t wMaxPacketSize;      /**< 最大数据包大小 */
    uint8_t bInterval;            /**< 端点间隔 */
} USBD_EPDdescTypeDef;

/**
 * @brief USB设备句柄结构
 */
typedef struct _USBD_HandleTypeDef {
    uint8_t id;                        /**< 设备ID */
    USBD_DeviceDescTypeDef* deviceDesc;/**< 设备描述符指针 */
    uint8_t* configDesc;               /**< 配置描述符指针 */
    uint8_t* stringDesc;               /**< 字符串描述符指针 */
    void* classDesc;                   /**< 类描述符指针 */
    void* userData;                    /**< 用户数据指针 */
    uint8_t state;                     /**< 设备状态 */
    uint8_t isRemoteWakeup;            /**< 远程唤醒标志 */
    uint8_t speed;                     /**< 总线速度 */
} USBD_HandleTypeDef;

/**
 * @brief USB设备状态枚举
 */
typedef enum {
    USBD_STATE_UNCONNECTED = 0,   /**< 未连接 */
    USBD_STATE_CONNECTED,         /**< 已连接 */
    USBD_STATEConfigured,         /**< 已配置 */
    USBD_STATE_SUSPENDED          /**< 已挂起 */
} USBD_StateTypeDef;

/**
 * @brief USB状态码枚举
 */
typedef enum {
    USBD_OK = 0,                  /**< 成功 */
    USBD_FAIL,                    /**< 失败 */
    USBD_BUSY,                    /**< 忙 */
    USBD_INVALID_PARAMETER        /**< 参数无效 */
} USBD_StatusTypeDef;

/**
 * @brief UVC状态枚举
 */
typedef enum {
    UVC_STATE_IDLE = 0,           /**< 空闲 */
    UVC_STATE_STREAMING,          /**< 流传输中 */
    UVC_STATE_PAUSED,             /**< 已暂停 */
    UVC_STATE_ERROR               /**< 错误 */
} UVC_State_t;

/**
 * @brief UAC状态枚举
 */
typedef enum {
    UAC_STATE_IDLE = 0,           /**< 空闲 */
    UAC_STATE_STREAMING,          /**< 流传输中 */
    UAC_STATE_PAUSED              /**< 已暂停 */
} UAC_State_t;

/**
 * @brief CDC状态枚举
 */
typedef enum {
    CDC_STATE_IDLE = 0,           /**< 空闲 */
    CDC_STATE_BUSY,               /**< 忙 */
    CDC_STATE_ERROR               /**< 错误 */
} CDC_State_t;

/**
 * @brief UVC数据包结构
 */
typedef struct {
    uint8_t packet_type;          /**< 包类型 */
    uint8_t payload_type;         /**< 载荷类型 */
    uint16_t timestamp;           /**< 时间戳 */
    uint32_t frame_id;            /**< 帧ID */
    uint8_t data[512];            /**< 数据缓冲区 */
    uint32_t data_len;            /**< 数据长度 */
    uint8_t end_of_frame;         /**< 帧结束标志 */
} UVC_Packet_t;

/**
 * @brief UAC音频样本结构（立体声道）
 */
typedef struct {
    int16_t left_channel;         /**< 左声道 */
    int16_t right_channel;        /**< 右声道 */
} UAC_Sample_t;

/**
 * @brief CDC命令结构
 */
typedef struct {
    uint8_t cmd_code;             /**< 命令码 */
    uint8_t cmd_len;              /**< 命令长度 */
    uint8_t cmd_data[8];          /**< 命令数据 */
} CDC_Cmd_t;

/**
 * @brief CDC数据结构
 */
typedef struct {
    uint8_t data[256];            /**< 数据缓冲区 */
    uint32_t data_len;            /**< 数据长度 */
    uint32_t tx_count;            /**< 发送计数 */
    uint32_t rx_count;            /**< 接收计数 */
} CDC_Data_t;

/**
 * @brief USB复合设备状态结构
 */
typedef struct {
    UVC_State_t uvc_state;        /**< UVC状态 */
    UAC_State_t uac_state;        /**< UAC状态 */
    CDC_State_t cdc_state;        /**< CDC状态 */
    uint32_t uvc_frame_count;     /**< UVC帧计数 */
    uint32_t uac_sample_count;    /**< UAC样本计数 */
    uint32_t cdc_tx_count;        /**< CDC发送计数 */
    uint32_t cdc_rx_count;        /**< CDC接收计数 */
} USB_Composite_State_t;

/** @brief USB设备句柄（全局） */
extern USBD_HandleTypeDef hUsbDeviceFS;

/**
 * @brief 初始化USB设备
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_Init(USBD_HandleTypeDef* pdev);

/**
 * @brief 反初始化USB设备
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_DeInit(USBD_HandleTypeDef* pdev);

/**
 * @brief 处理SETUP阶段
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_SetupStage(USBD_HandleTypeDef* pdev);

/**
 * @brief 处理DATA OUT阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_DataOutStage(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 处理DATA IN阶段
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_DataInStage(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 处理错误
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_ErrorHandle(USBD_HandleTypeDef* pdev, uint8_t epnum);

/**
 * @brief 打开端点
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param ep_type 端点类型
 * @param ep_mps 端点最大数据包大小
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_EP_Open(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                uint8_t ep_type, uint16_t ep_mps);

/**
 * @brief 关闭端点
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_EP_Close(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 端点接收数据
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 数据缓冲区指针
 * @param buf_len 缓冲区长度
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_EP_Receive(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                    uint8_t* pbuf, uint32_t buf_len);

/**
 * @brief 端点发送数据
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 数据缓冲区指针
 * @param buf_len 数据长度
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_EP_Transmit(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                     uint8_t* pbuf, uint32_t buf_len);

/**
 * @brief 获取端点已接收数据长度
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return 数据长度
 */
uint16_t USBD_EP_GetRxCount(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 刷新端点FIFO
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_EP_Flush(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 设置端点STALL
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_EP_SetStall(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 清除端点STALL
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_EP_ClrStall(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 检查端点是否STALL
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return 1-STALL，0-正常
 */
uint8_t USBD_EP_IsStall(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 底层初始化USB
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_Init(USBD_HandleTypeDef* pdev);

/**
 * @brief 底层反初始化USB
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_DeInit(USBD_HandleTypeDef* pdev);

/**
 * @brief 底层启动USB
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_Start(USBD_HandleTypeDef* pdev);

/**
 * @brief 底层停止USB
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_Stop(USBD_HandleTypeDef* pdev);

/**
 * @brief 底层打开端点
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param ep_type 端点类型
 * @param ep_mps 端点最大数据包大小
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_OpenEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                   uint8_t ep_type, uint16_t ep_mps);

/**
 * @brief 底层关闭端点
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_CloseEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 底层接收数据
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 数据缓冲区指针
 * @param buf_len 缓冲区长度
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_Receive(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                    uint8_t* pbuf, uint32_t buf_len);

/**
 * @brief 底层发送数据
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 数据缓冲区指针
 * @param buf_len 数据长度
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_LL_Transmit(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                     uint8_t* pbuf, uint32_t buf_len);

/**
 * @brief 底层获取接收数据大小
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @return 数据大小
 */
uint16_t USBD_LL_GetRxDataSize(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

/**
 * @brief 底层设置发送缓冲区
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 缓冲区指针
 */
void USBD_LL_SetTxBuffer(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf);

/**
 * @brief 底层设置接收缓冲区
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 缓冲区指针
 */
void USBD_LL_SetRxBuffer(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf);

/**
 * @brief 底层准备接收
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 数据缓冲区指针
 * @param buf_len 缓冲区长度
 */
void USBD_LL_PrepareReceive(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                             uint8_t* pbuf, uint32_t buf_len);

/**
 * @brief 底层发送数据包
 * @param pdev USB设备句柄指针
 * @param ep_addr 端点地址
 * @param pbuf 数据缓冲区指针
 * @param buf_len 数据长度
 */
void USBD_LL_TransmitPacket(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                              uint8_t* pbuf, uint32_t buf_len);

/**
 * @brief 底层延时
 * @param delay 延时毫秒数
 */
void USBD_LL_Delay(uint32_t delay);

/**
 * @brief 底层获取系统滴答
 * @return 滴答计数
 */
uint32_t USBD_LL_GetTick(void);

#endif
