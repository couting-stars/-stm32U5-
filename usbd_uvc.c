/**
 ******************************************************************************
 * @file    usbd_uvc.c
 * @brief   USB UVC（视频类）驱动实现
 *
 * 本文件实现了USB视频类驱动，支持视频流传输
 *
 * @note
 * - 支持UVC标准控制请求
 * - 实现Probe/Commit控制
 * - 支持视频帧发送
 * - 实现帧头部填充
 ******************************************************************************
 */

#include "usbd_uvc.h"
#include "buffers.h"

#define UNUSED(x) (void)(x)

/** @brief UVC实例状态结构体 */
static UVC_InstanceTypeDef UVC_Instance;

/** @brief UVC帧头部缓冲区 */
static uint8_t uvc_header_buffer[12];

/** @brief USB设备句柄指针 */
USBD_HandleTypeDef* pdev_uvc = NULL;

/** @brief 填充UVC帧头部 */
static void UVC_FillHeader(uint8_t* header, uint8_t frame_id, uint32_t timestamp);

/** @brief 处理Probe/Commit请求 */
static void UVC_ProcessProbeCommit(USBD_SetupReqTypedef* req);

/**
 * @brief 初始化UVC接口
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UVC_Init(USBD_HandleTypeDef* pdev)
{
    if (pdev == NULL)
    {
        return USBD_INVALID_PARAMETER;
    }

    pdev_uvc = pdev;

    memset(&UVC_Instance, 0, sizeof(UVC_InstanceTypeDef));

    UVC_Instance.state = UVC_STATE_INIT;

    UVC_Instance.probe.bFormatIndex = 1;
    UVC_Instance.probe.bFrameIndex = 1;
    UVC_Instance.probe.dwFrameInterval = 333333;
    UVC_Instance.probe.wWidth = 640;
    UVC_Instance.probe.wHeight = 480;
    UVC_Instance.probe.dwMaxVideoFrameBufferSize = 640 * 480 * 2;
    UVC_Instance.probe.dwMinBitRate = 640 * 480 * 2 * 30 * 8;
    UVC_Instance.probe.dwMaxBitRate = 640 * 480 * 2 * 30 * 8;

    memcpy(&UVC_Instance.commit, &UVC_Instance.probe, sizeof(UVC_VS_PROBE_CONTROL));

    UVC_Instance.current_alternate = 0;
    UVC_Instance.is_streaming = 0;
    UVC_Instance.frame_count = 0;
    UVC_Instance.error_count = 0;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UVC_DeInit(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    UVC_Instance.state = UVC_STATE_UNINIT;
    UVC_Instance.is_streaming = 0;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UVC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    UNUSED(pdev);

    uint8_t entity_id = (uint8_t)(req->wIndex >> 8);
    uint8_t interface = (uint8_t)(req->wIndex & 0xFF);

    if (interface == 0)
    {
        switch (req->bRequest)
        {
            case UVC_VC_REQUEST_SET_CUR:
            case UVC_VC_REQUEST_GET_CUR:
            case UVC_VC_REQUEST_GET_MIN:
            case UVC_VC_REQUEST_GET_MAX:
            case UVC_VC_REQUEST_GET_RES:
            case UVC_VC_REQUEST_GET_DEF:
            case UVC_VC_REQUEST_GET_LEN:
            case UVC_VC_REQUEST_GET_INFO:
                UVC_ProcessProbeCommit(req);
                break;

            default:
                return USBD_FAIL;
        }
    }
    else if (interface == 1)
    {
        switch (req->bRequest)
        {
            case UVC_VC_REQUEST_SET_CUR:
            case UVC_VC_REQUEST_GET_CUR:
            case UVC_VC_REQUEST_GET_MIN:
            case UVC_VC_REQUEST_GET_MAX:
            case UVC_VC_REQUEST_GET_RES:
            case UVC_VC_REQUEST_GET_DEF:
            case UVC_VC_REQUEST_GET_LEN:
            case UVC_VC_REQUEST_GET_INFO:
                UVC_ProcessProbeCommit(req);
                break;

            default:
                return USBD_FAIL;
        }
    }

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UVC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    /* 传输完成，清除发送忙标志 */
    UVC_Instance.tx_busy = 0;
    UVC_Instance.tx_length = 0;

    /* 增加帧计数 */
    UVC_Instance.frame_count++;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UVC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);
    return USBD_OK;
}

uint8_t USBD_UVC_GetInterface(void)
{
    return UVC_Instance.current_alternate;
}

