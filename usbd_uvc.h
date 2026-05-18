#ifndef USBD_UVC_H
#define USBD_UVC_H

#include "usbd_conf.h"

#define UVC_EP_IN                     0x81
#define UVC_EP_IN_SIZE                512
#define UVC_EP_IN_INTERVAL            1

#define UVC_MAX_PAYLOAD_SIZE          512
#define UVC_MAX_FRAME_SIZE            (640 * 480 * 2)

#define UVC_VS_PROBE                  0x0100
#define UVC_VS_COMMIT                 0x0200

#define UVC_VC_REQUEST_CODE_UNDEFINED  0x00
#define UVC_VC_REQUEST_SET_CUR        0x01
#define UVC_VC_REQUEST_GET_CUR        0x81
#define UVC_VC_REQUEST_GET_MIN        0x82
#define UVC_VC_REQUEST_GET_MAX        0x83
#define UVC_VC_REQUEST_GET_RES        0x84
#define UVC_VC_REQUEST_GET_LEN        0x85
#define UVC_VC_REQUEST_GET_INFO       0x86
#define UVC_VC_REQUEST_GET_DEF        0x87

#define UVC_PROBE_CONTROL             0x01
#define UVC_STILL_PROBE_CONTROL       0x02
#define UVC_STILL_IMAGE_CONTROL       0x03
#define UVC_STILL_ERROR_RESOLUTION    0x04
#define UVC_STREAM_ERROR_CODE         0x05
#define UVC_GENERATE_KEY_FRAME        0x06
#define UVC_UPDATE_SEGMENT            0x07
#define UVC_SYNC_SENSORS              0x08

#define UVC_STREAMING_NO_BODY         0x00
#define UVC_STREAMING_BODY            0x01

#define UVC_STILL_IMAGE_UNCOMPRESSED  0x04
#define UVC_STILL_IMAGE_MJPEG        0x06

typedef struct {
    uint16_t bmHint;
    uint8_t  bFormatIndex;
    uint8_t  bFrameIndex;
    uint32_t dwFrameInterval;
    uint16_t wKeyFrameRate;
    uint16_t wPFrameRate;
    uint16_t wCompQuality;
    uint16_t wCompWindowSize;
    uint8_t  bUsage;
    uint8_t  bBitDepthLuma;
    uint8_t  bBmFeatures;
    uint8_t  bFormatMJPEG;
    uint16_t wWidth;
    uint16_t wHeight;
    uint32_t dwMinBitRate;
    uint32_t dwMaxBitRate;
    uint32_t dwMaxVideoFrameBufferSize;
    uint8_t  bInterfaceNumber;
} __attribute__((packed)) UVC_VS_PROBE_CONTROL;

typedef struct {
    uint8_t  header_length;
    uint8_t  header_bit_field;
    uint32_t dwPresentationTime;
    uint8_t  source_clock_ref[6];
    uint8_t  capture_latency[4];
    uint8_t  reserved[2];
} __attribute__((packed)) UVC_VIDEO_PAYLOAD_HEADER;

typedef struct {
    uint8_t* video_buffer;
    uint32_t video_buffer_size;
    uint32_t video_data_length;
    uint16_t current_frame_id;
    uint32_t timestamp;
    uint8_t is_frame_complete;
    uint8_t payload_type;
} UVC_HandleTypeDef;

typedef enum {
    UVC_STATE_UNINIT = 0,
    UVC_STATE_INIT,
    UVC_STATE_IDLE,
    UVC_STATE_STREAMING,
    UVC_STATE_PAUSED,
    UVC_STATE_ERROR
} UVC_StateTypeDef;

typedef struct {
    UVC_StateTypeDef state;
    UVC_VS_PROBE_CONTROL probe;
    UVC_VS_PROBE_CONTROL commit;
    uint8_t current_alternate;
    uint8_t is_streaming;
    uint32_t frame_count;
    uint32_t error_count;
    uint8_t header_buffer[UVC_MAX_PAYLOAD_SIZE];
} UVC_InstanceTypeDef;

extern USBD_HandleTypeDef* pdev_uvc;

USBD_StatusTypeDef USBD_UVC_Init(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_UVC_DeInit(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_UVC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
USBD_StatusTypeDef USBD_UVC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
USBD_StatusTypeDef USBD_UVC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);

uint8_t USBD_UVC_GetInterface(void);
void USBD_UVC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface);

HAL_StatusTypeDef UVC_StartStreaming(void);
HAL_StatusTypeDef UVC_StopStreaming(void);
HAL_StatusTypeDef UVC_PauseStreaming(void);
HAL_StatusTypeDef UVC_ResumeStreaming(void);

HAL_StatusTypeDef UVC_SendFrame(uint8_t* data, uint32_t size);
HAL_StatusTypeDef UVC_SendFrameWithHeader(uint8_t* data, uint32_t size, uint32_t timestamp);

UVC_StateTypeDef UVC_GetState(void);
uint32_t UVC_GetFrameCount(void);
uint32_t UVC_GetErrorCount(void);

void UVC_SetVideoFormat(uint16_t width, uint16_t height, uint32_t frame_interval);
void UVC_GetVideoFormat(uint16_t* width, uint16_t* height, uint32_t* frame_interval);

void UVC_ProcessVideoData(uint8_t* data, uint32_t size);

#endif
