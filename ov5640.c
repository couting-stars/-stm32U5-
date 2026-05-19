/**
 ******************************************************************************
 * @file    ov5640.c
 * @brief   OV5640摄像头传感器驱动实现
 *
 * 本文件实现了OV5640摄像头传感器的驱动
 *
 * @note
 * - 支持多种分辨率（320x240到1920x1080）
 * - 支持多种输出格式（JPEG、RGB、YUV）
 * - 包含传感器初始化、配置、图像参数调节等功能
 ******************************************************************************
 */

#include "ov5640.h"
#include "i2c.h"

#define UNUSED(x) (void)(x)

/** @brief OV5640传感器句柄 */
static OV5640_HandleTypeDef hov5640;

/**
 * @brief 初始化OV5640传感器
 * @return HAL状态码
 */
HAL_StatusTypeDef OV5640_Init(void)
{
    memset(&hov5640, 0, sizeof(OV5640_HandleTypeDef));

    hov5640.resolution = OV5640_640x480;
    hov5640.mode = OV5640_MODE_VIDEO;
    hov5640.power_state = OV5640_POWER_ON;
    hov5640.is_initialized = 0;
    hov5640.frame_count = 0;

    OV5640_Reset();

    uint16_t chip_id;
    if (OV5640_Read_ID(&chip_id) != HAL_OK)
    {
        return HAL_ERROR;
    }

    if (chip_id != OV5640_CHIP_ID)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x3008, 0x42);
    HAL_Delay(100);
    OV5640_Write_Reg(0x3008, 0x02);
    HAL_Delay(100);

    OV5640_Write_Reg(0x3100, 0x03);
    OV5640_Write_Reg(0x3017, 0x00);
    OV5640_Write_Reg(0x3018, 0x00);
    OV5640_Write_Reg(0x3034, 0x18);
    OV5640_Write_Reg(0x3035, 0x41);
    OV5640_Write_Reg(0x3036, 0x46);
    OV5640_Write_Reg(0x3037, 0x13);
    OV5640_Write_Reg(0x3108, 0x01);
    OV5640_Write_Reg(0x3630, 0x36);
    OV5640_Write_Reg(0x3631, 0x0e);
    OV5640_Write_Reg(0x3632, 0xe2);
    OV5640_Write_Reg(0x3633, 0x12);
    OV5640_Write_Reg(0x3621, 0xe0);
    OV5640_Write_Reg(0x4004, 0x06);
    OV5640_Write_Reg(0x4000, 0x08);

    OV5640_Set_JPEG_Mode();
    OV5640_Set_Resolution(OV5640_640x480);

    hov5640.is_initialized = 1;

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_DeInit(void)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x3008, 0x42);

    hov5640.is_initialized = 0;

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Reset(void)
{
    if (OV5640_Write_Reg(0x3008, 0x80) != HAL_OK)
    {
        return HAL_ERROR;
    }

    HAL_Delay(10);

    if (OV5640_Write_Reg(0x3008, 0x42) != HAL_OK)
    {
        return HAL_ERROR;
    }

    HAL_Delay(20);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Sleep(uint8_t enable)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    if (enable)
    {
        OV5640_Write_Reg(0x3008, 0x42);
        hov5640.power_state = OV5640_POWER_STANDBY;
    }
    else
    {
        OV5640_Write_Reg(0x3008, 0x02);
        hov5640.power_state = OV5640_POWER_ON;
    }

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_Resolution(OV5640_Resolution_t res)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    uint16_t h_start = 0;
    uint16_t v_start = 0;
    uint16_t h_end = 0;
    uint16_t v_end = 0;
    uint16_t out_width = 0;
    uint16_t out_height = 0;
    uint16_t clk_div = 0x41;
    uint16_t com7_val = 0;

    switch (res)
    {
        case OV5640_320x240:
            h_start = 0x00;
            v_start = 0x00;
            h_end = 0xBF;
            v_end = 0x9F;
            out_width = 320;
            out_height = 240;
            com7_val = 0x00;
            break;

        case OV5640_640x480:
            h_start = 0x00;
            v_start = 0x00;
            h_end = 0xBF;
            v_end = 0x9F;
            out_width = 640;
            out_height = 480;
            com7_val = 0x00;
            break;

        case OV5640_800x480:
            h_start = 0x00;
            v_start = 0x00;
            h_end = 0xCF;
            v_end = 0x9F;
            out_width = 800;
            out_height = 480;
            com7_val = 0x00;
            break;

        case OV5640_1024x768:
            h_start = 0x00;
            v_start = 0x00;
            h_end = 0xFF;
            v_end = 0xBF;
            out_width = 1024;
            out_height = 768;
            com7_val = 0x00;
            break;

        case OV5640_1280x720:
            h_start = 0x00;
            v_start = 0x00;
            h_end = 0xFF;
            v_end = 0xCF;
            out_width = 1280;
            out_height = 720;
            com7_val = 0x00;
            break;

        case OV5640_1920x1080:
            h_start = 0x00;
            v_start = 0x00;
            h_end = 0xFF;
            v_end = 0xFF;
            out_width = 1920;
            out_height = 1080;
            com7_val = 0x00;
            break;

        default:
            return HAL_ERROR;
    }

    OV5640_Write_Reg(0x3008, 0x02);
    HAL_Delay(100);

    OV5640_Write_Reg(0x3800, (h_start >> 8) & 0xFF);
    OV5640_Write_Reg(0x3801, h_start & 0xFF);
    OV5640_Write_Reg(0x3802, (v_start >> 8) & 0xFF);
    OV5640_Write_Reg(0x3803, v_start & 0xFF);
    OV5640_Write_Reg(0x3804, (h_end >> 8) & 0xFF);
    OV5640_Write_Reg(0x3805, h_end & 0xFF);
    OV5640_Write_Reg(0x3806, (v_end >> 8) & 0xFF);
    OV5640_Write_Reg(0x3807, v_end & 0xFF);

    OV5640_Write_Reg(0x3808, (out_width >> 8) & 0xFF);
    OV5640_Write_Reg(0x3809, out_width & 0xFF);
    OV5640_Write_Reg(0x380A, (out_height >> 8) & 0xFF);
    OV5640_Write_Reg(0x380B, out_height & 0xFF);

    OV5640_Write_Reg(0x3035, clk_div);
    OV5640_Write_Reg(0x3036, 0x46);

    hov5640.resolution = res;

    return HAL_OK;
}

