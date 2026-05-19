/**
 ******************************************************************************
 * @file    usbd_conf.c
 * @brief   USB复合设备配置和初始化实现
 *
 * 本文件实现了USB复合设备（UVC+UAC+CDC）的驱动配置
 *
 * @note
 * - 实现了UVC（视频）、UAC（音频）、CDC（虚拟串口）复合设备
 * - 包含USB设备的初始化、设置、数据传输回调
 * - 配置了端点和描述符
 ******************************************************************************
 */

#include "usbd_conf.h"
#include "usbd_descriptor.h"
#include "usbd_uvc.h"
#include "usbd_uac.h"
#include "usbd_cdc.h"
#include "usb_callbacks.h"

/** @brief USB PCD外设句柄 */
PCD_HandleTypeDef hpcd_USB_OTG_FS;

/** @brief USB设备句柄 */
USBD_HandleTypeDef hUsbDeviceFS;

/** @brief USB设备初始化回调函数 */
static uint8_t USBD_Init(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t USBD_DeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t USBD_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req);
static uint8_t USBD_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t USBD_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t USBD_SOF(USBD_HandleTypeDef* pdev);
static uint8_t USBD_Reset(USBD_HandleTypeDef* pdev, uint8_t cfgidx);
static uint8_t USBD_IsoINIncomplete(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t USBD_IsoOUTIncomplete(USBD_HandleTypeDef* pdev, uint8_t epnum);
static uint8_t* USBD_GetFSCfgDesc(uint16_t* length);
static uint8_t* USBD_GetDeviceQualifierDesc(uint16_t* length);
static uint8_t* USBD_GetUsrStrDesc(USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length);

/** @brief USB复合设备类驱动结构 */
USBD_ClassTypeDef USBD_Composite = {
    USBD_Init,
    USBD_DeInit,
    USBD_Setup,
    NULL,
    NULL,
    USBD_DataIn,
    USBD_DataOut,
    USBD_SOF,
    USBD_Reset,
    USBD_IsoINIncomplete,
    USBD_IsoOUTIncomplete,
    USBD_GetFSCfgDesc,
    USBD_GetDeviceQualifierDesc,
    USBD_GetUsrStrDesc,
};

static uint8_t CDC_Ctrl[CDC_CMD_PACKET_SIZE];
static uint8_t CDC_Rx_Buffer[CDC_DATA_PACKET_SIZE];
static uint32_t CDC_Rx_ptr_in = 0;
static uint32_t CDC_Rx_ptr_out = 0;
static uint32_t CDC_Rx_length = 0;
static uint8_t USB_Tx_State = 0;

static uint8_t USB_CDC_InterfaceId = 2;
static uint8_t USB_UVC_InterfaceId = 0;
static uint8_t USB_UAC_InterfaceId = 1;

static void USBD_USR_Init(void);
static void USBD_USR_DeviceConfigured(void);
static void USBD_USR_DeviceReset(void);
static void USBD_USR_DeviceSuspended(void);
static void USBD_USR_DeviceResumed(void);
static void USBD_USR_DeviceConnected(void);
static void USBD_USR_DeviceDisconnected(void);

static USBD_Usr_cb_TypeDef USBD_USR_cb = {
    USBD_USR_Init,
    USBD_USR_DeviceConfigured,
    USBD_USR_DeviceReset,
    USBD_USR_DeviceSuspended,
    USBD_USR_DeviceResumed,
    USBD_USR_DeviceConnected,
    USBD_USR_DeviceDisconnected,
};

static uint8_t USBD_Init(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    USBD_UVC_Init(pdev);
    USBD_UAC_Init(pdev);
    USBD_CDC_Init(pdev);

    return USBD_OK;
}

static uint8_t USBD_DeInit(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    USBD_UVC_DeInit(pdev);
    USBD_UAC_DeInit(pdev);
    USBD_CDC_DeInit(pdev);

    return USBD_OK;
}

static uint8_t USBD_Setup(USBD_HandleTypeDef* pdev, USBD_SetupReqTypedef* req)
{
    uint16_t len = 0;
    uint8_t* pbuf = NULL;
    uint16_t status_info = 0;

    switch (req->bmRequest & 0x1F)
    {
        case USB_REQ_RECIPIENT_INTERFACE:
            if (req->wIndex == USB_UVC_InterfaceId)
            {
                return USBD_UVC_Setup(pdev, req);
            }
            else if (req->wIndex == USB_UAC_InterfaceId)
            {
                return USBD_UAC_Setup(pdev, req);
            }
            else if (req->wIndex == USB_CDC_InterfaceId)
            {
                return USBD_CDC_Setup(pdev, req);
            }
            break;

        case USB_REQ_RECIPIENT_ENDPOINT:
            if (req->wIndex == (UVC_EP_IN & 0x0F))
            {
                return USBD_UVC_Setup(pdev, req);
            }
            else if (req->wIndex == (UAC_EP_IN & 0x0F))
            {
                return USBD_UAC_Setup(pdev, req);
            }
            else if (req->wIndex == (CDC_EP_IN & 0x0F) ||
                     req->wIndex == (CDC_EP_OUT & 0x0F) ||
                     req->wIndex == (CDC_EP_CMD & 0x0F))
            {
                return USBD_CDC_Setup(pdev, req);
            }
            break;

        default:
            break;
    }

    switch (req->bRequest)
    {
        case USB_REQ_GET_INTERFACE:
            if (req->wIndex == USB_UVC_InterfaceId)
            {
                len = 1;
                pbuf = (uint8_t*)&USBD_UVC_GetInterface();
            }
            else if (req->wIndex == USB_UAC_InterfaceId)
            {
                len = 1;
                pbuf = (uint8_t*)&USBD_UAC_GetInterface();
            }
            else if (req->wIndex == USB_CDC_InterfaceId)
            {
                len = 1;
                pbuf = (uint8_t*)&USBD_CDC_GetInterface();
            }
            USBD_CtlSendData(pdev, pbuf, len);
            break;

        case USB_REQ_SET_INTERFACE:
            if (req->wIndex == USB_UVC_InterfaceId)
            {
                USBD_UVC_SetInterface(pdev, (uint8_t)req->wValue);
            }
            else if (req->wIndex == USB_UAC_InterfaceId)
            {
                USBD_UAC_SetInterface(pdev, (uint8_t)req->wValue);
            }
            else if (req->wIndex == USB_CDC_InterfaceId)
            {
                USBD_CDC_SetInterface(pdev, (uint8_t)req->wValue);
            }
            break;

        case USB_REQ_GET_STATUS:
            if (pdev->state == USBD_STATEConfigured)
            {
                USBD_CtlSendData(pdev, (uint8_t*)&status_info, 2);
            }
            else
            {
                USBD_CtlError(pdev, req);
                return USBD_FAIL;
            }
            break;

        default:
            USBD_CtlError(pdev, req);
            return USBD_FAIL;
    }

    return USBD_OK;
}

static uint8_t USBD_DataIn(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    if ((epnum & 0x7F) == (UVC_EP_IN & 0x7F))
    {
        return USBD_UVC_DataIn(pdev, epnum);
    }
    else if ((epnum & 0x7F) == (UAC_EP_IN & 0x7F))
    {
        return USBD_UAC_DataIn(pdev, epnum);
    }
    else if ((epnum & 0x7F) == (CDC_EP_IN & 0x7F))
    {
        return USBD_CDC_DataIn(pdev, epnum);
    }
    else if ((epnum & 0x7F) == (CDC_EP_CMD & 0x7F))
    {
        return USBD_CDC_DataIn(pdev, epnum);
    }

    return USBD_OK;
}

static uint8_t USBD_DataOut(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    if ((epnum & 0x7F) == CDC_EP_OUT)
    {
        return USBD_CDC_DataOut(pdev, epnum);
    }
    else if ((epnum & 0x7F) == (CDC_EP_CMD & 0x7F))
    {
        return USBD_CDC_EP0_RxReady(pdev);
    }

    return USBD_OK;
}

static uint8_t USBD_SOF(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);
    return USBD_OK;
}

