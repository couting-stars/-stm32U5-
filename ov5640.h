#ifndef OV5640_H
#define OV5640_H

#include "main.h"
#include "stdint.h"

#define OV5640_I2C_ADDR                 0x78
#define OV5640_CHIP_ID                  0x5640
#define OV5640_REG_CHIP_ID_HIGH         0x300A
#define OV5640_REG_CHIP_ID_LOW          0x300B

typedef enum {
    OV5640_320x240 = 0,
    OV5640_640x480,
    OV5640_800x480,
    OV5640_1024x768,
    OV5640_1280x720,
    OV5640_1920x1080
} OV5640_Resolution_t;

typedef enum {
    OV5640_MODE_STILL = 0,
    OV5640_MODE_VIDEO,
    OV5640_MODE_VIDEO_HIF
} OV5640_Mode_t;

typedef enum {
    OV5640_POWER_OFF = 0,
    OV5640_POWER_ON,
    OV5640_POWER_STANDBY
} OV5640_PowerState_t;

typedef struct {
    OV5640_Resolution_t resolution;
    OV5640_Mode_t mode;
    OV5640_PowerState_t power_state;
    uint8_t is_initialized;
    uint32_t frame_count;
} OV5640_HandleTypeDef;

HAL_StatusTypeDef OV5640_Init(void);
HAL_StatusTypeDef OV5640_DeInit(void);

HAL_StatusTypeDef OV5640_Reset(void);
HAL_StatusTypeDef OV5640_Sleep(uint8_t enable);

HAL_StatusTypeDef OV5640_Set_Resolution(OV5640_Resolution_t res);
OV5640_Resolution_t OV5640_Get_Resolution(void);

HAL_StatusTypeDef OV5640_Set_JPEG_Mode(void);
HAL_StatusTypeDef OV5640_Set_RGB565_Mode(void);
HAL_StatusTypeDef OV5640_Set_YUV422_Mode(void);

HAL_StatusTypeDef OV5640_Set_Frame_Rate(uint8_t fps);
uint8_t OV5640_Get_Frame_Rate(void);

HAL_StatusTypeDef OV5640_Set_Exposure(uint16_t exposure);
HAL_StatusTypeDef OV5640_Set_Brightness(uint8_t brightness);
HAL_StatusTypeDef OV5640_Set_Contrast(uint8_t contrast);
HAL_StatusTypeDef OV5640_Set_Saturation(uint8_t saturation);
HAL_StatusTypeDef OV5640_Set_Special_Effects(uint8_t effect);

HAL_StatusTypeDef OV5640_Set_HFlip(uint8_t enable);
HAL_StatusTypeDef OV5640_Set_VFlip(uint8_t enable);

HAL_StatusTypeDef OV5640_Auto_Focus_Init(void);
HAL_StatusTypeDef OV5640_Auto_Focus_Trigger(void);

HAL_StatusTypeDef OV5640_Write_Reg(uint16_t reg, uint8_t data);
uint8_t OV5640_Read_Reg(uint16_t reg);

HAL_StatusTypeDef OV5640_Read_ID(uint16_t* chip_id);
uint8_t OV5640_Is_Ready(void);

#endif
