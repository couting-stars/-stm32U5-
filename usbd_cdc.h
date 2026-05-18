#ifndef USBD_CDC_H
#define USBD_CDC_H

#include "usbd_conf.h"

#define CDC_EP_IN                      0x83
#define CDC_EP_OUT                     0x03
#define CDC_EP_CMD                     0x84

#define CDC_EP_IN_SIZE                 256
#define CDC_EP_OUT_SIZE                256
#define CDC_EP_CMD_SIZE                16
#define CDC_EP_CMD_INTERVAL            255

#define CDC_CMD_PACKET_SIZE            16
#define CDC_DATA_PACKET_SIZE           256

#define CDC_LINE_CODING_LENGTH         0x07
#define CDC_DEFAULT_BAUD_RATE          115200

#define CDC_SEND_ENCAPSULATED_COMMAND  0x00
#define CDC_GET_ENCAPSULATED_RESPONSE   0x01
#define CDC_SET_COMM_FEATURE           0x02
#define CDC_GET_COMM_FEATURE           0x03
#define CDC_CLEAR_COMM_FEATURE        0x04
#define CDC_SET_LINE_CODING           0x20
#define CDC_GET_LINE_CODING           0x21
#define CDC_SET_CONTROL_LINE_STATE    0x22
#define CDC_SEND_BREAK                0x23

#define CDC_LINE_CODING_DTERATE        115200
#define CDC_LINE_CODING_CHARFORMAT     0x00
#define CDC_LINE_CODING_PARITYTYPE     0x00
#define CDC_LINE_CODING_DATABITS       0x08

typedef struct {
    uint32_t dwDTERate;
    uint8_t bCharFormat;
    uint8_t bParityType;
    uint8_t bDataBits;
} __attribute__((packed)) CDC_LineCodingTypeDef;

typedef enum {
    CDC_STATE_UNINIT = 0,
    CDC_STATE_INIT,
    CDC_STATE_IDLE,
    CDC_STATE_BUSY,
    CDC_STATE_ERROR
} CDC_StateTypeDef;

typedef struct {
    CDC_StateTypeDef state;
    CDC_LineCodingTypeDef line_coding;
    uint16_t control_line_state;
    uint8_t data_interface;
    uint32_t tx_count;
    uint32_t rx_count;
    uint32_t error_count;
} CDC_InstanceTypeDef;

extern USBD_HandleTypeDef* pdev_cdc;

USBD_StatusTypeDef USBD_CDC_Init(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_CDC_DeInit(USBD_HandleTypeDef* pdev);
USBD_StatusTypeDef USBD_CDC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
USBD_StatusTypeDef USBD_CDC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
USBD_StatusTypeDef USBD_CDC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);
USBD_StatusTypeDef USBD_CDC_EP0_RxReady(USBD_HandleTypeDef* pdev);

uint8_t USBD_CDC_GetInterface(void);
void USBD_CDC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface);

HAL_StatusTypeDef CDC_Transmit_FS(uint8_t* data, uint16_t length);
uint32_t CDC_Receive_Data(uint8_t* data, uint32_t length);
uint32_t CDC_Available_Data(void);
uint32_t CDC_Receive_Peek(uint8_t* data, uint32_t length);

CDC_StateTypeDef CDC_GetState(void);
void CDC_GetLineCoding(CDC_LineCodingTypeDef* line_coding);
void CDC_SetLineCoding(CDC_LineCodingTypeDef* line_coding);

void CDC_SetTxCallback(void (*callback)(uint8_t* data, uint32_t length));
void CDC_SetRxCallback(void (*callback)(uint8_t* data, uint32_t length));

uint32_t CDC_GetTxCount(void);
uint32_t CDC_GetRxCount(void);
uint32_t CDC_GetErrorCount(void);

void CDC_ProcessReceivedData(uint8_t* data, uint32_t length);

#endif