static uint8_t USBD_Reset(USBD_HandleTypeDef* pdev, uint8_t cfgidx)
{
    UNUSED(cfgidx);

    USBD_LL_OpenEP(pdev, UVC_EP_IN, USBD_EP_TYPE_ISOC, UVC_EP_IN_SIZE);
    pdev->ep_in[UVC_EP_IN & 0x7F] = (USBD_EP*)&(pdev->ep_in[UVC_EP_IN & 0x7F]);

    USBD_LL_OpenEP(pdev, UAC_EP_IN, USBD_EP_TYPE_ISOC, UAC_EP_IN_SIZE);
    pdev->ep_in[UAC_EP_IN & 0x7F] = (USBD_EP*)&(pdev->ep_in[UAC_EP_IN & 0x7F]);

    USBD_LL_OpenEP(pdev, CDC_EP_IN, USBD_EP_TYPE_BULK, CDC_EP_IN_SIZE);
    pdev->ep_in[CDC_EP_IN & 0x7F] = (USBD_EP*)&(pdev->ep_in[CDC_EP_IN & 0x7F]);

    USBD_LL_OpenEP(pdev, CDC_EP_OUT, USBD_EP_TYPE_BULK, CDC_EP_OUT_SIZE);
    pdev->ep_out[CDC_EP_OUT & 0x7F] = (USBD_EP*)&(pdev->ep_out[CDC_EP_OUT & 0x7F]);

    USBD_LL_OpenEP(pdev, CDC_EP_CMD, USBD_EP_TYPE_INT, CDC_EP_CMD_SIZE);
    pdev->ep_in[CDC_EP_CMD & 0x7F] = (USBD_EP*)&(pdev->ep_in[CDC_EP_CMD & 0x7F]);

    pdev->ep_out[CDC_EP_OUT & 0x7F]->is_in = 0;
    pdev->ep_out[CDC_EP_OUT & 0x7F]->data_len = 0;

    CDC_Rx_ptr_in = 0;
    CDC_Rx_ptr_out = 0;
    CDC_Rx_length = 0;
    USB_Tx_State = 0;

    return USBD_OK;
}