OV5640_Resolution_t OV5640_Get_Resolution(void)
{
    return hov5640.resolution;
}

HAL_StatusTypeDef OV5640_Set_JPEG_Mode(void)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x4300, 0x30);
    OV5640_Write_Reg(0x501F, 0x00);
    OV5640_Write_Reg(0x4400, 0x10);
    OV5640_Write_Reg(0x4401, 0x10);
    OV5640_Write_Reg(0x4402, 0x00);
    OV5640_Write_Reg(0x4403, 0x00);
    OV5640_Write_Reg(0x4404, 0x88);
    OV5640_Write_Reg(0x4405, 0x00);
    OV5640_Write_Reg(0x4406, 0x00);
    OV5640_Write_Reg(0x4407, 0x00);

    OV5640_Write_Reg(0x3821, 0x07);
    OV5640_Write_Reg(0x3820, 0x00);

    OV5640_Write_Reg(0x3000, 0x00);
    OV5640_Write_Reg(0x3001, 0x00);
    OV5640_Write_Reg(0x3002, 0x00);
    OV5640_Write_Reg(0x3016, 0x08);
    OV5640_Write_Reg(0x3018, 0x10);
    OV5640_Write_Reg(0x3019, 0x10);
    OV5640_Write_Reg(0x301C, 0x02);
    OV5640_Write_Reg(0x301D, 0x02);
    OV5640_Write_Reg(0x301E, 0x02);
    OV5640_Write_Reg(0x301F, 0x02);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_RGB565_Mode(void)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x4300, 0x60);
    OV5640_Write_Reg(0x501F, 0x01);

    OV5640_Write_Reg(0x3821, 0x06);
    OV5640_Write_Reg(0x3820, 0x00);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_YUV422_Mode(void)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x4300, 0x00);
    OV5640_Write_Reg(0x501F, 0x00);

    OV5640_Write_Reg(0x3821, 0x07);
    OV5640_Write_Reg(0x3820, 0x00);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_Frame_Rate(uint8_t fps)
{
    if (!hov5640.is_initialized || fps == 0 || fps > 60)
    {
        return HAL_ERROR;
    }

    uint16_t clk_div = 0x41;

    if (fps <= 15)
    {
        clk_div = 0x82;
    }
    else if (fps <= 20)
    {
        clk_div = 0x62;
    }
    else if (fps <= 30)
    {
        clk_div = 0x41;
    }
    else if (fps <= 60)
    {
        clk_div = 0x21;
    }

    OV5640_Write_Reg(0x3035, clk_div);

    return HAL_OK;
}

