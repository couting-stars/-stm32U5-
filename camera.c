#include "camera.h"
#include "ov5640.h"
#include "buffers.h"

#define UNUSED(x) (void)(x)

static uint8_t camera_buffer0[CAMERA_DOUBLE_BUFFER_SIZE];
static uint8_t camera_buffer1[CAMERA_DOUBLE_BUFFER_SIZE];

static Camera_HandleTypeDef hcamera;
static Camera_Callbacks_t camera_callbacks;

static void (*frame_callback)(uint8_t* buffer, uint32_t size) = NULL;
static void (*error_callback)(uint32_t error) = NULL;

static CameraDoubleBuffer_t cameraDoubleBuffer;

HAL_StatusTypeDef CAMERA_Init(DCMI_HandleTypeDef* hdcmi, DMA_HandleTypeDef* hdma_dcmi)
{
    if (hdcmi == NULL || hdma_dcmi == NULL)
    {
        return HAL_ERROR;
    }

    memset(&hcamera, 0, sizeof(Camera_HandleTypeDef));

    hcamera.hdcmi = hdcmi;
    hcamera.hdma_dcmi = hdma_dcmi;
    hcamera.state = CAMERA_STATE_INIT;

    hcamera.buffer.buffer0 = camera_buffer0;
    hcamera.buffer.buffer1 = camera_buffer1;
    hcamera.buffer.buffer_size = CAMERA_DOUBLE_BUFFER_SIZE;
    hcamera.buffer.frame_size = 0;
    hcamera.buffer.active_buffer = 0;
    hcamera.buffer.frame_ready = 0;
    hcamera.buffer.capture_in_progress = 0;

    CameraDoubleBuffer_Init();

    if (OV5640_Init() != HAL_OK)
    {
        hcamera.state = CAMERA_STATE_ERROR;
        return HAL_ERROR;
    }

    OV5640_Set_JPEG_Mode();
    OV5640_Set_Resolution(OV5640_640x480);

    hcamera.video_mode.width = 640;
    hcamera.video_mode.height = 480;
    hcamera.video_mode.pixel_clock = 24000000;
    hcamera.video_mode.fps = 30;
    hcamera.video_mode.format = CAMERA_FORMAT_JPEG;

    hcamera.state = CAMERA_STATE_IDLE;
    hcamera.is_initialized = 1;
    hcamera.frame_count = 0;
    hcamera.error_count = 0;

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_DeInit(void)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    HAL_DCMI_Stop(hcamera.hdcmi);
    HAL_DMA_Abort(hcamera.hdma_dcmi);

    OV5640_DeInit();

    hcamera.state = CAMERA_STATE_UNINIT;
    hcamera.is_initialized = 0;

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_StartStreaming(void)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    if (hcamera.state != CAMERA_STATE_IDLE &&
        hcamera.state != CAMERA_STATE_PAUSED)
    {
        return HAL_ERROR;
    }

    hcamera.buffer.active_buffer = 0;
    hcamera.buffer.frame_ready = 0;
    hcamera.buffer.capture_in_progress = 1;

    if (HAL_DCMI_Start_DMA(hcamera.hdcmi,
                            DCMI_MODE_SNAPSHOT,
                            (uint32_t)camera_buffer0,
                            CAMERA_DOUBLE_BUFFER_SIZE / 4) != HAL_OK)
    {
        hcamera.error_count++;
        return HAL_ERROR;
    }

    hcamera.state = CAMERA_STATE_STREAMING;

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_StopStreaming(void)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    HAL_DCMI_Stop(hcamera.hdcmi);
    HAL_DMA_Abort(hcamera.hdma_dcmi);

    hcamera.buffer.capture_in_progress = 0;
    hcamera.state = CAMERA_STATE_IDLE;

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_PauseStreaming(void)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    if (hcamera.state != CAMERA_STATE_STREAMING)
    {
        return HAL_ERROR;
    }

    HAL_DCMI_Suspend(hcamera.hdcmi);

    hcamera.state = CAMERA_STATE_PAUSED;

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_ResumeStreaming(void)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    if (hcamera.state != CAMERA_STATE_PAUSED)
    {
        return HAL_ERROR;
    }

    HAL_DCMI_Resume(hcamera.hdcmi);

    hcamera.state = CAMERA_STATE_STREAMING;

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_SetVideoMode(Camera_VideoMode_t* mode)
{
    if (mode == NULL || !hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Set_Resolution((OV5640_Resolution_t)mode->width);

    if (mode->format == CAMERA_FORMAT_JPEG)
    {
        OV5640_Set_JPEG_Mode();
    }
    else if (mode->format == CAMERA_FORMAT_RGB565)
    {
        OV5640_Set_RGB565_Mode();
    }
    else if (mode->format == CAMERA_FORMAT_YUV422)
    {
        OV5640_Set_YUV422_Mode();
    }

    memcpy(&hcamera.video_mode, mode, sizeof(Camera_VideoMode_t));

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_GetVideoMode(Camera_VideoMode_t* mode)
{
    if (mode == NULL)
    {
        return HAL_ERROR;
    }

    memcpy(mode, &hcamera.video_mode, sizeof(Camera_VideoMode_t));

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_SetResolution(Camera_Resolution_t res)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Set_Resolution((OV5640_Resolution_t)res);

    switch (res)
    {
        case CAMERA_RES_320x240:
            hcamera.video_mode.width = 320;
            hcamera.video_mode.height = 240;
            break;
        case CAMERA_RES_640x480:
            hcamera.video_mode.width = 640;
            hcamera.video_mode.height = 480;
            break;
        case CAMERA_RES_800x480:
            hcamera.video_mode.width = 800;
            hcamera.video_mode.height = 480;
            break;
        case CAMERA_RES_1024x768:
            hcamera.video_mode.width = 1024;
            hcamera.video_mode.height = 768;
            break;
        case CAMERA_RES_1280x720:
            hcamera.video_mode.width = 1280;
            hcamera.video_mode.height = 720;
            break;
        case CAMERA_RES_1920x1080:
            hcamera.video_mode.width = 1920;
            hcamera.video_mode.height = 1080;
            break;
        default:
            return HAL_ERROR;
    }

    return HAL_OK;
}

Camera_Resolution_t CAMERA_GetResolution(void)
{
    if (!hcamera.is_initialized)
    {
        return CAMERA_RES_640x480;
    }

    if (hcamera.video_mode.width == 320)
        return CAMERA_RES_320x240;
    else if (hcamera.video_mode.width == 640)
        return CAMERA_RES_640x480;
    else if (hcamera.video_mode.width == 800)
        return CAMERA_RES_800x480;
    else if (hcamera.video_mode.width == 1024)
        return CAMERA_RES_1024x768;
    else if (hcamera.video_mode.width == 1280)
        return CAMERA_RES_1280x720;
    else if (hcamera.video_mode.width == 1920)
        return CAMERA_RES_1920x1080;

    return CAMERA_RES_640x480;
}

HAL_StatusTypeDef CAMERA_SetFormat(Camera_Format_t format)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    switch (format)
    {
        case CAMERA_FORMAT_JPEG:
            OV5640_Set_JPEG_Mode();
            break;
        case CAMERA_FORMAT_RGB565:
            OV5640_Set_RGB565_Mode();
            break;
        case CAMERA_FORMAT_YUV422:
            OV5640_Set_YUV422_Mode();
            break;
        default:
            return HAL_ERROR;
    }

    hcamera.video_mode.format = format;

    return HAL_OK;
}

Camera_Format_t CAMERA_GetFormat(void)
{
    if (!hcamera.is_initialized)
    {
        return CAMERA_FORMAT_JPEG;
    }

    return hcamera.video_mode.format;
}

HAL_StatusTypeDef CAMERA_SetFrameRate(uint8_t fps)
{
    if (!hcamera.is_initialized || fps == 0 || fps > 60)
    {
        return HAL_ERROR;
    }

    hcamera.video_mode.fps = fps;

    OV5640_Set_Frame_Rate(fps);

    return HAL_OK;
}

uint8_t CAMERA_GetFrameRate(void)
{
    if (!hcamera.is_initialized)
    {
        return 30;
    }

    return hcamera.video_mode.fps;
}

HAL_StatusTypeDef CAMERA_SetExposure(uint16_t exposure)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    return OV5640_Set_Exposure(exposure);
}

HAL_StatusTypeDef CAMERA_SetBrightness(uint8_t brightness)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    return OV5640_Set_Brightness(brightness);
}

