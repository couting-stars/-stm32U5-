#ifndef USBD_DESCRIPTOR_H
#define USBD_DESCRIPTOR_H

#include "usbd_conf.h"

#define USB_LEN_DEV_QUALIFIER_DESC       0x0A
#define USB_LEN_DEV_DESC                 0x12
#define USB_LEN_CONFIG_DESC             0x09
#define USB_LEN_INTERFACE_DESC          0x09
#define USB_LEN_ENDPOINT_DESC           0x07
#define USB_LEN_STRING_DESC             0x04

#define USBD_IDX_MFC_STR                0x01
#define USBD_IDX_PRODUCT_STR             0x02
#define USBD_IDX_SERIAL_STR             0x03
#define USBD_IDX_CONFIG_STR             0x04
#define USBD_IDX_INTERFACE0_STR         0x05
#define USBD_IDX_INTERFACE1_STR         0x06
#define USBD_IDX_INTERFACE2_STR         0x07

#define IMAGE_VIDEOCAMERA_PROTOCOL       0x00
#define VIDEO_STREAMING_INTERFACE       0x02
#define VIDEO_IN_INTERFACE              0x01

#define AUDIO_CONTROL_INTERFACE          0x00
#define AUDIO_STREAMING_INTERFACE       0x01

#define CDC_COM_INTERFACE                0x00
#define CDC_DATA_INTERFACE               0x02

#define UVC_INTERFACE_0                 0x00
#define UVC_INTERFACE_1                 0x01
#define UAC_INTERFACE_0                  0x02
#define UAC_INTERFACE_1                 0x03
#define CDC_INTERFACE_0                 0x04
#define CDC_INTERFACE_1                 0x05

#define UVC_ALT_0                       0x00
#define UVC_ALT_1                       0x01

#define UAC_AS_ALT_0                    0x00
#define UAC_AS_ALT_1                    0x01

extern uint8_t USBD_DeviceDesc[USB_LEN_DEV_DESC];
extern uint8_t USBD_LangIDDesc[USB_LEN_LANGID_STR_DESC];
extern uint8_t USBD_MfgStrDesc[USBD_MAX_STR_DESC_SIZ];
extern uint8_t USBD_ProductStrDesc[USBD_MAX_STR_DESC_SIZ];
extern uint8_t USBD_SerialStrDesc[USBD_MAX_STR_DESC_SIZ];
extern uint8_t USBD_ConfigStrDesc[USBD_MAX_STR_DESC_SIZ];
extern uint8_t USBD_InterfaceStrDesc[USBD_MAX_STR_DESC_SIZ];

extern uint8_t USBD_Config_FS_Desc[USBD_CONFIG_DESC_SIZE];
extern uint8_t USBD_DeviceQualifierDesc[DEVICE_QUALIFIER_DESC_SIZE];

void USBD_GetDescriptor(uint8_t speed, uint8_t index, uint8_t** pbuf, uint16_t* length);
void USBD_Get_StringDescriptor(uint8_t index, uint8_t** pbuf, uint16_t* length);
void USBD_CopySerialDesc(uint8_t* sdest, uint8_t* ssrc, uint16_t len);

#define BCDVERSION                       0x0110

#define USB_DEVICE_CLASS_VIDEO           0x0E
#define USB_DEVICE_SUBCLASS_VIDEO        0x02
#define USB_DEVICE_PROTOCOL_VIDEO        0x00

#define VIDEO_INTERFACE_COLLECT          0x01
#define VIDEO_STREMING_INTERFACE         0x02

#define VIDEO_STREMING_ENDPOINT          0x81
#define VIDEO_STREMING_ENDPOINT_SIZE     512
#define VIDEO_STREMING_INTERVAL         0x01

#define AUDIO_INTERFACE_CLASS            0x01
#define AUDIO_INTERFACE_SUBCLASS        0x02
#define AUDIO_INTERFACE_PROTOCOL        0x00

#define AUDIO_STREMING_ENDPOINT          0x82
#define AUDIO_STREMING_ENDPOINT_SIZE    192
#define AUDIO_STREMING_INTERVAL         0x01

#define CDC_INTERFACE_CLASS              0x02
#define CDC_INTERFACE_SUBCLASS          0x02
#define CDC_INTERFACE_PROTOCOL          0x01

