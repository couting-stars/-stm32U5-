#ifndef USBD_UAC_H
#define USBD_UAC_H

#include "usbd_conf.h"

#define UAC_EP_IN                     0x82
#define UAC_EP_IN_SIZE                192
#define UAC_EP_IN_INTERVAL            1

#define UAC_SAMPLE_RATE              48000
#define UAC_BIT_DEPTH                16
#define UAC_CHANNEL_COUNT            1

#define UAC_MAX_PAYLOAD_SIZE         192

#define UAC_MUTE_CONTROL             0x01
#define UAC_VOLUME_CONTROL           0x02

#define UAC_FU_REQUEST_CODE_UNDEFINED  0x00
#define UAC_FU_REQUEST_SET_CUR        0x01
#define UAC_FU_REQUEST_GET_CUR        0x81
#define UAC_FU_REQUEST_GET_MIN        0x82
#define UAC_FU_REQUEST_GET_MAX        0x83
#define UAC_FU_REQUEST_GET_RES        0x84

#define UAC_CLOCK_SOURCE_ENTITY       0x10
#define UAC_INPUT_TERMINAL_ID         0x01
#define UAC_FEATURE_UNIT_ID           0x02
#define UAC_OUTPUT_TERMINAL_ID        0x03

#define UAC_INPUT_TERMINAL_TYPE       0x01
#define UAC_MICROPHONE_TYPE          0x0201

#define UAC_PROCESSING_UNIT           0x04
#define UAC_UAC_VERSION               0x0100

typedef struct {
    uint8_t  bLength;
    uint8_t  bDescriptorType;
    uint16_t bcdADC;
    uint8_t  bChannelCount;
    uint16_t wChannelConfig;
    uint8_t  iChannelNames;
    uint8_t  bBitResolution;
    uint8_t  bSamFreqType;
    uint8_t  tSamFreq[3];
} __attribute__((packed)) UAC_AS_FORMAT_TYPE_I_DESC;

typedef struct {
    uint8_t bmMute;
    uint16_t bmVolume;
} __attribute__((packed)) UAC_FEATURE_CONTROL;

typedef enum {
    UAC_STATE_UNINIT = 0,
    UAC_STATE_INIT,
    UAC_STATE_IDLE,
    UAC_STATE_STREAMING,
    UAC_STATE_PAUSED,
    UAC_STATE_ERROR
} UAC_StateTypeDef;

typedef struct {
    UAC_StateTypeDef state;
    uint8_t current_alternate;
    uint8_t is_streaming;
    uint32_t sample_count;
    uint32_t error_count;
    uint16_t volume;
    uint8_t mute;
    uint8_t tx_buffer[UAC_MAX_PAYLOAD_SIZE];
    uint32_t tx_length;
} UAC_InstanceTypeDef;

extern USBD_HandleTypeDef* pdev_uac;

USBD_StatusTypeDef USBD_UAC_Init(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_UAC_DeInit(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_UAC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
USBD_StatusTypeDef USBD_UAC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
USBD_StatusTypeDef USBD_UAC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);

uint8_t USBD_UAC_GetInterface(void);
void USBD_UAC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface);

HAL_StatusTypeDef UAC_StartStreaming(void);
HAL_StatusTypeDef UAC_StopStreaming(void);
HAL_StatusTypeDef UAC_PauseStreaming(void);
HAL_StatusTypeDef UAC_ResumeStreaming(void);

HAL_StatusTypeDef UAC_SendAudioData(int16_t* data, uint32_t sample_count);
HAL_StatusTypeDef UAC_SendAudioDataMono(int16_t mono_data);

UAC_StateTypeDef UAC_GetState(void);
uint32_t UAC_GetSampleCount(void);
uint32_t UAC_GetErrorCount(void);

void UAC_SetVolume(uint16_t volume);
uint16_t UAC_GetVolume(void);
void UAC_SetMute(uint8_t mute);
uint8_t UAC_GetMute(void);

void UAC_ProcessAudioData(int16_t* data, uint32_t sample_count);

#endif
