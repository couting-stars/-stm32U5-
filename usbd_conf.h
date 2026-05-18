#ifndef USBD_CONF_H
#define USBD_CONF_H

#include "main.h"

#define USBD_VID                      0x1209
#define USBD_LID                      0x0001

#define USBD_PRODUCT_STRING           "Smart Glasses U5"
#define USBD_MANUFACTURER_STRING      "SmartGlasses"
#define USBD_SERIALNUMBER_STRING      "SG-U5-2024-001"
#define USBD_CONFIGURATION_STRING     "Composite Config"
#define USBD_INTERFACE_STRING         "SmartGlasses Interface"

#define USB_MAX_EP0_PACKET_SIZE       64
#define USB_MAX_PACKET_SIZE           512

#define UVC_EP_IN                     0x81
#define UVC_EP_IN_SIZE                512
#define UVC_EP_IN_INTERVAL            1

#define UAC_EP_IN                     0x82
#define UAC_EP_IN_SIZE                256
#define UAC_EP_IN_INTERVAL            1

#define CDC_EP_IN                     0x83
#define CDC_EP_OUT                    0x03
#define CDC_EP_CMD                    0x84
#define CDC_EP_IN_SIZE                256
#define CDC_EP_OUT_SIZE               256
#define CDC_EP_CMD_SIZE               16
#define CDC_EP_CMD_INTERVAL           255

#define USBD_CONFIG_DESC_SIZE         123
#define USBD_IAD_DESC_SIZE            34

#define DEVICE_CLASS_VIDEO             0x0E
#define DEVICE_SUBCLASS_VIDEO          0x02
#define DEVICE_PROTOCOL_VIDEO          0x00

#define VIDEO_INTERFACE_CLASS          0x0E
#define VIDEO_INTERFACE_SUBCLASS       0x02
#define VIDEO_INTERFACE_PROTOCOL       0x00

#define AUDIO_INTERFACE_CLASS         0x01
#define AUDIO_INTERFACE_SUBCLASS      0x02
#define AUDIO_INTERFACE_PROTOCOL       0x00

#define CDC_INTERFACE_CLASS           0x02
#define CDC_INTERFACE_SUBCLASS       0x02
#define CDC_INTERFACE_PROTOCOL        0x01

#define DEVICE_QUALIFIER_DESC_SIZE    10
#define OTHER_SPEED_CONFIG_DESC_SIZE  9

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint16_t bcdUSB;
    uint8_t bDeviceClass;
    uint8_t bDeviceSubClass;
    uint8_t bDeviceProtocol;
    uint8_t bMaxPacketSize0;
    uint16_t idVendor;
    uint16_t idProduct;
    uint16_t bcdDevice;
    uint8_t iManufacturer;
    uint8_t iProduct;
    uint8_t iSerialNumber;
    uint8_t bNumConfigurations;
} USBD_DeviceDescTypeDef;

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint16_t wTotalLength;
    uint8_t bNumInterfaces;
    uint8_t bConfigurationValue;
    uint8_t iConfiguration;
    uint8_t bmAttributes;
    uint8_t bMaxPower;
} USBD_ConfigDescTypeDef;

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bInterfaceNumber;
    uint8_t bAlternateSetting;
    uint8_t bNumEndpoints;
    uint8_t bInterfaceClass;
    uint8_t bInterfaceSubClass;
    uint8_t bInterfaceProtocol;
    uint8_t iInterface;
} USBD_InterfaceDescTypeDef;

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bEndpointAddress;
    uint8_t bmAttributes;
    uint16_t wMaxPacketSize;
    uint8_t bInterval;
} USBD_EPDdescTypeDef;

typedef struct _USBD_HandleTypeDef {
    uint8_t id;
    USBD_DeviceDescTypeDef* deviceDesc;
    uint8_t* configDesc;
    uint8_t* stringDesc;
    void* classDesc;
    void* userData;
    uint8_t state;
    uint8_t isRemoteWakeup;
    uint8_t speed;
} USBD_HandleTypeDef;

typedef enum {
    USBD_STATE_UNCONNECTED = 0,
    USBD_STATE_CONNECTED,
    USBD_STATEConfigured,
    USBD_STATE_SUSPENDED
} USBD_StateTypeDef;