void USBD_UVC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface)
{
    if (interface == 0)
    {
        UVC_Instance.is_streaming = 0;
        UVC_Instance.state = UVC_STATE_IDLE;
    }
    else if (interface == 1)
    {
        UVC_Instance.is_streaming = 1;
        UVC_Instance.state = UVC_STATE_STREAMING;
    }
}

HAL_StatusTypeDef UVC_StartStreaming(void)
{
    if (UVC_Instance.state != UVC_STATE_IDLE &&
        UVC_Instance.state != UVC_STATE_PAUSED)
    {
        return HAL_ERROR;
    }

    UVC_Instance.is_streaming = 1;
    UVC_Instance.state = UVC_STATE_STREAMING;

    return HAL_OK;
}

HAL_StatusTypeDef UVC_StopStreaming(void)
{
    UVC_Instance.is_streaming = 0;
    UVC_Instance.state = UVC_STATE_IDLE;

    return HAL_OK;
}

HAL_StatusTypeDef UVC_PauseStreaming(void)
{
    if (UVC_Instance.state != UVC_STATE_STREAMING)
    {
        return HAL_ERROR;
    }

    UVC_Instance.state = UVC_STATE_PAUSED;

    return HAL_OK;
}

HAL_StatusTypeDef UVC_ResumeStreaming(void)
{
    if (UVC_Instance.state != UVC_STATE_PAUSED)
    {
        return HAL_ERROR;
    }

    UVC_Instance.state = UVC_STATE_STREAMING;

    return HAL_OK;
}

HAL_StatusTypeDef UVC_SendFrame(uint8_t* data, uint32_t size)
{
    return UVC_SendFrameWithHeader(data, size, HAL_GetTick() * 1000);
}

HAL_StatusTypeDef UVC_SendFrameWithHeader(uint8_t* data, uint32_t size, uint32_t timestamp)
{
    if (data == NULL || size == 0)
    {
        return HAL_ERROR;
    }

    if (!UVC_Instance.is_streaming || UVC_Instance.state != UVC_STATE_STREAMING)
    {
        return HAL_ERROR;
    }

    /* 检查端点是否忙碌 */
    if (UVC_Instance.tx_busy)
    {
        return HAL_BUSY;
    }

    /* 复制数据到发送缓冲区 */
    if (size > UVC_MAX_PAYLOAD_SIZE)
    {
        /* 大数据包，仅复制第一部分 */
        size = UVC_MAX_PAYLOAD_SIZE - 12;
    }

    uint8_t is_keyframe = 0x02;
    uint8_t end_of_frame = 0x01;

    /* 填充UVC帧头部 */
    uvc_header_buffer[0] = 12;
    uvc_header_buffer[1] = is_keyframe | end_of_frame | 0x80;
    uvc_header_buffer[2] = (uint8_t)(timestamp & 0xFF);
    uvc_header_buffer[3] = (uint8_t)((timestamp >> 8) & 0xFF);
    uvc_header_buffer[4] = (uint8_t)((timestamp >> 16) & 0xFF);
    uvc_header_buffer[5] = (uint8_t)((timestamp >> 24) & 0xFF);
    uvc_header_buffer[6] = (UVC_Instance.frame_count & 0x7F) + 1;
    uvc_header_buffer[7] = 0x00;
    uvc_header_buffer[8] = 0x00;
    uvc_header_buffer[9] = 0x00;
    uvc_header_buffer[10] = 0x00;
    uvc_header_buffer[11] = 0x00;

    /* 复制数据到发送缓冲区 */
    memcpy(UVC_Instance.tx_buffer, uvc_header_buffer, 12);
    memcpy(UVC_Instance.tx_buffer + 12, data, size);

    UVC_Instance.tx_length = size + 12;

    /* 标记发送中 */
    UVC_Instance.tx_busy = 1;

    /* 启动USB传输 */
    USBD_LL_Transmit(pdev_uvc, UVC_EP_IN, UVC_Instance.tx_buffer, UVC_Instance.tx_length);

    return HAL_OK;
}

UVC_StateTypeDef UVC_GetState(void)
{
    return UVC_Instance.state;
}

uint32_t UVC_GetFrameCount(void)
{
    return UVC_Instance.frame_count;
}

uint32_t UVC_GetErrorCount(void)
{
    return UVC_Instance.error_count;
}

