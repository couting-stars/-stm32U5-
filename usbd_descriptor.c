/**
 ******************************************************************************
 * @file    usbd_descriptor.c
 * @brief   USB设备描述符定义
 *
 * 本文件定义了USB复合设备的所有描述符
 *
 * @note
 * - 包含设备描述符、配置描述符、字符串描述符
 * - 定义UVC、UAC、CDC接口编号
 * - 配置USB复合设备的端点和接口
 ******************************************************************************
 */

#include "usbd_descriptor.h"
#include "usbd_conf.h"

/*============================================================================*
 *                              USB设备标识定义
 *============================================================================*/

/** @brief USB厂商ID */
#define USBD_VID                        0x1209

/** @brief USB产品ID */
#define USBD_LID                        0x0001

/** @brief USB产品名称字符串 */
#define USBD_PRODUCT_STRING_FS          "Smart Glasses U5"

/** @brief USB厂商名称字符串 */
#define USBD_MANUFACTURER_STRING_FS     "SmartGlasses"

/** @brief USB序列号字符串 */
#define USBD_SERIALNUMBER_STRING_FS     "SG-U5-2024-001"

/** @brief USB配置名称字符串 */
#define USBD_CONFIGURATION_STRING_FS    "Composite Config"

/*============================================================================*
 *                              USB接口编号定义
 *============================================================================*/

/** @brief UVC视频控制接口编号 */
#define UVC_VIDEO_INTERFACE            0

/** @brief UVC视频流接口编号 */
#define UVC_STREAMING_INTERFACE         1

/** @brief UAC音频控制接口编号 */
#define UAC_AUDIO_CONTROL_INTERFACE     2

/** @brief UAC音频流接口编号 */
#define UAC_AUDIO_STREAMING_INTERFACE   3

/** @brief CDC通信接口编号 */
#define CDC_COM_INTERFACE               4

/** @brief CDC数据接口编号 */
#define CDC_DATA_INTERFACE              5

uint8_t USBD_DeviceDesc[USB_LEN_DEV_DESC] = {
    0x12,
    0x01,
    LOBYTE(0x0200),
    HIBYTE(0x0200),
    0x00,
    0x00,
    0x00,
    0x40,
    LOBYTE(USBD_VID),
    HIBYTE(USBD_VID),
    LOBYTE(USBD_LID),
    HIBYTE(USBD_LID),
    0x00,
    0x02,
    0x00,
    0x01
};

uint8_t USBD_LangIDDesc[USB_LEN_LANGID_STR_DESC] = {
    USB_LEN_LANGID_STR_DESC,
    0x03,
    LOBYTE(0x0409),
    HIBYTE(0x0409)
};

uint8_t USBD_SerialStrDesc[USBD_MAX_STR_DESC_SIZ] = {
    0x14,
    0x03,
    '0', 0x00, '1', 0x00, '2', 0x00, '3', 0x00,
    '4', 0x00, '5', 0x00, '6', 0x00, '7', 0x00,
    '8', 0x00
};

uint8_t USBD_MfgStrDesc[USBD_MAX_STR_DESC_SIZ] = {
    0x24,
    0x03,
    'S', 0x00, 'm', 0x00, 'a', 0x00, 'r', 0x00,
    't', 0x00, 'G', 0x00, 'l', 0x00, 'a', 0x00,
    's', 0x00, 's', 0x00, 'e', 0x00, 's', 0x00
};

uint8_t USBD_ProductStrDesc[USBD_MAX_STR_DESC_SIZ] = {
    0x2A,
    0x03,
    'S', 0x00, 'm', 0x00, 'a', 0x00, 'r', 0x00,
    't', 0x00, ' ', 0x00, 'G', 0x00, 'l', 0x00,
    'a', 0x00, 's', 0x00, 's', 0x00, 'e', 0x00,
    's', 0x00, ' ', 0x00, 'U', 0x00, '5', 0x00
};

uint8_t USBD_ConfigStrDesc[USBD_MAX_STR_DESC_SIZ] = {
    0x1E,
    0x03,
    'C', 0x00, 'o', 0x00, 'm', 0x00, 'p', 0x00,
    'o', 0x00, 's', 0x00, 'i', 0x00, 't', 0x00,
    'e', 0x00, ' ', 0x00, 'C', 0x00, 'o', 0x00,
    'n', 0x00, 'f', 0x00, 'i', 0x00, 'g', 0x00
};

