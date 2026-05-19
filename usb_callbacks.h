/**
 ******************************************************************************
 * @file    usb_callbacks.h
 * @brief   USB回调函数管理头文件
 *
 * 本模块提供USB事件回调管理，包括：
 * - 设备连接/断开/配置/复位/挂起/恢复事件
 * - UVC视频流启动/停止事件
 * - UAC音频流启动/停止事件
 * - 各功能模块数据回调
 ******************************************************************************
 */

#ifndef USB_CALLBACKS_H
#define USB_CALLBACKS_H

#include "stdint.h"
#include "usbd_uvc.h"
#include "usbd_uac.h"

/**
 * @brief USB设备事件回调函数类型（无参数）
 */
typedef void (*USB_DeviceCallback_t)(void);

/**
 * @brief USB数据回调函数类型
 * @param data 数据指针
 * @param length 数据长度
 */
typedef void (*USB_DataCallback_t)(uint8_t* data, uint32_t length);

/**
 * @brief 初始化USB回调管理模块
 * @note 清零所有回调指针和状态标志
 */
void USB_Callbacks_Init(void);

/**
 * @brief 设备连接事件回调（内部调用）
 */
void USB_Callbacks_DeviceConnected(void);

/**
 * @brief 设备断开事件回调（内部调用）
 */
void USB_Callbacks_DeviceDisconnected(void);

/**
 * @brief 设备配置完成事件回调（内部调用）
 */
void USB_Callbacks_DeviceConfigured(void);

/**
 * @brief 设备复位事件回调（内部调用）
 */
void USB_Callbacks_DeviceReset(void);

/**
 * @brief 设备挂起事件回调（内部调用）
 */
void USB_Callbacks_DeviceSuspended(void);

/**
 * @brief 设备恢复事件回调（内部调用）
 */
void USB_Callbacks_DeviceResumed(void);

/**
 * @brief 设置设备连接回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetConnectedCallback(USB_DeviceCallback_t callback);

/**
 * @brief 设置设备断开回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetDisconnectedCallback(USB_DeviceCallback_t callback);

/**
 * @brief 设置设备配置完成回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetConfiguredCallback(USB_DeviceCallback_t callback);

/**
 * @brief 设置设备挂起回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetSuspendedCallback(USB_DeviceCallback_t callback);

/**
 * @brief 设置设备恢复回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetResumedCallback(USB_DeviceCallback_t callback);

/**
 * @brief 设置UVC数据回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetUVCDataCallback(USB_DataCallback_t callback);

/**
 * @brief 设置UAC数据回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetUACDataCallback(USB_DataCallback_t callback);

/**
 * @brief 设置CDC数据回调
 * @param callback 回调函数指针
 */
void USB_Callbacks_SetCDCDataCallback(USB_DataCallback_t callback);

/**
 * @brief 检查设备是否已连接
 * @return 1-已连接，0-未连接
 */
uint8_t USB_Callbacks_IsConnected(void);

/**
 * @brief 检查设备是否已配置
 * @return 1-已配置，0-未配置
 */
uint8_t USB_Callbacks_IsConfigured(void);

/**
 * @brief UVC流启动事件回调
 */
void USB_Callbacks_UVC_StreamingStarted(void);

/**
 * @brief UVC流停止事件回调
 */
void USB_Callbacks_UVC_StreamingStopped(void);

/**
 * @brief UAC流启动事件回调
 */
void USB_Callbacks_UAC_StreamingStarted(void);

/**
 * @brief UAC流停止事件回调
 */
void USB_Callbacks_UAC_StreamingStopped(void);

/**
 * @brief CDC数据接收回调处理
 * @param data 接收到的数据指针
 * @param length 数据长度
 */
void USB_Callbacks_CDC_DataReceived(uint8_t* data, uint32_t length);

/**
 * @brief 获取UVC流状态
 * @return UVC流状态
 */
UVC_StateTypeDef USB_Callbacks_UVC_GetState(void);

/**
 * @brief 获取UAC流状态
 * @return UAC流状态
 */
UAC_StateTypeDef USB_Callbacks_UAC_GetState(void);

#endif
