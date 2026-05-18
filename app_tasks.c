#include "app_tasks.h"
#include "buffers.h"
#include "main.h"
#include "stm32u5xx_hal.h"

extern DCMI_HandleTypeDef hdcmi;
extern SAI_HandleTypeDef hsai_BlockA1;

void StartCameraTask(void *argument)
{
    (void)argument;

    CameraDoubleBuffer_Init();

    if (HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_CONTINUOUS,
                           (uint32_t)cameraBuffer.data[cameraBuffer.writeIndex],
                           cameraBuffer.frameSize / 4) != HAL_OK)
    {
        Error_Handler();
    }

    for (;;)
    {
        if (osSemaphoreAcquire(cameraBuffer.semReady, osWaitForever) == osOK)
        {
            uint8_t readIdx = cameraBuffer.readIndex;
            cameraBuffer.state[readIdx] = BUFFER_PROCESSING;

            if (osSemaphoreAcquire(cameraBuffer.semDone, osWaitForever) == osOK)
            {
                cameraBuffer.state[readIdx] = BUFFER_EMPTY;
            }
        }
    }
}

void StartAudioTask(void *argument)
{
    (void)argument;

    AudioDoubleBuffer_Init();

    if (HAL_SAI_Receive_DMA(&hsai_BlockA1, audioBuffer.data[audioBuffer.writeIndex],
                             audioBuffer.frameSize / 2) != HAL_OK)
    {
        Error_Handler();
    }

    for (;;)
    {
        if (osSemaphoreAcquire(audioBuffer.semReady, osWaitForever) == osOK)
        {
            uint8_t readIdx = audioBuffer.readIndex;
            audioBuffer.state[readIdx] = BUFFER_PROCESSING;

            if (osSemaphoreAcquire(audioBuffer.semDone, osWaitForever) == osOK)
            {
                audioBuffer.state[readIdx] = BUFFER_EMPTY;
            }
        }
    }
}

void StartUSBTask(void *argument)
{
    (void)argument;

    RingBuffer_Init(&cdcTxBuffer, cdcTxBufferData, CDC_BUFFER_SIZE);
    RingBuffer_Init(&cdcRxBuffer, cdcRxBufferData, CDC_BUFFER_SIZE);

    for (;;)
    {
        osDelay(10);
    }
}

void StartIMUTask(void *argument)
{
    (void)argument;

    for (;;)
    {
        osDelay(10);
    }
}

void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *hdcmi)
{
    if (hdcmi->Instance == DCMI)
    {
        uint8_t currentIdx = cameraBuffer.writeIndex;

        cameraBuffer.state[currentIdx] = BUFFER_FULL;

        cameraBuffer.writeIndex = 1 - cameraBuffer.writeIndex;
        cameraBuffer.readIndex = 1 - cameraBuffer.readIndex;

        if (HAL_DCMI_Start_DMA(hdcmi, DCMI_MODE_CONTINUOUS,
                                (uint32_t)cameraBuffer.data[cameraBuffer.writeIndex],
                                cameraBuffer.frameSize / 4) == HAL_OK)
        {
            osSemaphoreRelease(cameraBuffer.semReady);
        }
    }
}

void HAL_SAI_RxCpltCallback(SAI_HandleTypeDef *hsai)
{
    if (hsai->Instance == SAI1_Block_A)
    {
        uint8_t currentIdx = audioBuffer.writeIndex;

        audioBuffer.state[currentIdx] = BUFFER_FULL;

        audioBuffer.writeIndex = 1 - audioBuffer.writeIndex;
        audioBuffer.readIndex = 1 - audioBuffer.readIndex;

        if (HAL_SAI_Receive_DMA(&hsai_BlockA1, audioBuffer.data[audioBuffer.writeIndex],
                                 audioBuffer.frameSize / 2) == HAL_OK)
        {
            osSemaphoreRelease(audioBuffer.semReady);
        }
    }
}
