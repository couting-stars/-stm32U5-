/**
 ******************************************************************************
 * @file    usbd_uac.c
 * @brief   USB UAC（音频类）驱动实现
 *
 * 本文件实现了USB音频类驱动，支持音频流传输
 *
 * @note
 * - 支持音频采样和播放
 * - 实现音量控制和静音功能
 * - 支持音频格式配置
 * - 实现标准UAC请求处理
 ******************************************************************************
 */

#include "usbd_uac.h"
#include "buffers.h"

#define UNUSED(x) (void)(x)

/** @brief UAC实例状态结构体 */
static UAC_InstanceTypeDef UAC_Instance;

/** @brief USB设备句柄指针 */
USBD_HandleTypeDef* pdev_uac = NULL;

/** @brief 处理特征单元请求 */
static void UAC_ProcessFeatureUnit(USBD_SetupReqTypedef* req);

/**
 * @brief 初始化UAC接口
 * @param pdev USB设备句柄指针
 * @return USB状态码
 */
USBD_StatusTypeDef USBD_UAC_Init(USBD_HandleTypeDef* pdev)
{
    if (pdev == NULL)
    {
        return USBD_INVALID_PARAMETER;
    }

    pdev_uac = pdev;

    memset(&UAC_Instance, 0, sizeof(UAC_InstanceTypeDef));

    UAC_Instance.state = UAC_STATE_INIT;
    UAC_Instance.current_alternate = 0;
    UAC_Instance.is_streaming = 0;
    UAC_Instance.sample_count = 0;
    UAC_Instance.error_count = 0;
    UAC_Instance.volume = 0x0100;
    UAC_Instance.mute = 0;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UAC_DeInit(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);

    UAC_Instance.state = UAC_STATE_UNINIT;
    UAC_Instance.is_streaming = 0;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UAC_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    UNUSED(pdev);

    uint8_t entity_id = (uint8_t)(req->wIndex >> 8);
    uint8_t interface = (uint8_t)(req->wIndex & 0xFF);

    if (entity_id == UAC_FEATURE_UNIT_ID)
    {
        UAC_ProcessFeatureUnit(req);
    }
    else if (interface == 0 && entity_id == 0)
    {
        switch (req->bRequest)
        {
            case UAC_FU_REQUEST_SET_CUR:
            case UAC_FU_REQUEST_GET_CUR:
            case UAC_FU_REQUEST_GET_MIN:
            case UAC_FU_REQUEST_GET_MAX:
            case UAC_FU_REQUEST_GET_RES:
                UAC_ProcessFeatureUnit(req);
                break;

            default:
                return USBD_FAIL;
        }
    }

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UAC_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);

    /* 传输完成，清除发送忙标志 */
    UAC_Instance.tx_busy = 0;
    UAC_Instance.tx_length = 0;

    return USBD_OK;
}

USBD_StatusTypeDef USBD_UAC_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);
    return USBD_OK;
}

uint8_t USBD_UAC_GetInterface(void)
{
    return UAC_Instance.current_alternate;
}

void USBD_UAC_SetInterface(USBD_HandleTypeDef* pdev, uint8_t interface)
{
    UNUSED(pdev);

    if (interface == 0)
    {
        UAC_Instance.is_streaming = 0;
        UAC_Instance.state = UAC_STATE_IDLE;
    }
    else if (interface == 1)
    {
        UAC_Instance.is_streaming = 1;
        UAC_Instance.state = UAC_STATE_STREAMING;
    }
}

HAL_StatusTypeDef UAC_StartStreaming(void)
{
    if (UAC_Instance.state != UAC_STATE_IDLE &&
        UAC_Instance.state != UAC_STATE_PAUSED)
    {
        return HAL_ERROR;
    }

    UAC_Instance.is_streaming = 1;
    UAC_Instance.state = UAC_STATE_STREAMING;

    return HAL_OK;
}

HAL_StatusTypeDef UAC_StopStreaming(void)
{
    UAC_Instance.is_streaming = 0;
    UAC_Instance.state = UAC_STATE_IDLE;

    return HAL_OK;
}

HAL_StatusTypeDef UAC_PauseStreaming(void)
{
    if (UAC_Instance.state != UAC_STATE_STREAMING)
    {
        return HAL_ERROR;
    }

    UAC_Instance.state = UAC_STATE_PAUSED;

    return HAL_OK;
}

HAL_StatusTypeDef UAC_ResumeStreaming(void)
{
    if (UAC_Instance.state != UAC_STATE_PAUSED)
    {
        return HAL_ERROR;
    }

    UAC_Instance.state = UAC_STATE_STREAMING;

    return HAL_OK;
}