static uint8_t USBD_IsoINIncomplete(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);
    return USBD_OK;
}

static uint8_t USBD_IsoOUTIncomplete(USBD_HandleTypeDef* pdev, uint8_t epnum)
{
    UNUSED(pdev);
    UNUSED(epnum);
    return USBD_OK;
}

static uint8_t* USBD_GetFSCfgDesc(uint16_t* length)
{
    *length = (uint16_t)sizeof(USBD_Config_FS_Desc);
    return (uint8_t*)USBD_Config_FS_Desc;
}

static uint8_t* USBD_GetDeviceQualifierDesc(uint16_t* length)
{
    *length = (uint16_t)sizeof(USBD_DeviceQualifierDesc);
    return (uint8_t*)USBD_DeviceQualifierDesc;
}

static uint8_t* USBD_GetUsrStrDesc(USBD_HandleTypeDef* pdev, uint8_t index, uint16_t* length)
{
    UNUSED(pdev);
    UNUSED(index);
    UNUSED(length);
    return NULL;
}

static void USBD_USR_Init(void)
{
}

static void USBD_USR_DeviceConfigured(void)
{
    USB_Callbacks_DeviceConfigured();
}

static void USBD_USR_DeviceReset(void)
{
}

static void USBD_USR_DeviceSuspended(void)
{
    USB_Callbacks_DeviceSuspended();
}

static void USBD_USR_DeviceResumed(void)
{
    USB_Callbacks_DeviceResumed();
}

static void USBD_USR_DeviceConnected(void)
{
    USB_Callbacks_DeviceConnected();
}

static void USBD_USR_DeviceDisconnected(void)
{
    USB_Callbacks_DeviceDisconnected();
}

void HAL_PCD_MspInit(PCD_HandleTypeDef* hpcd)
{
    UNUSED(hpcd);
}

void HAL_PCD_MspDeInit(PCD_HandleTypeDef* hpcd)
{
    UNUSED(hpcd);
}

HAL_StatusTypeDef HAL_PCD_Init(PCD_HandleTypeDef* hpcd, USBD_HandleTypeDef* pdev)
{
    if (hpcd == NULL || pdev == NULL)
    {
        return HAL_ERROR;
    }

    hpcd->pData = pdev;
    pdev->pData = hpcd;

    hpcd->Instance = USB_OTG_FS;
    hpcd->Init.dev_endpoints = 4;
    hpcd->Init.speed = PCD_SPEED_HIGH;
    hpcd->Init.dma_enable = 0;
    hpcd->Init.phy_itface = USB_OTG_EMBEDDED_PHY;
    hpcd->Init.Sof_enable = 0;
    hpcd->Init.low_power_enable = 1;
    hpcd->Init.vbus_sensing_enable = 0;
    hpcd->Init.lpm_enable = 1;
    hpcd->Init.battery_charging_enable = 0;

    if (HAL_PCD_Init(hpcd, (uint32_t)0) != HAL_OK)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

uint8_t USBD_LL_Init(USBD_HandleTypeDef* pdev)
{
    hpcd_USB_OTG_FS.pData = pdev;
    pdev->pData = &hpcd_USB_OTG_FS;

    hpcd_USB_OTG_FS.Instance = USB_OTG_FS;
    hpcd_USB_OTG_FS.Init.dev_endpoints = 4;
    hpcd_USB_OTG_FS.Init.speed = PCD_SPEED_FULL;
    hpcd_USB_OTG_FS.Init.dma_enable = DISABLE;
    hpcd_USB_OTG_FS.Init.phy_itface = USB_OTG_EMBEDDED_PHY;
    hpcd_USB_OTG_FS.Init.Sof_enable = DISABLE;
    hpcd_USB_OTG_FS.Init.low_power_enable = DISABLE;
    hpcd_USB_OTG_FS.Init.vbus_sensing_enable = DISABLE;
    hpcd_USB_OTG_FS.Init.lpm_enable = DISABLE;
    hpcd_USB_OTG_FS.Init.battery_charging_enable = DISABLE;
    hpcd_USB_OTG_FS.Init.mechanisms = 0;

    if (HAL_PCD_Init(&hpcd_USB_OTG_FS) != HAL_OK)
    {
        return USBD_FAIL;
    }

    USBD_LL_SetTxBuffer(pdev, CDC_EP_IN, CDC_Ctrl);
    USBD_LL_SetRxBuffer(pdev, CDC_EP_OUT, CDC_Rx_Buffer);

    return USBD_OK;
}

uint8_t USBD_LL_DeInit(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);
    HAL_PCD_DeInit(&hpcd_USB_OTG_FS);
    return USBD_OK;
}

