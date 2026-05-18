#ifndef USBD_DESCRIPTORS_H
#define USBD_DESCRIPTORS_H

#include "usbd_def.h"

#define USB_DEVICE_CLASS_NOT_MATCH           0xFF

#define UVC_VS_INTERFACE_INDEX               0x00
#define UAC_MIC_INTERFACE_INDEX             0x01
#define CDC_COMM_INTERFACE_INDEX            0x02
#define CDC_DATA_INTERFACE_INDEX            0x03

#define UVC_VS_ENDPOINT_IN                  0x81
#define UAC_MIC_ENDPOINT_IN                  0x82
#define CDC_CMD_ENDPOINT_IN                  0x83
#define CDC_DATA_ENDPOINT_IN                 0x84
#define CDC_DATA_ENDPOINT_OUT                0x04

#define UVC_MAX_PACKET_SIZE                 512
#define UAC_MAX_PACKET_SIZE                 192
#define CDC_DATA_MAX_PACKET_SIZE            64

#define UVC_VIDEO_FORMAT_MJPEG              0x05
#define UVC_VIDEO_FRAME_640x480            0x01
#define UVC_VIDEO_FRAME_RATE_30FPS         0x1E

#define USBD_VID                            0x1209
#define USBD_PID                            0xU5GL
#define USBD_LANGID_STRING                  0x0409
#define USBD_MANUFACTURER_STRING            "SmartGlass"
#define USBD_PRODUCT_STRING                 "STM32U5 Smart Glass"
#define USBD_SERIALNUMBER_STRING            "00000000001A"
#define USBD_CONFIGURATION_STRING           "Composite Config"
#define USBD_INTERFACE_STRING               "Composite Interface"

typedef struct {
    uint8_t ConfigurationValue;
    uint8_t ConfigurationIndex;
    uint8_t MaxPower;
    uint8_t bmAttributes;
} USBD_ConfigDesc_t;

typedef struct {
    uint8_t bcdUSB;
    uint8_t bDeviceClass;
    uint8_t bDeviceSubClass;
    uint8_t bDeviceProtocol;
    uint8_t bMaxPacketSize;
    uint16_t idVendor;
    uint16_t idProduct;
    uint16_t bcdDevice;
    uint8_t iManufacturer;
    uint8_t iProduct;
    uint8_t iSerialNumber;
    uint8_t bNumConfigurations;
} USBD_DeviceDesc_t;

extern USBD_DeviceDesc_t USBD_DeviceDescriptor;
extern USBD_ConfigDesc_t USBD_ConfigDescriptor;
extern USBD_DescriptorsTypeDef USBD_CompDesc;

uint8_t* USBD_GetDeviceDescriptor(uint8_t speed);
uint8_t* USBD_GetLangIDStrDescriptor(uint8_t speed);
uint8_t* USBD_GetManufacturerStrDescriptor(uint8_t speed);
uint8_t* USBD_GetProductStrDescriptor(uint8_t speed);
uint8_t* USBD_GetSerialStrDescriptor(uint8_t speed);
uint8_t* USBD_GetConfigurationStrDescriptor(uint8_t speed);
uint8_t* USBD_GetInterfaceStrDescriptor(uint8_t speed);

#endif
