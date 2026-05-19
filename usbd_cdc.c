/**
 ******************************************************************************
 * @file    usbd_cdc.c
 * @brief   USB CDC（虚拟串口）类驱动实现
 *
 * 本文件实现了USB CDC类驱动，提供虚拟串口功能
 *
 * @note
 * - 支持标准CDC请求（行编码、控制线状态等）
 * - 使用环形缓冲区进行数据缓冲
 * - 支持发送和接收回调函数
 * - 实现数据收发、状态查询等功能
 ******************************************************************************
 */

#include "usbd_cdc.h"
#include "buffers.h"

#define UNUSED(x) (void)(x)

/*============================================================================*
 *                              静态变量定义
 *============================================================================*/

/** @brief CDC实例状态结构体 */
static CDC_InstanceTypeDef CDC_Instance;

/** @brief CDC接收缓冲区 */
static uint8_t cdc_rx_buffer[CDC_DATA_PACKET_SIZE];

/** @brief CDC接收写位置 */
static uint32_t cdc_rx_write_pos = 0;

/** @brief CDC接收读位置 */
static uint32_t cdc_rx_read_pos = 0;

/** @brief CDC发送缓冲区 */
static uint8_t cdc_tx_buffer[CDC_DATA_PACKET_SIZE];

/** @brief CDC发送数据长度 */
static uint32_t cdc_tx_length = 0;

/** @brief CDC发送完成回调函数 */
static void (*cdc_tx_callback)(uint8_t* data, uint32_t length) = NULL;

/** @brief CDC接收数据回调函数 */
static void (*cdc_rx_callback)(uint8_t* data, uint32_t length) = NULL;

/** @brief CDC环形缓冲区实例 */
static RingBuffer_t cdc_ring_buffer;

/** @brief CDC环形缓冲区数据 */
static uint8_t cdc_ring_buffer_data[1024];

/** @brief USB设备句柄指针 */
USBD_HandleTypeDef* pdev_cdc = NULL;

/*============================================================================*
 *                              静态函数声明
 *============================================================================*/

/** @brief 处理行编码请求 */
static void CDC_ProcessLineCoding(USBD_SetupReqTypedef* req);

/** @brief 处理控制线状态请求 */
static void CDC_ProcessControlLineState(USBD_SetupReqTypedef* req);

/*============================================================================*
 *                              CDC初始化和反初始化
 *============================================================================*/

/**
 * @brief 初始化CDC接口
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_Init(USBD_HandleTypeDef* pdev)
{
    if (pdev == NULL)
    {
        return USBD_INVALID_PARAMETER;
    }

    pdev_cdc = pdev;

    memset(&CDC_Instance, 0, sizeof(CDC_InstanceTypeDef));

    CDC_Instance.state = CDC_STATE_INIT;
    CDC_Instance.line_coding.dwDTERate = CDC_DEFAULT_BAUD_RATE;
    CDC_Instance.line_coding.bCharFormat = CDC_LINE_CODING_CHARFORMAT;
    CDC_Instance.line_coding.bParityType = CDC_LINE_CODING_PARITYTYPE;
    CDC_Instance.line_coding.bDataBits = CDC_LINE_CODING_DATABITS;
    CDC_Instance.control_line_state = 0;
    CDC_Instance.data_interface = 0;
    CDC_Instance.tx_count = 0;
    CDC_Instance.rx_count = 0;
    CDC_Instance.error_count = 0;

    RingBuffer_Init(&cdc_ring_buffer, cdc_ring_buffer_data, sizeof(cdc_ring_buffer_data));

    return USBD_OK;
}

USBD_StatusTypeDef USBD_CDC_DeInit(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    CDC_Instance.state = CDC_STATE_UNINIT;

    return USBD_OK;
}

/**
 * @brief 处理CDC设置请求
 * @param pdev USB设备句柄指针
 * @param req 设置请求结构体
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    UNUSED(pdev);

    switch (req->bRequest)
    {
        case CDC_GET_LINE_CODING:
            CDC_ProcessLineCoding(req);
            break;

        case CDC_SET_LINE_CODING:
            break;

        case CDC_SET_CONTROL_LINE_STATE:
            CDC_ProcessControlLineState(req);
            break;

        case CDC_SEND_ENCAPSULATED_COMMAND:
        case CDC_GET_ENCAPSULATED_RESPONSE:
        case CDC_SET_COMM_FEATURE:
        case CDC_GET_COMM_FEATURE:
        case CDC_CLEAR_COMM_FEATURE:
        case CDC_SEND_BREAK:
        default:
            break;
    }

    return USBD_OK;
}

/*============================================================================*
 *                              CDC数据传输
 *============================================================================*/

