/**
 ******************************************************************************
 * @file    usbd_descriptors.h
 * @brief   USB 描述符定义头文件
 *
 * 本文件定义了USB复合设备的所有描述符：
 * - 设备描述符
 * - 配置描述符
 * - 接口描述符
 * - 端点描述符
 * - 字符串描述符
 *
 * 复合设备包含:
 * - UVC (视频设备类): 摄像头
 * - UAC (音频设备类): 麦克风
 * - CDC (通信设备类): 虚拟串口
 ******************************************************************************
 */

#ifndef USBD_DESCRIPTORS_H
#define USBD_DESCRIPTORS_H

#include "usbd_def.h"

/** @brief USB设备类不匹配返回值 */
#define USB_DEVICE_CLASS_NOT_MATCH           0xFF

/*============================================================================*
 *                          接口索引定义
 *============================================================================*/

/** @brief UVC视频流接口索引 */
#define UVC_VS_INTERFACE_INDEX               0x00

/** @brief UAC麦克风接口索引 */
#define UAC_MIC_INTERFACE_INDEX             0x01

/** @brief CDC通信接口索引 */
#define CDC_COMM_INTERFACE_INDEX            0x02

/** @brief CDC数据接口索引 */
#define CDC_DATA_INTERFACE_INDEX            0x03

/*============================================================================*
 *                          端点地址定义
 *============================================================================*/

/** @brief UVC视频输入端点地址 */
#define UVC_VS_ENDPOINT_IN                  0x81

/** @brief UAC麦克风输入端点地址 */
#define UAC_MIC_ENDPOINT_IN                  0x82

/** @brief CDC命令输入端点地址 */
#define CDC_CMD_ENDPOINT_IN                  0x83

/** @brief CDC数据输入端点地址 */
#define CDC_DATA_ENDPOINT_IN                 0x84

/** @brief CDC数据输出端点地址 */
#define CDC_DATA_ENDPOINT_OUT                0x04

/*============================================================================*
 *                          端点最大包大小
 *============================================================================*/

/** @brief UVC端点最大包大小 (512字节) */
#define UVC_MAX_PACKET_SIZE                 512

/** @brief UAC端点最大包大小 (192字节) */
#define UAC_MAX_PACKET_SIZE                 192

/** @brief CDC数据端点最大包大小 (64字节) */
#define CDC_DATA_MAX_PACKET_SIZE            64

/*============================================================================*
 *                          UVC视频格式和帧
 *============================================================================*/

/** @brief UVC视频格式: MJPEG */
#define UVC_VIDEO_FORMAT_MJPEG              0x05

/** @brief UVC视频帧: 640x480 */
#define UVC_VIDEO_FRAME_640x480            0x01

/** @brief UVC视频帧率: 30fps (0x1E = 30) */
#define UVC_VIDEO_FRAME_RATE_30FPS         0x1E

/*============================================================================*
 *                          USB设备ID和字符串
 *============================================================================*/

/** @brief USB厂商ID (VID): 0x1209 (开源项目) */
#define USBD_VID                            0x1209

/** @brief USB产品ID (PID): 0xU5GL (STM32U5 Smart Glass) */
#define USBD_PID                            0xU5GL

/** @brief USB语言ID: 0x0409 (英语(美国)) */
#define USBD_LANGID_STRING                  0x0409

/** @brief USB厂商字符串 */
#define USBD_MANUFACTURER_STRING            "SmartGlass"

/** @brief USB产品字符串 */
#define USBD_PRODUCT_STRING                 "STM32U5 Smart Glass"

/** @brief USB序列号字符串 */
#define USBD_SERIALNUMBER_STRING            "00000000001A"

/** @brief USB配置字符串 */
#define USBD_CONFIGURATION_STRING           "Composite Config"

/** @brief USB接口字符串 */
#define USBD_INTERFACE_STRING               "Composite Interface"

/*============================================================================*
 *                          描述符结构体
 *============================================================================*/

/**
 * @brief USB配置描述符结构体
 */
typedef struct {
    uint8_t ConfigurationValue;    /**< 配置值 */
    uint8_t ConfigurationIndex;    /**< 配置字符串索引 */
    uint8_t MaxPower;              /**< 最大功耗 (2mA单位) */
    uint8_t bmAttributes;          /**< 配置属性 */
} USBD_ConfigDesc_t;

/**
 * @brief USB设备描述符结构体
 */
typedef struct {
    uint8_t bcdUSB;                /**< USB规范版本 (BCD) */
    uint8_t bDeviceClass;          /**< 设备类 */
    uint8_t bDeviceSubClass;       /**< 设备子类 */
    uint8_t bDeviceProtocol;       /**< 设备协议 */
    uint8_t bMaxPacketSize;        /**< 端点0最大包大小 */
    uint16_t idVendor;             /**< 厂商ID */
    uint16_t idProduct;            /**< 产品ID */
    uint16_t bcdDevice;            /**< 设备版本 (BCD) */
    uint8_t iManufacturer;         /**< 厂商字符串索引 */
    uint8_t iProduct;              /**< 产品字符串索引 */
    uint8_t iSerialNumber;         /**< 序列号字符串索引 */
    uint8_t bNumConfigurations;    /**< 配置数量 */
} USBD_DeviceDesc_t;

/*============================================================================*
 *                          外部变量声明
 *============================================================================*/

/** @brief USB设备描述符实例 */
extern USBD_DeviceDesc_t USBD_DeviceDescriptor;

/** @brief USB配置描述符实例 */
extern USBD_ConfigDesc_t USBD_ConfigDescriptor;

/** @brief USB复合设备描述符实例 */
extern USBD_DescriptorsTypeDef USBD_CompDesc;

/*============================================================================*
 *                          描述符获取函数声明
 *============================================================================*/

/**
 * @brief 获取设备描述符
 * @param speed USB速度
 * @return 设备描述符指针
 */
uint8_t* USBD_GetDeviceDescriptor(uint8_t speed);

/**
 * @brief 获取语言ID字符串描述符
 * @param speed USB速度
 * @return 语言ID字符串描述符指针
 */
uint8_t* USBD_GetLangIDStrDescriptor(uint8_t speed);

/**
 * @brief 获取厂商字符串描述符
 * @param speed USB速度
 * @return 厂商字符串描述符指针
 */
uint8_t* USBD_GetManufacturerStrDescriptor(uint8_t speed);

/**
 * @brief 获取产品字符串描述符
 * @param speed USB速度
 * @return 产品字符串描述符指针
 */
uint8_t* USBD_GetProductStrDescriptor(uint8_t speed);

/**
 * @brief 获取序列号字符串描述符
 * @param speed USB速度
 * @return 序列号字符串描述符指针
 */
uint8_t* USBD_GetSerialStrDescriptor(uint8_t speed);

/**
 * @brief 获取配置字符串描述符
 * @param speed USB速度
 * @return 配置字符串描述符指针
 */
uint8_t* USBD_GetConfigurationStrDescriptor(uint8_t speed);

/**
 * @brief 获取接口字符串描述符
 * @param speed USB速度
 * @return 接口字符串描述符指针
 */
uint8_t* USBD_GetInterfaceStrDescriptor(uint8_t speed);

#endif