uint8_t USBD_InterfaceStrDesc[USBD_MAX_STR_DESC_SIZ] = {
    0x0A,
    0x03,
    'C', 0x00, 'o', 0x00, 'm', 0x00, 'p', 0x00,
    'o', 0x00, 's', 0x00, 'i', 0x00, 't', 0x00,
    'e', 0x00
};

uint8_t USBD_DeviceQualifierDesc[DEVICE_QUALIFIER_DESC_SIZE] = {
    0x0A,
    0x06,
    0x00,
    0x02,
    0x00,
    0x00,
    0x00,
    0x40,
    0x01,
    0x00
};

#define UVC_VC_DESCRIPTOR_TYPE       0x24
#define UVC_VS_INPUT_HEADER_TYPE     0x24
#define UVC_VS_FORMAT_MJPEG_TYPE    0x06
#define UVC_VS_FRAME_MJPEG_TYPE     0x07
#define UVC_VS_STILL_IMAGE_TYPE      0x03

#define UAC_AC_DESCRIPTOR_TYPE       0x24
#define UAC_AS_DESCRIPTOR_TYPE      0x24

uint8_t USBD_Config_FS_Desc[USBD_CONFIG_DESC_SIZE] = {
    0x09,
    0x02,
    0xB7, 0x00,
    0x03,
    0x01,
    0x00,
    0xA0,
    0x32,

    0x09,
    0x04,
    UVC_VIDEO_INTERFACE,
    0x00,
    0x01,
    0x0E,
    0x01,
    0x00,
    0x00,

    0x0D,
    0x24,
    0x01,
    0x10,
    0x01,
    0x47,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x01,

    0x06,
    0x24,
    0x02,
    0x01,
    0x01,
    0x00,

    0x09,
    0x24,
    0x03,
    0x02,
    0x01,
    0x01,
    0x00,
    0x02,
    0x00,

    0x09,
    0x24,
    0x03,
    0x02,
    0x02,
    0x02,
    0x00,
    0x01,
    0x01,

    0x0D,
    0x24,
    0x06,
    0x01,
    0x01,
    0x01,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,

    0x09,
    0x24,
    0x03,
    0x02,
    0x03,
    0x02,
    0x00,
    0x01,
    0x03,

    0x09,
    0x05,
    0x81,
    0x05,
    0x00,
    0x02,
    0x00,
    0x01,
    0x00,

    0x09,
    0x04,
    UVC_STREAMING_INTERFACE,
    0x00,
    0x00,
    0x0E,
    0x02,
    0x00,
    0x00,

    0x09,
    0x24,
    0x01,
    0x01,
    0x01,
    0x01,
    0x00,
    0x00,
    0x00,

    0x06,
    0x24,
    0x06,
    0x01,
    0x01,
    0x01,

    0x0B,
    0x24,
    0x02,
    0x01,
    0x03,
    0x01,
    0x01,
    0x00,
    0x00,
    0x00,
    0x00,

    0x1E,
    0x24,
    0x07,
    0x01,
    0x04,
    0x00,
    0x80,
    0x96,
    0x00,
    0x00,
    0x80,
    0x96,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x01,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,

    0x09,
    0x05,
    0x81,
    0x05,
    0x00,
    0x02,
    0x01,
    0x00,
    0x00,

    0x09,
    0x04,
    UAC_AUDIO_CONTROL_INTERFACE,
    0x00,
    0x00,
    0x01,
    0x01,
    0x00,
    0x00,

    0x09,
    0x24,
    0x01,
    0x00,
    0x01,
    0x09,
    0x00,
    0x01,
    0x09,

    0x09,
    0x24,
    0x02,
    0x01,
    0x01,
    0x01,
    0x00,
    0x00,
    0x00,

    0x09,
    0x24,
    0x03,
    0x02,
    0x01,
    0x01,
    0x00,
    0x01,
    0x01,

    0x09,
    0x04,
    UAC_AUDIO_STREAMING_INTERFACE,
    0x00,
    0x02,
    0x01,
    0x02,
    0x00,
    0x00,

    0x07,
    0x24,
    0x01,
    0x03,
    0x01,
    0x01,
    0x00,

    0x0F,
    0x24,
    0x02,
    0x01,
    0x01,
    0x02,
    0x00,
    0x00,
    0x02,
    0x00,
    0x16,
    0x00,
    0x80,
    0xBB,
    0x00,

    0x09,
    0x05,
    0x82,
    0x09,
    0xC0,
    0x00,
    0x01,
    0x00,
    0x00,

    0x09,
    0x04,
    CDC_COM_INTERFACE,
    0x00,
    0x01,
    0x02,
    0x02,
    0x01,
    0x00,

    0x05,
    0x24,
    0x06,
    0x00,
    0x01,

    0x05,
    0x24,
    0x01,
    0x03,
    0x01,

    0x04,
    0x24,
    0x02,
    0x06,

    0x05,
    0x24,
    0x06,
    0x00,
    0x01,

    0x07,
    0x24,
    0x0B,
    0x03,
    0x01,
    0x02,
    0x00,

    0x08,
    0x24,
    0x0F,
    0x03,
    0x00,
    0x01,
    0x00,
    0x00,

    0x05,
    0x24,
    0x10,
    0x01,

    0x06,
    0x24,
    0x11,
    0x01,
    0x03,
    0x00,

    0x06,
    0x24,
    0x12,
    0x01,
    0x01,
    0x00,

    0x07,
    0x05,
    CDC_CMD_ENDPOINT,
    0x03,
    0x10,
    0x00,
    0xFF,

    0x09,
    0x04,
    CDC_DATA_INTERFACE,
    0x00,
    0x00,
    0x0A,
    0x00,
    0x00,
    0x00,

    0x07,
    0x05,
    CDC_OUT_EP,
    0x02,
    0x00,
    0x02,
    0x00,

    0x07,
    0x05,
    CDC_IN_EP,
    0x02,
    0x00,
    0x02,
    0x00,
};