#define CDC_CMD_ENDPOINT                 0x83
#define CDC_IN_EP                        0x84
#define CDC_OUT_EP                       0x03
#define CDC_IN_EP_SIZE                   256
#define CDC_OUT_EP_SIZE                  256
#define CDC_CMD_EP_SIZE                  16

#define CONFIG_DESCRIPTOR_TYPE           0x02
#define INTERFACE_DESCRIPTOR_TYPE        0x04
#define ENDPOINT_DESCRIPTOR_TYPE         0x05
#define DEVICE_DESCRIPTOR_TYPE           0x01
#define DEVICE_QUALIFIER_DESCRIPTOR_TYPE 0x06
#define CONFIGURATION_DESCRIPTOR_TYPE    0x07
#define STRING_DESCRIPTOR_TYPE            0x03
#define INTERFACE_ASSOCIATION_DESCRIPTOR_TYPE 0x0B

#define bmAttribute_SelfPowered          (1 << 6)
#define bmAttribute_RemoteWakeup         (1 << 5)

#define VIDEO_FRAME_FORMAT_UNCOMPRESSED  0x04
#define VIDEO_BFORMAT_UNCOMPRESSED       0x05
#define VIDEO_COLORFORMAT_UNCOMPRESSED   0x03

#define AUDIO_FORMAT_TYPE_I              0x01
#define AUDIO_FORMAT_PCM                 0x0001

#define CDC_SENT_ENCAPSULATED_COMMAND    0x00
#define CDC_GET_ENCAPSULATED_RESPONSE    0x01
#define CDC_SET_COMM_FEATURE             0x02
#define CDC_GET_COMM_FEATURE            0x03
#define CDC_CLEAR_COMM_FEATURE           0x04
#define CDC_SET_LINE_CODING             0x20
#define CDC_GET_LINE_CODING             0x21
#define CDC_SET_CONTROL_LINE_STATE       0x22
#define CDC_SEND_BREAK                  0x23

#define CDC_LINE_CODING_LENGTH           0x07
#define CDC_LINE_CODING_DTERATE          115200
#define CDC_LINE_CODING_CHARFORMAT       0x00
#define CDC_LINE_CODING_PARITYTYPE       0x00
#define CDC_LINE_CODING_DATABITS         0x08

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint16_t bcdADC;
    uint8_t bFinCH;
    uint8_t bVinCh;
    uint8_t bmCmic;
    uint8_t bFunctioncCategory;
    uint16_t wTotalLength;
    uint8_t baSourceFD[2];
    uint8_t bmInCapital;
    uint8_t bmOutCapital;
    uint8_t bmFree;
    uint8_t bmRsv;
} __attribute__((packed)) USB_AC_IF_DESC;

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bDescriptorSubtype;
    uint16_t bcdADC;
    uint8_t bFormatType;
    uint8_t bNrChannels;
    uint8_t bmChannelConfig;
    uint8_t iChannelNames;
    uint8_t bBitResolution;
    uint8_t bSamFreqType;
    uint8_t tSamFreq[3];
} __attribute__((packed)) UAC_AS_IF_DESC;

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bEndpointAddress;
    uint8_t bmAttributes;
    uint16_t wMaxPacketSize;
    uint8_t bInterval;
    uint8_t bRefresh;
    uint8_t bSynchAddress;
} __attribute__((packed)) USB_EP_DESC;

typedef struct {
    uint8_t bLength;
    uint8_t bDescriptorType;
    uint8_t bDescriptorSubtype;
    uint16_t bFormatIndex;
    uint8_t bNumFrameDescriptors;
    uint8_t bmCapabilities;
    uint16_t wWidth;
    uint16_t wHeight;
    uint32_t dwMinBitRate;
    uint32_t dwMaxBitRate;
    uint32_t dwMaxVideoFrameBufferSize;
    uint32_t dwDefaultFrameInterval;
    uint8_t dwMinFrameInterval;
    uint8_t dwMaxFrameInterval;
    uint8_t dwIntervalStep;
    uint8_t bPlugInTime;
    uint8_t bSkipPolish;
    uint16_t wVitalCameraFeatures;
    uint16_t wMinFOV;
    uint16_t wTimerMinDivisor;
    uint16_t wTimerMaxDivisor;
    uint16_t wTimerEos;
} __attribute__((packed)) UVC_VS_PROBE_COMMIT_CONT_RESP;

#endif