HAL_StatusTypeDef CAMERA_SetContrast(uint8_t contrast)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    return OV5640_Set_Contrast(contrast);
}

HAL_StatusTypeDef CAMERA_SetSaturation(uint8_t saturation)
{
    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    return OV5640_Set_Saturation(saturation);
}

uint32_t CAMERA_GetFrameCount(void)
{
    return hcamera.frame_count;
}

uint32_t CAMERA_GetErrorCount(void)
{
    return hcamera.error_count;
}

Camera_State_t CAMERA_GetState(void)
{
    return hcamera.state;
}

uint8_t* CAMERA_GetReadyBuffer(void)
{
    if (hcamera.buffer.frame_ready)
    {
        return hcamera.buffer.ready_buffer;
    }

    return NULL;
}

uint32_t CAMERA_GetReadyFrameSize(void)
{
    if (hcamera.buffer.frame_ready)
    {
        return hcamera.buffer.frame_size;
    }

    return 0;
}

HAL_StatusTypeDef CAMERA_ReleaseBuffer(void)
{
    hcamera.buffer.frame_ready = 0;

    return HAL_OK;
}

void CAMERA_RegisterFrameCallback(void (*callback)(uint8_t*, uint32_t))
{
    frame_callback = callback;
}

void CAMERA_RegisterErrorCallback(void (*callback)(uint32_t))
{
    error_callback = callback;
}