void USBD_GetDescriptor(uint8_t speed, uint8_t index, uint8_t** pbuf, uint16_t* length)
{
    switch (index)
    {
        case USBD_IDX_MFC_STR:
            USBD_Get_StringDescriptor(USBD_IDX_MFC_STR, pbuf, length);
            break;

        case USBD_IDX_PRODUCT_STR:
            USBD_Get_StringDescriptor(USBD_IDX_PRODUCT_STR, pbuf, length);
            break;

        case USBD_IDX_SERIAL_STR:
            USBD_Get_StringDescriptor(USBD_IDX_SERIAL_STR, pbuf, length);
            break;

        case USBD_IDX_CONFIG_STR:
            USBD_Get_StringDescriptor(USBD_IDX_CONFIG_STR, pbuf, length);
            break;

        case USBD_IDX_INTERFACE0_STR:
            USBD_Get_StringDescriptor(USBD_IDX_INTERFACE0_STR, pbuf, length);
            break;

        case USBD_IDX_INTERFACE1_STR:
            USBD_Get_StringDescriptor(USBD_IDX_INTERFACE1_STR, pbuf, length);
            break;

        default:
            *pbuf = NULL;
            *length = 0;
            break;
    }
}

void USBD_Get_StringDescriptor(uint8_t index, uint8_t** pbuf, uint16_t* length)
{
    switch (index)
    {
        case USBD_IDX_MFC_STR:
            *pbuf = USBD_MfgStrDesc;
            *length = USBD_MfgStrDesc[0];
            break;

        case USBD_IDX_PRODUCT_STR:
            *pbuf = USBD_ProductStrDesc;
            *length = USBD_ProductStrDesc[0];
            break;

        case USBD_IDX_SERIAL_STR:
            *pbuf = USBD_SerialStrDesc;
            *length = USBD_SerialStrDesc[0];
            break;

        case USBD_IDX_CONFIG_STR:
            *pbuf = USBD_ConfigStrDesc;
            *length = USBD_ConfigStrDesc[0];
            break;

        case USBD_IDX_INTERFACE0_STR:
        case USBD_IDX_INTERFACE1_STR:
            *pbuf = USBD_InterfaceStrDesc;
            *length = USBD_InterfaceStrDesc[0];
            break;

        default:
            *pbuf = NULL;
            *length = 0;
            break;
    }
}

void USBD_CopySerialDesc(uint8_t* sdest, uint8_t* ssrc, uint16_t len)
{
    if (len == 0)
    {
        return;
    }

    uint16_t idx = 0;

    sdest[idx++] = 0x00;
    sdest[idx++] = 0x03;

    while (idx < len)
    {
        if (idx < 0xFE)
        {
            sdest[idx] = ssrc[(idx - 2) >> 1];
            idx++;
        }
        else
        {
            sdest[idx] = 0x00;
            idx++;
        }
    }
}