uint8_t OV5640_Get_Frame_Rate(void)
{
    if (!hov5640.is_initialized)
    {
        return 30;
    }

    return 30;
}

HAL_StatusTypeDef OV5640_Set_Exposure(uint16_t exposure)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    uint8_t exp_high = (exposure >> 8) & 0xFF;
    uint8_t exp_low = exposure & 0xFF;

    OV5640_Write_Reg(0x3500, exp_high);
    OV5640_Write_Reg(0x3501, exp_low);
    OV5640_Write_Reg(0x3502, 0x00);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_Brightness(uint8_t brightness)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x5587, brightness);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_Contrast(uint8_t contrast)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x5588, contrast);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_Saturation(uint8_t saturation)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x5583, saturation);
    OV5640_Write_Reg(0x5584, saturation);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_Special_Effects(uint8_t effect)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    switch (effect)
    {
        case 0:
            OV5640_Write_Reg(0x5580, 0x00);
            break;
        case 1:
            OV5640_Write_Reg(0x5580, 0x18);
            break;
        case 2:
            OV5640_Write_Reg(0x5580, 0x40);
            break;
        case 3:
            OV5640_Write_Reg(0x5580, 0x58);
            break;
        case 4:
            OV5640_Write_Reg(0x5580, 0x80);
            break;
        case 5:
            OV5640_Write_Reg(0x5580, 0xC0);
            break;
        default:
            return HAL_ERROR;
    }

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_HFlip(uint8_t enable)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    uint8_t reg_val = OV5640_Read_Reg(0x3821);

    if (enable)
    {
        reg_val |= 0x06;
    }
    else
    {
        reg_val &= ~0x06;
    }

    OV5640_Write_Reg(0x3821, reg_val);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Set_VFlip(uint8_t enable)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    uint8_t reg_val = OV5640_Read_Reg(0x3820);

    if (enable)
    {
        reg_val |= 0x06;
    }
    else
    {
        reg_val &= ~0x06;
    }

    OV5640_Write_Reg(0x3820, reg_val);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Auto_Focus_Init(void)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x3023, 0x01);
    OV5640_Write_Reg(0x3022, 0x00);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Auto_Focus_Trigger(void)
{
    if (!hov5640.is_initialized)
    {
        return HAL_ERROR;
    }

    OV5640_Write_Reg(0x3023, 0x01);
    OV5640_Write_Reg(0x3022, 0x04);

    return HAL_OK;
}

HAL_StatusTypeDef OV5640_Write_Reg(uint16_t reg, uint8_t data)
{
    uint8_t cmd[3];
    cmd[0] = (reg >> 8) & 0xFF;
    cmd[1] = reg & 0xFF;
    cmd[2] = data;

    I2C_HandleTypeDef* hi2c = I2C_GetCameraHandle();

    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    if (HAL_I2C_Master_Transmit(hi2c, OV5640_I2C_ADDR, cmd, 3, 100) != HAL_OK)
    {
        return HAL_ERROR;
    }

    return HAL_OK;
}

uint8_t OV5640_Read_Reg(uint16_t reg)
{
    uint8_t cmd[2];
    uint8_t data = 0;

    cmd[0] = (reg >> 8) & 0xFF;
    cmd[1] = reg & 0xFF;

    I2C_HandleTypeDef* hi2c = I2C_GetCameraHandle();

    if (hi2c == NULL)
    {
        return 0;
    }

    if (HAL_I2C_Master_Transmit(hi2c, OV5640_I2C_ADDR, cmd, 2, 100) != HAL_OK)
    {
        return 0;
    }

    if (HAL_I2C_Master_Receive(hi2c, OV5640_I2C_ADDR, &data, 1, 100) != HAL_OK)
    {
        return 0;
    }

    return data;
}

HAL_StatusTypeDef OV5640_Read_ID(uint16_t* chip_id)
{
    if (chip_id == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t id_high = OV5640_Read_Reg(OV5640_REG_CHIP_ID_HIGH);
    uint8_t id_low = OV5640_Read_Reg(OV5640_REG_CHIP_ID_LOW);

    *chip_id = ((uint16_t)id_high << 8) | id_low;

    return HAL_OK;
}

uint8_t OV5640_Is_Ready(void)
{
    return hov5640.is_initialized;
}