void CAMERA_DCMI_IRQHandler(void)
{
    HAL_DCMI_IRQHandler(hcamera.hdcmi);
}

void CAMERA_DMA_IRQHandler(void)
{
    HAL_DMA_IRQHandler(hcamera.hdma_dcmi);
}

HAL_StatusTypeDef CAMERA_CaptureFrame(uint8_t* buffer, uint32_t timeout)
{
    UNUSED(buffer);
    UNUSED(timeout);

    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef CAMERA_CaptureToBuffer(uint8_t buffer_index)
{
    UNUSED(buffer_index);

    if (!hcamera.is_initialized)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

void HAL_DCMI_VsyncCallback(DCMI_HandleTypeDef* hdcmi)
{
    UNUSED(hdcmi);
}

void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef* hdcmi)
{
    UNUSED(hdcmi);

    hcamera.frame_count++;
    hcamera.buffer.frame_ready = 1;
    hcamera.buffer.frame_size = CAMERA_DOUBLE_BUFFER_SIZE;

    if (frame_callback != NULL)
    {
        uint8_t* buffer = (hcamera.buffer.active_buffer == 0) ?
                          camera_buffer1 : camera_buffer0;
        frame_callback(buffer, hcamera.buffer.frame_size);
    }

    hcamera.buffer.active_buffer = (hcamera.buffer.active_buffer == 0) ? 1 : 0;
}

void HAL_DCMI_ErrorCallback(DCMI_HandleTypeDef* hdcmi)
{
    UNUSED(hdcmi);

    hcamera.error_count++;

    if (error_callback != NULL)
    {
        error_callback(hcamera.error_count);
    }
}

void HAL_DCMI_MspInit(DCMI_HandleTypeDef* hdcmi)
{
    UNUSED(hdcmi);
}

void HAL_DCMI_MspDeInit(DCMI_HandleTypeDef* hdcmi)
{
    UNUSED(hdcmi);
}

CameraDoubleBuffer_t* CAMERA_GetDoubleBuffer(void)
{
    return &cameraDoubleBuffer;
}