uint8_t USBD_LL_Start(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);
    HAL_PCD_Start(&hpcd_USB_OTG_FS);
    return USBD_OK;
}

uint8_t USBD_LL_Stop(USBD_HandleTypeDef* pdev)
{
    UNUSED(pdev);
    HAL_PCD_Stop(&hpcd_USB_OTG_FS);
    return USBD_OK;
}

uint8_t USBD_LL_OpenEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                        uint8_t ep_type, uint16_t ep_mps)
{
    UNUSED(pdev);
    HAL_PCD_EP_Open(&hpcd_USB_OTG_FS, ep_addr, ep_mps, ep_type);
    return USBD_OK;
}

uint8_t USBD_LL_CloseEP(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    UNUSED(pdev);
    HAL_PCD_EP_Close(&hpcd_USB_OTG_FS, ep_addr);
    return USBD_OK;
}

uint8_t USBD_LL_Receive(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                         uint8_t* pbuf, uint32_t buf_len)
{
    UNUSED(pdev);
    HAL_PCD_EP_Receive(&hpcd_USB_OTG_FS, ep_addr, pbuf, buf_len);
    return USBD_OK;
}

uint8_t USBD_LL_Transmit(USBD_HandleTypeDef* pdev, uint8_t ep_addr,
                          uint8_t* pbuf, uint32_t buf_len)
{
    UNUSED(pdev);
    HAL_PCD_EP_Transmit(&hpcd_USB_OTG_FS, ep_addr, pbuf, buf_len);
    return USBD_OK;
}

uint16_t USBD_LL_GetRxDataSize(USBD_HandleTypeDef* pdev, uint8_t ep_addr)
{
    UNUSED(pdev);
    return HAL_PCD_EP_GetRxCount(&hpcd_USB_OTG_FS, ep_addr);
}

void USBD_LL_SetTxBuffer(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf)
{
    UNUSED(pdev);
    UNUSED(ep_addr);
    UNUSED(pbuf);
}

void USBD_LL_SetRxBuffer(USBD_HandleTypeDef* pdev, uint8_t ep_addr, uint8_t* pbuf)
{
    UNUSED(pdev);
    UNUSED(ep_addr);
    UNUSED(pbuf);
}

void HAL_PCD_SetupStageCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_SetupStage((USBD_HandleTypeDef*)hpcd->pData);
}

void HAL_PCD_DataOutStageCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_DataOutStage((USBD_HandleTypeDef*)hpcd->pData, epnum);
}

void HAL_PCD_DataInStageCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_DataInStage((USBD_HandleTypeDef*)hpcd->pData, epnum);
}

void HAL_PCD_SOFCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_SOF((USBD_HandleTypeDef*)hpcd->pData);
}

void HAL_PCD_ResetCallback(PCD_HandleTypeDef* hpcd)
{
    USBD_Reset((USBD_HandleTypeDef*)hpcd->pData, 0);
}

void HAL_PCD_ISOINIncompleteCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_IsoINIncomplete((USBD_HandleTypeDef*)hpcd->pData, epnum);
}

void HAL_PCD_ISOOUTIncompleteCallback(PCD_HandleTypeDef* hpcd, uint8_t epnum)
{
    USBD_IsoOUTIncomplete((USBD_HandleTypeDef*)hpcd->pData, epnum);
}

void HAL_PCD_ConnectCallback(PCD_HandleTypeDef* hpcd)
{
    UNUSED(hpcd);
}

void HAL_PCD_DisconnectCallback(PCD_HandleTypeDef* hpcd)
{
    UNUSED(hpcd);
}

void USBD_LL_Delay(uint32_t delay)
{
    HAL_Delay(delay);
}

uint32_t USBD_LL_GetTick(void)
{
    return HAL_GetTick();
}
