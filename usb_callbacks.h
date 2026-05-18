#ifndef USB_CALLBACKS_H
#define USB_CALLBACKS_H

#include "stdint.h"

typedef void (*USB_DeviceCallback_t)(void);
typedef void (*USB_DataCallback_t)(uint8_t* data, uint32_t length);

void USB_Callbacks_Init(void);

void USB_Callbacks_DeviceConnected(void);
void USB_Callbacks_DeviceDisconnected(void);
void USB_Callbacks_DeviceConfigured(void);
void USB_Callbacks_DeviceReset(void);
void USB_Callbacks_DeviceSuspended(void);
void USB_Callbacks_DeviceResumed(void);

void USB_Callbacks_SetConnectedCallback(USB_DeviceCallback_t callback);
void USB_Callbacks_SetDisconnectedCallback(USB_DeviceCallback_t callback);
void USB_Callbacks_SetConfiguredCallback(USB_DeviceCallback_t callback);
void USB_Callbacks_SetSuspendedCallback(USB_DeviceCallback_t callback);
void USB_Callbacks_SetResumedCallback(USB_DeviceCallback_t callback);

void USB_Callbacks_SetUVCDataCallback(USB_DataCallback_t callback);
void USB_Callbacks_SetUACDataCallback(USB_DataCallback_t callback);
void USB_Callbacks_SetCDCDataCallback(USB_DataCallback_t callback);

uint8_t USB_Callbacks_IsConnected(void);
uint8_t USB_Callbacks_IsConfigured(void);

void USB_Callbacks_UVC_StreamingStarted(void);
void USB_Callbacks_UVC_StreamingStopped(void);
void USB_Callbacks_UAC_StreamingStarted(void);
void USB_Callbacks_UAC_StreamingStopped(void);

#endif