void UVC_SetVideoFormat(uint16_t width, uint16_t height, uint32_t frame_interval)
{
    UVC_Instance.commit.wWidth = width;
    UVC_Instance.commit.wHeight = height;
    UVC_Instance.commit.dwFrameInterval = frame_interval;
    UVC_Instance.commit.dwMaxVideoFrameBufferSize = width * height * 2;

    memcpy(&UVC_Instance.probe, &UVC_Instance.commit, sizeof(UVC_VS_PROBE_CONTROL));
}

void UVC_GetVideoFormat(uint16_t* width, uint16_t* height, uint32_t* frame_interval)
{
    if (width != NULL)
    {
        *width = UVC_Instance.commit.wWidth;
    }

    if (height != NULL)
    {
        *height = UVC_Instance.commit.wHeight;
    }

    if (frame_interval != NULL)
    {
        *frame_interval = UVC_Instance.commit.dwFrameInterval;
    }
}

void UVC_ProcessVideoData(uint8_t* data, uint32_t size)
{
    if (data == NULL || size == 0)
    {
        return;
    }

    if (UVC_Instance.is_streaming && UVC_Instance.state == UVC_STATE_STREAMING)
    {
        UVC_SendFrame(data, size);
    }
}

static void UVC_FillHeader(uint8_t* header, uint8_t frame_id, uint32_t timestamp)
{
    if (header == NULL)
    {
        return;
    }

    header[0] = 12;
    header[1] = 0x80 | 0x01 | 0x02;
    header[2] = (uint8_t)(timestamp & 0xFF);
    header[3] = (uint8_t)((timestamp >> 8) & 0xFF);
    header[4] = (uint8_t)((timestamp >> 16) & 0xFF);
    header[5] = (uint8_t)((timestamp >> 24) & 0xFF);
    header[6] = frame_id;
    header[7] = 0x00;
    header[8] = 0x00;
    header[9] = 0x00;
    header[10] = 0x00;
    header[11] = 0x00;
}

static void UVC_ProcessProbeCommit(USBD_SetupReqTypedef* req)
{
    uint16_t len = req->wLength;
    uint8_t* data = (uint8_t*)req;

    if (req->bRequest == UVC_VC_REQUEST_GET_LEN)
    {
        data[0] = sizeof(UVC_VS_PROBE_CONTROL);
        data[1] = 0;
    }
    else if (req->bRequest == UVC_VC_REQUEST_GET_INFO)
    {
        data[0] = 0x03;
        data[1] = 0;
    }
    else if (req->bRequest == UVC_VC_REQUEST_GET_DEF)
    {
        if (len > sizeof(UVC_VS_PROBE_CONTROL))
        {
            len = sizeof(UVC_VS_PROBE_CONTROL);
        }
        memset(data, 0, len);
        memcpy(data, &UVC_Instance.commit, len);
    }
    else if (req->bRequest == UVC_VC_REQUEST_GET_MIN)
    {
        if (len > sizeof(UVC_VS_PROBE_CONTROL))
        {
            len = sizeof(UVC_VS_PROBE_CONTROL);
        }
        memset(data, 0, len);
        data[3] = 0x40;
        data[4] = 0x0D;
        data[5] = 0x00;
        data[6] = 0x00;
    }
    else if (req->bRequest == UVC_VC_REQUEST_GET_MAX)
    {
        if (len > sizeof(UVC_VS_PROBE_CONTROL))
        {
            len = sizeof(UVC_VS_PROBE_CONTROL);
        }
        memset(data, 0, len);
        data[3] = 0x80;
        data[4]  = 0x1E;
        data[5] = 0x0F;
        data[6] = 0x00;
    }
    else if (req->bRequest == UVC_VC_REQUEST_GET_RES)
    {
        if (len > sizeof(UVC_VS_PROBE_CONTROL))
        {
            len = sizeof(UVC_VS_PROBE_CONTROL);
        }
        memset(data, 0, len);
    }
    else if (req->bRequest == UVC_VC_REQUEST_GET_CUR)
    {
        if (len > sizeof(UVC_VS_PROBE_CONTROL))
        {
            len = sizeof(UVC_VS_PROBE_CONTROL);
        }
        memcpy(data, &UVC_Instance.probe, len);
    }
    else if (req->bRequest == UVC_VC_REQUEST_SET_CUR)
    {
        if (len > sizeof(UVC_VS_PROBE_CONTROL))
        {
            len = sizeof(UVC_VS_PROBE_CONTROL);
        }
        memcpy(&UVC_Instance.probe, data, len);
    }
}