HAL_StatusTypeDef UAC_SendAudioData(int16_t* data, uint32_t sample_count)
{
    if (data == NULL || sample_count == 0)
    {
        return HAL_ERROR;
    }

    if (!UAC_Instance.is_streaming || UAC_Instance.state != UAC_STATE_STREAMING)
    {
        return HAL_ERROR;
    }

    /* 检查端点是否忙碌 */
    if (UAC_Instance.tx_busy)
    {
        return HAL_BUSY;
    }

    uint32_t bytes_to_send = sample_count * sizeof(int16_t);

    if (bytes_to_send > UAC_MAX_PAYLOAD_SIZE)
    {
        bytes_to_send = UAC_MAX_PAYLOAD_SIZE;
    }

    if (UAC_Instance.mute)
    {
        memset(UAC_Instance.tx_buffer, 0, bytes_to_send);
    }
    else
    {
        memcpy(UAC_Instance.tx_buffer, data, bytes_to_send);
    }

    UAC_Instance.tx_length = bytes_to_send;

    /* 标记发送中 */
    UAC_Instance.tx_busy = 1;

    USBD_LL_Transmit(pdev_uac, UAC_EP_IN, UAC_Instance.tx_buffer, UAC_Instance.tx_length);

    UAC_Instance.sample_count += sample_count;

    return HAL_OK;
}

HAL_StatusTypeDef UAC_SendAudioDataMono(int16_t mono_data)
{
    return UAC_SendAudioData(&mono_data, 1);
}

UAC_StateTypeDef UAC_GetState(void)
{
    return UAC_Instance.state;
}

uint32_t UAC_GetSampleCount(void)
{
    return UAC_Instance.sample_count;
}

uint32_t UAC_GetErrorCount(void)
{
    return UAC_Instance.error_count;
}

void UAC_SetVolume(uint16_t volume)
{
    UAC_Instance.volume = volume;
}

uint16_t UAC_GetVolume(void)
{
    return UAC_Instance.volume;
}

void UAC_SetMute(uint8_t mute)
{
    UAC_Instance.mute = mute ? 1 : 0;
}

uint8_t UAC_GetMute(void)
{
    return UAC_Instance.mute;
}

void UAC_ProcessAudioData(int16_t* data, uint32_t sample_count)
{
    if (data == NULL || sample_count == 0)
    {
        return;
    }

    if (UAC_Instance.is_streaming && UAC_Instance.state == UAC_STATE_STREAMING)
    {
        UAC_SendAudioData(data, sample_count);
    }
}

static void UAC_ProcessFeatureUnit(USBD_SetupReqTypedef* req)
{
    uint16_t len = req->wLength;
    uint8_t* data = (uint8_t*)req;
    uint8_t control_selector = (uint8_t)(req->wValue >> 8);

    if (control_selector == UAC_MUTE_CONTROL)
    {
        if (req->bRequest == UAC_FU_REQUEST_GET_CUR)
        {
            data[0] = UAC_Instance.mute;
            data[1] = 0;
        }
        else if (req->bRequest == UAC_FU_REQUEST_GET_MIN)
        {
            data[0] = 0;
            data[1] = 0;
        }
        else if (req->bRequest == UAC_FU_REQUEST_GET_MAX)
        {
            data[0] = 1;
            data[1] = 0;
        }
        else if (req->bRequest == UAC_FU_REQUEST_GET_RES)
        {
            data[0] = 1;
            data[1] = 0;
        }
        else if (req->bRequest == UAC_FU_REQUEST_SET_CUR)
        {
            UAC_Instance.mute = data[0] ? 1 : 0;
        }
    }
    else if (control_selector == UAC_VOLUME_CONTROL)
    {
        if (req->bRequest == UAC_FU_REQUEST_GET_CUR)
        {
            data[0] = (uint8_t)(UAC_Instance.volume & 0xFF);
            data[1] = (uint8_t)((UAC_Instance.volume >> 8) & 0xFF);
        }
        else if (req->bRequest == UAC_FU_REQUEST_GET_MIN)
        {
            data[0] = 0x00;
            data[1] = 0x00;
        }
        else if (req->bRequest == UAC_FU_REQUEST_GET_MAX)
        {
            data[0] = 0xFF;
            data[1] = 0x00;
        }
        else if (req->bRequest == UAC_FU_REQUEST_GET_RES)
        {
            data[0] = 0x01;
            data[1] = 0x00;
        }
        else if (req->bRequest == UAC_FU_REQUEST_SET_CUR)
        {
            UAC_Instance.volume = (uint16_t)(data[0] | (data[1] << 8));
        }
    }
}