typedef enum {
    USBD_OK = 0,
    USBD_FAIL,
    USBD_BUSY,
    USBD_INVALID_PARAMETER
} USBD_StatusTypeDef;

typedef enum {
    UVC_STATE_IDLE = 0,
    UVC_STATE_STREAMING,
    UVC_STATE_PAUSED,
    UVC_STATE_ERROR
} UVC_State_t;

typedef enum {
    UAC_STATE_IDLE = 0,
    UAC_STATE_STREAMING,
    UAC_STATE_PAUSED
} UAC_State_t;

typedef enum {
    CDC_STATE_IDLE = 0,
    CDC_STATE_BUSY,
    CDC_STATE_ERROR
} CDC_State_t;

typedef struct {
    uint8_t packet_type;
    uint8_t payload_type;
    uint16_t timestamp;
    uint32_t frame_id;
    uint8_t data[512];
    uint32_t data_len;
    uint8_t end_of_frame;
} UVC_Packet_t;

typedef struct {
    int16_t left_channel;
    int16_t right_channel;
} UAC_Sample_t;

typedef struct {
    uint8_t cmd_code;
    uint8_t cmd_len;
    uint8_t cmd_data[8];
} CDC_Cmd_t;

typedef struct {
    uint8_t data[256];
    uint32_t data_len;
    uint32_t tx_count;
    uint32_t rx_count;
} CDC_Data_t;

typedef struct {
    UVC_State_t uvc_state;
    UAC_State_t uac_state;
    CDC_State_t cdc_state;
    uint32_t uvc_frame_count;
    uint32_t uac_sample_count;
    uint32_t cdc_tx_count;
    uint32_t cdc_rx_count;
} USB_Composite_State_t;

extern USBD_HandleTypeDef hUsbDeviceFS;

USBD_StatusTypeDef USBD_Init(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_DeInit(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_SetupStage(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_DataOutStage(USBD_HandleTypeDef* pdev, uint8_t epnum);
USBD_StatusTypeDef USBD_DataInStage(USBD_HandleTypeDef* pdev, uint8_t epnum);
USBD_StatusTypeDef USBD_ErrorHandle(USBD_HandleTypeDef* pdev, uint8_t epnum);

USBD_StatusTypeDef USBD_EP_Open(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                uint8_t ep_type, uint16_t ep_mps);
USBD_StatusTypeDef USBD_EP_Close(USBD_HandleTypeDef* pdev, uint8_t ep_addr);
USBD_StatusTypeDef USBD_EP_Receive(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                    uint8_t* pbuf, uint32_t buf_len);
USBD_StatusTypeDef USBD_EP_Transmit(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                     uint8_t* pbuf, uint32_t buf_len);
uint16_t USBD_EP_GetRxCount(USBD_HandleTypeDef* pdev, uint8_t ep_addr);
USBD_StatusTypeDef USBD_EP_Flush(USBD_HandleTypeDef* pdev, uint8_t ep_addr);
USBD_StatusTypeDef USBD_EP_SetStall(USBD_HandleTypeDef* pdev, uint8_t ep_addr);
USBD_StatusTypeDef USBD_EP_ClrStall(USBD_HandleTypeDef* pdev, uint8_t ep_addr);
uint8_t USBD_EP_IsStall(USBD_HandleTypeDef* pdev, uint8_t ep_addr);

USBD_StatusTypeDef USBD_LL_Init(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_LL_DeInit(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_LL_Start(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_LL_Stop(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_LL_OpenEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                   uint8_t ep_type, uint16_t ep_mps);
USBD_StatusTypeDef USBD_LL_CloseEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr);
USBD_StatusTypeDef USBD_LL_Receive(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                    uint8_t* pbuf, uint32_t buf_len);
USBD_StatusTypeDef USBD_LL_Transmit(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                                     uint8_t* pbuf, uint32_t buf_len);
uint16_t USBD_LL_GetRxDataSize(USBD_HandleTypeDef* pdev, uint8_t ep_addr);
void USBD_LL_SetTxBuffer(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf);
void USBD_LL_SetRxBuffer(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf);

void USBD_LL_PrepareReceive(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                             uint8_t* pbuf, uint32_t buf_len);
void USBD_LL_TransmitPacket(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                              uint8_t* pbuf, uint32_t buf_len);

void USBD_LL_Delay(uint32_t delay);
uint32_t USBD_LL_GetTick(void);

#endif
