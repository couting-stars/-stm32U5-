#include "usbd_descriptors.h"
#include "usbd_def.h"

USBD_DeviceDesc_t USBD_DeviceDescriptor = {
    0x0200,
    USB_DEVICE_CLASS_NOT_MATCH,
    0x00,
    0x00,
    USBD_MAX_EP0_SIZE,
    USBD_VID,
    USBD_PID,
    0x0200,
    0x01,
    0x02,
    0x03,
    0x01
};

USBD_ConfigDesc_t USBD_ConfigDescriptor = {
    0x01,
    0x01,
    0x80,
    0x40
};

static const uint8_t USBD_LangIDDesc[4] = {
    0x04,
    0x03,
    0x09,
    0x04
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