/**
 * @brief CDC数据发送完成处理
 * @param pdev USB设备句柄指针
 * @param epnum 端点号
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_CDC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    CDC_Instance.state = CDC_STATE_IDLE;

    if (cdc_tx_callback != NULL && cdc_tx_length > 0)
    {
        cdc_tx_callback(cdc_tx_buffer, cdc_tx_length);
    }

    cdc_tx_length = 0;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_CDC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);

    if (epnum == (CDC_EP_OUT & 0x7F))
    {
        uint32_t rx_count = USBD_LL_GetRxDataSize(pdev, CDC_EP_OUT);

        if (rx_count > 0 && rx_count <= CDC_DATA_PACKET_SIZE)
        {
            for (uint32_t i = 0; i < rx_count; i++)
            {
                RingBuffer_Write(&cdc_ring_buffer, &cdc_rx_buffer[i], 1);
            }

            CDC_Instance.rx_count += rx_count;

            if (cdc_rx_callback != NULL)
            {
                cdc_rx_callback(cdc_rx_buffer, rx_count);
            }
        }

        USBD_LL_Receive(pdev, CDC_EP_OUT, cdc_rx_buffer, CDC_EP_OUT_SIZE);
    }

    return USBD_OK;
}

USBD_StatusTypeDef USBD_CDC_EP0_RxReady(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);
    return USBD_OK;
}

uint8_t USBD_CDC_GetInterface(void)
{
    return CDC_Instance.data_interface;
}

void USBD_CDC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface)
{
    UNUSED(pdev);
    CDC_Instance.data_interface = interface;
}

HAL_StatusTypeDef CDC_Transmit_FS(uint8_t* data, uint16_t length)
{
    if (data == NULL || length == 0)
    {
        return HAL_ERROR;
    }

    if (CDC_Instance.state == CDC_STATE_BUSY)
    {
        return HAL_ERROR;
    }

    if (length > CDC_DATA_PACKET_SIZE)
    {
        length = CDC_DATA_PACKET_SIZE;
    }

    memcpy(cdc_tx_buffer, data, length);
    cdc_tx_length = length;

    CDC_Instance.state = CDC_STATE_BUSY;

    USBD_LL_Transmit(pdev_cdc, CDC_EP_IN, cdc_tx_buffer, cdc_tx_length);

    return HAL_OK;
}

uint32_t CDC_Receive_Data(uint8_t* data, uint32_t length)
{
    if (data == NULL || length == 0)
    {
        return 0;
    }

    uint32_t bytes_read = 0;

    while (bytes_read < length)
    {
        uint8_t byte;
        if (RingBuffer_Read(&cdc_ring_buffer, &byte, 1) == 1)
        {
            data[bytes_read++] = byte;
        }
        else
        {
            break;
        }
    }

    return bytes_read;
}

uint32_t CDC_Available_Data(void)
{
    return RingBuffer_GetAvailable(&cdc_ring_buffer);
}

uint32_t CDC_Receive_Peek(uint8_t* data, uint32_t length)
{
    if (data == NULL || length == 0)
    {
        return 0;
    }

    uint32_t bytes_peeked = 0;

    for (uint32_t i = 0; i < length; i++)
    {
        uint8_t byte;
        if (RingBuffer_Peek(&cdc_ring_buffer, i, &byte) == 1)
        {
            data[i] = byte;
            bytes_peeked++;
        }
        else
        {
            break;
        }
    }

    return bytes_peeked;
}

CDC_StateTypeDef CDC_GetState(void)
{
    return CDC_Instance.state;
}

void CDC_GetLineCoding(CDC_LineCodingTypeDef* line_coding)
{
    if (line_coding != NULL)
    {
        memcpy(line_coding, &CDC_Instance.line_coding, sizeof(CDC_LineCodingTypeDef));
    }
}

void CDC_SetLineCoding(CDC_LineCodingTypeDef* line_coding)
{
    if (line_coding != NULL)
    {
        memcpy(&CDC_Instance.line_coding, line_coding, sizeof(CDC_LineCodingTypeDef));
    }
}

void CDC_SetTxCallback(void (*callback)(uint8_t* data, uint32_t length))
{
    cdc_tx_callback = callback;
}

void CDC_SetRxCallback(void (*callback)(uint8_t* data, uint32_t length))
{
    cdc_rx_callback = callback;
}

uint32_t CDC_GetTxCount(void)
{
    return CDC_Instance.tx_count;
}

uint32_t CDC_GetRxCount(void)
{
    return CDC_Instance.rx_count;
}

uint32_t CDC_GetErrorCount(void)
{
    return CDC_Instance.error_count;
}

void CDC_ProcessReceivedData(uint8_t* data, uint32_t length)
{
    if (data == NULL || length == 0)
    {
        return;
    }

    for (uint32_t i = 0; i < length; i++)
    {
        RingBuffer_Write(&cdc_ring_buffer, &data[i], 1);
    }

    CDC_Instance.rx_count += length;
}

static void CDC_ProcessLineCoding(USBD_SetupReqTypedef* req)
{
    uint16_t len = req->wLength;
    uint8_t* data = (uint8_t*)req;

    if (len > sizeof(CDC_LineCodingTypeDef))
    {
        len = sizeof(CDC_LineCodingTypeDef);
    }

    memcpy(data, &CDC_Instance.line_coding, len);
}

static void CDC_ProcessControlLineState(USBD_SetupReqTypedef* req)
{
    CDC_Instance.control_line_state = (uint16_t)(req->wValue & 0xFFFF);
}
