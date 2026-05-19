/**
 ******************************************************************************
 * @file    usbd_descriptors.c
 * @brief   USB设备描述符数据结构实现
 *
 * 本文件定义了USB复合设备描述符的数据结构
 *
 * @note
 * - 包含设备描述符、配置描述符、字符串描述符
 * - 支持UVC+UAC+CDC复合设备配置
 * - 定义语言ID、厂商、产品和序列号字符串
 ******************************************************************************
 */

#include "usbd_descriptors.h"
#include "usbd_def.h"

/** @brief USB设备描述符 */
USBD_DeviceDesc_t USBD_DeviceDescriptor = {
    0x0200,                              /**< USB规格版本 2.00 */
    USB_DEVICE_CLASS_NOT_MATCH,           /**< 设备类（复合设备） */
    0x00,                                 /**< 设备子类 */
    0x00,                                 /**< 设备协议 */
    USBD_MAX_EP0_SIZE,                    /**< 端点0最大包大小 */
    USBD_VID,                             /**< 厂商ID */
    USBD_PID,                             /**< 产品ID */
    0x0200,                               /**< 设备版本 */
    0x01,                                 /**< 厂商字符串索引 */
    0x02,                                 /**< 产品字符串索引 */
    0x03,                                 /**< 序列号字符串索引 */
    0x01                                  /**< 配置数量 */
};

/** @brief USB配置描述符 */
USBD_ConfigDesc_t USBD_ConfigDescriptor = {
    0x01,                                 /**< 配置值 */
    0x01,                                 /**< 配置字符串索引 */
    0x80,                                 /**< 最大电流（mA） */
    0x40                                  /**< 配置属性 */
};

/** @brief USB语言ID描述符 */
static const uint8_t USBD_LangIDDesc[4] = {
    0x04,                                 /**< 描述符长度 */
    0x03,                                 /**< 字符串描述符类型 */
    0x09,                                 /**< 语言代码低字节（英语） */
    0x04                                  /**< 语言代码高字节（美国） */
};

static const uint8_t USBD_StrDesc[USBD_MAX_STR_DESC_SIZE] = {
    0x00,
    0x03,
    0x09,
    0x04
};

uint8_t* USBD_GetDeviceDescriptor(uint8_t speed)
{
    (void)speed;
    return (uint8_t*)&USBD_DeviceDescriptor;
}

uint8_t* USBD_GetLangIDStrDescriptor(uint8_t speed)
{
    (void)speed;
    return (uint8_t*)USBD_LangIDDesc;
}

uint8_t* USBD_GetManufacturerStrDescriptor(uint8_t speed)
{
    (void)speed;
    USBD_GetString((uint8_t*)USBD_MANUFACTURER_STRING, USBD_StrDesc, USBD_MAX_STR_DESC_SIZE);
    return USBD_StrDesc;
}

uint8_t* USBD_GetProductStrDescriptor(uint8_t speed)
{
    (void)speed;
    USBD_GetString((uint8_t*)USBD_PRODUCT_STRING, USBD_StrDesc, USBD_MAX_STR_DESC_SIZE);
    return USBD_StrDesc;
}

uint8_t* USBD_GetSerialStrDescriptor(uint8_t speed)
{
    (void)speed;
    USBD_GetString((uint8_t*)USBD_SERIALNUMBER_STRING, USBD_StrDesc, USBD_MAX_STR_DESC_SIZE);
    return USBD_StrDesc;
}

uint8_t* USBD_GetConfigurationStrDescriptor(uint8_t speed)
{
    (void)speed;
    USBD_GetString((uint8_t*)USBD_CONFIGURATION_STRING, USBD_StrDesc, USBD_MAX_STR_DESC_SIZE);
    return USBD_StrDesc;
}

uint8_t* USBD_GetInterfaceStrDescriptor(uint8_t speed)
{
    (void)speed;
    USBD_GetString((uint8_t*)USBD_INTERFACE_STRING, USBD_StrDesc, USBD_MAX_STR_DESC_SIZE);
    return USBD_StrDesc;
}

USBD_DescriptorsTypeDef USBD_CompDesc = {
    USBD_GetDeviceDescriptor,
    USBD_GetLangIDStrDescriptor,
    USBD_GetManufacturerStrDescriptor,
    USBD_GetProductStrDescriptor,
    USBD_GetSerialStrDescriptor,
    USBD_GetConfigurationStrDescriptor,
    USBD_GetInterfaceStrDescriptor
};
