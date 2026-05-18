#include "usb_callbacks.h"
#include "usbd_conf.h"
#include "app_freertos.h"

#define UNUSED(x) (void)(x)

static USB_DeviceCallback_t connected_callback = NULL;
static USB_DeviceCallback_t disconnected_callback = NULL;
static USB_DeviceCallback_t configured_callback = NULL;
static USB_DeviceCallback_t suspended_callback = NULL;
static USB_DeviceCallback_t resumed_callback = NULL;

static USB_DataCallback_t uvc_data_callback = NULL;
static USB_DataCallback_t uac_data_callback = NULL;
static USB_DataCallback_t cdc_data_callback = NULL;

static uint8_t usb_connected = 0;
static uint8_t usb_configured = 0;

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

void USB_Callbacks_DeviceConnected(void)
{
    usb_connected = 1;

    if (connected_callback != NULL)
    {
        connected_callback();
    }
}

void USB_Callbacks_DeviceDisconnected(void)
{
    usb_connected = 0;
    usb_configured = 0;

    if (disconnected_callback != NULL)
    {
        disconnected_callback();
    }
}

void USB_Callbacks_DeviceConfigured(void)
{
    usb_configured = 1;

    if (configured_callback != NULL)
    {
        configured_callback();
    }
}

void USB_Callbacks_DeviceReset(void)
{
    usb_configured = 0;
}

void USB_Callbacks_DeviceSuspended(void)
{
    if (suspended_callback != NULL)
    {
        suspended_callback();
    }
}

void USB_Callbacks_DeviceResumed(void)
{
    if (resumed_callback != NULL)
    {
        resumed_callback();
    }
}

void USB_Callbacks_SetConnectedCallback(USB_DeviceCallback_t callback)
{
    connected_callback = callback;
}

void USB_Callbacks_SetDisconnectedCallback(USB_DeviceCallback_t callback)
{
    disconnected_callback = callback;
}

void USB_Callbacks_SetConfiguredCallback(USB_DeviceCallback_t callback)
{
    configured_callback = callback;
}

void USB_Callbacks_SetSuspendedCallback(USB_DeviceCallback_t callback)
{
    suspended_callback = callback;
}

void USB_Callbacks_SetResumedCallback(USB_DeviceCallback_t callback)
{
    resumed_callback = callback;
}

void USB_Callbacks_SetUVCDataCallback(USB_DataCallback_t callback)
{
    uvc_data_callback = callback;
}

void USB_Callbacks_SetUACDataCallback(USB_DataCallback_t callback)
{
    uac_data_callback = callback;
}

void USB_Callbacks_SetCDCDataCallback(USB_DataCallback_t callback)
{
    cdc_data_callback = callback;
}

uint8_t USB_Callbacks_IsConnected(void)
{
    return usb_connected;
}

uint8_t USB_Callbacks_IsConfigured(void)
{
    return usb_configured;
}

void USB_Callbacks_UVC_StreamingStarted(void)
{
    UNUSED(uvc_data_callback);
}

void USB_Callbacks_UVC_StreamingStopped(void)
{
}

void USB_Callbacks_UAC_StreamingStarted(void)
{
}

void USB_Callbacks_UAC_StreamingStopped(void)
{
}
