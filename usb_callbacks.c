/**
 ******************************************************************************
 * @file    usb_callbacks.c
 * @brief   USB回调函数管理实现
 *
 * 本模块实现USB事件回调的管理：
 * - 管理设备事件回调（连接、断开、配置等）
 * - 管理各功能模块数据回调（UVC、UAC、CDC）
 * - 维护USB连接和配置状态
 * - 实现UVC和UAC流控制逻辑
 ******************************************************************************
 */

#include "usb_callbacks.h"
#include "usbd_conf.h"
#include "usbd_uvc.h"
#include "usbd_uac.h"
#include "app_freertos.h"

/** @brief 未使用参数宏 */
#define UNUSED(x) (void)(x)

/** @brief 设备连接回调指针 */
static USB_DeviceCallback_t connected_callback = NULL;
/** @brief 设备断开回调指针 */
static USB_DeviceCallback_t disconnected_callback = NULL;
/** @brief 设备配置完成回调指针 */
static USB_DeviceCallback_t configured_callback = NULL;
/** @brief 设备挂起回调指针 */
static USB_DeviceCallback_t suspended_callback = NULL;
/** @brief 设备恢复回调指针 */
static USB_DeviceCallback_t resumed_callback = NULL;

/** @brief UVC数据回调指针 */
static USB_DataCallback_t uvc_data_callback = NULL;
/** @brief UAC数据回调指针 */
static USB_DataCallback_t uac_data_callback = NULL;
/** @brief CDC数据回调指针 */
static USB_DataCallback_t cdc_data_callback = NULL;

/** @brief USB连接状态标志 */
static uint8_t usb_connected = 0;
/** @brief USB配置状态标志 */
static uint8_t usb_configured = 0;

/**
 * @brief 初始化USB回调管理模块
 */
void USB_Callbacks_Init(void)
{
    connected_callback = NULL;
    disconnected_callback = NULL;
    configured_callback = NULL;
    suspended_callback = NULL;
    resumed_callback = NULL;

    uvc_data_callback = NULL;
    uac_data_callback = NULL;
    cdc_data_callback = NULL;

    usb_connected = 0;
    usb_configured = 0;
}

/**
 * @brief 设备连接事件回调处理
 * @note 设置连接标志，调用用户回调
 */
void USB_Callbacks_DeviceConnected(void)
{
    usb_connected = 1;

    if (connected_callback != NULL)
    {
        connected_callback();
    }
}

/**
 * @brief 设备断开事件回调处理
 * @note 清除连接和配置标志，调用用户回调
 * @note 停止UVC和UAC流传输
 */
void USB_Callbacks_DeviceDisconnected(void)
{
    usb_connected = 0;
    usb_configured = 0;

    /* 停止视频流 */
    UVC_StopStreaming();
    
    /* 停止音频流 */
    UAC_StopStreaming();

    if (disconnected_callback != NULL)
    {
        disconnected_callback();
    }
}

/**
 * @brief 设备配置完成事件回调处理
 * @note 设置配置标志，调用用户回调
 */
void USB_Callbacks_DeviceConfigured(void)
{
    usb_configured = 1;

    if (configured_callback != NULL)
    {
        configured_callback();
    }
}

/**
 * @brief 设备复位事件回调处理
 * @note 清除配置标志，停止所有流
 */
void USB_Callbacks_DeviceReset(void)
{
    usb_configured = 0;

    /* 停止视频流 */
    UVC_StopStreaming();
    
    /* 停止音频流 */
    UAC_StopStreaming();
}

/**
 * @brief 设备挂起事件回调处理
 * @note 调用用户回调，可用于低功耗处理
 */
void USB_Callbacks_DeviceSuspended(void)
{
    if (suspended_callback != NULL)
    {
        suspended_callback();
    }
}

/**
 * @brief 设备恢复事件回调处理
 * @note 调用用户回调，恢复正常工作模式
 */
void USB_Callbacks_DeviceResumed(void)
{
    if (resumed_callback != NULL)
    {
        resumed_callback();
    }
}

/**
 * @brief 设置设备连接回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetConnectedCallback(USB_DeviceCallback_t callback)
{
    connected_callback = callback;
}

/**
 * @brief 设置设备断开回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetDisconnectedCallback(USB_DeviceCallback_t callback)
{
    disconnected_callback = callback;
}

/**
 * @brief 设置设备配置完成回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetConfiguredCallback(USB_DeviceCallback_t callback)
{
    configured_callback = callback;
}

/**
 * @brief 设置设备挂起回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetSuspendedCallback(USB_DeviceCallback_t callback)
{
    suspended_callback = callback;
}

/**
 * @brief 设置设备恢复回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetResumedCallback(USB_DeviceCallback_t callback)
{
    resumed_callback = callback;
}

/**
 * @brief 设置UVC数据回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetUVCDataCallback(USB_DataCallback_t callback)
{
    uvc_data_callback = callback;
}

/**
 * @brief 设置UAC数据回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetUACDataCallback(USB_DataCallback_t callback)
{
    uac_data_callback = callback;
}

/**
 * @brief 设置CDC数据回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetCDCDataCallback(USB_DataCallback_t callback)
{
    cdc_data_callback = callback;
}

/**
 * @brief 检查设备是否已连接
 * @return 1-已连接，0-未连接
 */
uint8_t USB_Callbacks_IsConnected(void)
{
    return usb_connected;
}

/**
 * @brief 检查设备是否已配置
 * @return 1-已配置，0-未配置
 */
uint8_t USB_Callbacks_IsConfigured(void)
{
    return usb_configured;
}

/**
 * @brief UVC流启动事件回调处理
 * @note 启动摄像头采集任务
 */
void USB_Callbacks_UVC_StreamingStarted(void)
{
    /* 启动UVC视频流 */
    if (UVC_StartStreaming() == HAL_OK)
    {
        if (uvc_data_callback != NULL)
        {
            uvc_data_callback(NULL, 0);
        }
    }
}

/**
 * @brief UVC流停止事件回调处理
 * @note 停止摄像头采集任务
 */
void USB_Callbacks_UVC_StreamingStopped(void)
{
    /* 停止UVC视频流 */
    UVC_StopStreaming();
}

/**
 * @brief UAC流启动事件回调处理
 * @note 启动音频采集任务
 */
void USB_Callbacks_UAC_StreamingStarted(void)
{
    /* 启动UAC音频流 */
    if (UAC_StartStreaming() == HAL_OK)
    {
        if (uac_data_callback != NULL)
        {
            uac_data_callback(NULL, 0);
        }
    }
}

/**
 * @brief UAC流停止事件回调处理
 * @note 停止音频采集任务
 */
void USB_Callbacks_UAC_StreamingStopped(void)
{
    /* 停止UAC音频流 */
    UAC_StopStreaming();
}

/**
 * @brief CDC数据接收回调处理
 * @param data 接收到的数据指针
 * @param length 数据长度
 * @note 处理CDC接收到的数据
 */
void USB_Callbacks_CDC_DataReceived(uint8_t* data, uint32_t length)
{
    if (cdc_data_callback != NULL)
    {
        cdc_data_callback(data, length);
    }
}

/**
 * @brief 获取UVC流状态
 * @return UVC流状态
 */
UVC_StateTypeDef USB_Callbacks_UVC_GetState(void)
{
    return UVC_GetState();
}

/**
 * @brief 获取UAC流状态
 * @return UAC流状态
 */
UAC_StateTypeDef USB_Callbacks_UAC_GetState(void)
{
    return UAC_GetState();
}
