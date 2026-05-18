/**
 ******************************************************************************
 * @file    i2c.c
 * @brief   I2C/SCCB 通信抽象层实现
 *
 * 本文件实现了 i2c.h 中声明的所有I2C通信函数
 *
 * @note
 * - 使用HAL_I2C_Master_Transmit/Receive进行I2C传输
 * - 支持16位寄存器地址（高字节先发送）
 * - 使用动态内存分配组合寄存器地址和数据
 * - 错误计数机制用于诊断通信质量
 ******************************************************************************
 */

#include "i2c.h"

#define UNUSED(x) (void)(x)

/**
 * @brief I2C HAL句柄指针数组
 * @note 通过实例索引访问对应的HAL句柄
 *       索引: 0=I2C_INSTANCE_CAMERA, 1=I2C_INSTANCE_IMU
 */
static I2C_HandleTypeDef* i2c_handles[I2C_INSTANCE_MAX] = {NULL};

/**
 * @brief 摄像头I2C实例全局句柄
 * @note 管理OV5640摄像头模块的I2C通信
 */
I2C_Handle_t hi2c_camera = {0};

/**
 * @brief IMU传感器I2C实例全局句柄
 * @note 管理ICM42670等IMU传感器的I2C通信
 */
I2C_Handle_t hi2c_imu = {0};

/*============================================================================*
 *                      I2C 初始化和反初始化实现
 *============================================================================*/

/**
 * @brief 初始化I2C实例
 * @param instance I2C实例ID
 * @param hi2c    指向HAL I2C句柄的指针
 * @return HAL状态码
 *
 * @note 初始化流程:
 * 1. 参数检查
 * 2. 将HAL句柄保存到句柄数组
 * 3. 根据实例类型初始化对应的I2C_Handle_t结构
 * 4. 设置初始状态为READY，错误计数为0
 */
HAL_StatusTypeDef I2C_Init(I2C_Instance_t instance, I2C_HandleTypeDef* hi2c)
{
    if (instance >= I2C_INSTANCE_MAX || hi2c == NULL)
    {
        return HAL_ERROR;
    }

    i2c_handles[instance] = hi2c;

    switch (instance)
    {
        case I2C_INSTANCE_CAMERA:
            hi2c_camera.handle = hi2c;
            hi2c_camera.state = I2C_STATE_READY;
            hi2c_camera.is_initialized = 1;
            hi2c_camera.error_count = 0;
            break;

        case I2C_INSTANCE_IMU:
            hi2c_imu.handle = hi2c;
            hi2c_imu.state = I2C_STATE_READY;
            hi2c_imu.is_initialized = 1;
            hi2c_imu.error_count = 0;
            break;

        default:
            return HAL_ERROR;
    }

    return HAL_OK;
}

/**
 * @brief 反初始化I2C实例
 * @param instance I2C实例ID
 * @return HAL状态码
 * @note 只是将状态设置为UNINIT，不关闭I2C外设
 */
HAL_StatusTypeDef I2C_DeInit(I2C_Instance_t instance)
{
    if (instance >= I2C_INSTANCE_MAX)
    {
        return HAL_ERROR;
    }

    switch (instance)
    {
        case I2C_INSTANCE_CAMERA:
            hi2c_camera.state = I2C_STATE_UNINIT;
            hi2c_camera.is_initialized = 0;
            break;

        case I2C_INSTANCE_IMU:
            hi2c_imu.state = I2C_STATE_UNINIT;
            hi2c_imu.is_initialized = 0;
            break;

        default:
            return HAL_ERROR;
    }

    return HAL_OK;
}

/*============================================================================*
 *                      I2C 写操作实现
 *============================================================================*/

/**
 * @brief 向I2C设备写入多个字节
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址 (7位地址)
 * @param reg_addr  寄存器地址 (16位)
 * @param data      要写入的数据缓冲区
 * @param size      数据长度（字节）
 * @return HAL状态码
 *
 * @note 传输格式:
 * - 如果reg_addr != 0xFFFF: [高字节reg_addr][低字节reg_addr][data...]
 * - 如果reg_addr == 0xFFFF: [data...] (直接传输，无寄存器地址)
 *
 * 内存管理:
 * - 动态分配临时缓冲区存储reg_addr + data
 * - 传输完成后立即释放内存
 */
HAL_StatusTypeDef I2C_Write(I2C_Instance_t instance, uint16_t dev_addr,
                            uint16_t reg_addr, uint8_t* data, uint16_t size)
{
    if (instance >= I2C_INSTANCE_MAX || data == NULL)
    {
        return HAL_ERROR;
    }

    I2C_HandleTypeDef* hi2c = i2c_handles[instance];
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    uint8_t* tx_buf;
    uint16_t tx_size;

    if (reg_addr != 0xFFFF)
    {
        /* 需要发送寄存器地址，分配 reg_addr(2字节) + data(size字节) */
        tx_buf = (uint8_t*)malloc(size + 2);
        if (tx_buf == NULL)
        {
            return HAL_ERROR;
        }
        /* 高字节先发 */
        tx_buf[0] = (reg_addr >> 8) & 0xFF;
        tx_buf[1] = reg_addr & 0xFF;
        memcpy(&tx_buf[2], data, size);
        tx_size = size + 2;
    }
    else
    {
        /* 无寄存器地址，直接发送数据 */
        tx_buf = (uint8_t*)malloc(size);
        if (tx_buf == NULL)
        {
            return HAL_ERROR;
        }
        memcpy(tx_buf, data, size);
        tx_size = size;
    }

    /* 执行I2C主设备发送 */
    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(hi2c, dev_addr,
                                                        tx_buf, tx_size, 100);

    free(tx_buf);

    if (status != HAL_OK)
    {
        /* 记录错误并更新状态 */
        switch (instance)
        {
            case I2C_INSTANCE_CAMERA:
                hi2c_camera.error_count++;
                hi2c_camera.state = I2C_STATE_ERROR;
                break;
            case I2C_INSTANCE_IMU:
                hi2c_imu.error_count++;
                hi2c_imu.state = I2C_STATE_ERROR;
                break;
            default:
                break;
        }
    }

    return status;
}

/*============================================================================*
 *                      I2C 读操作实现
 *============================================================================*/

/**
 * @brief 从I2C设备读取多个字节
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址 (7位地址)
 * @param reg_addr  寄存器地址 (16位)
 * @param data      数据接收缓冲区
 * @param size      要读取的字节数
 * @return HAL状态码
 *
 * @note 传输流程:
 * 1. 如果reg_addr != 0xFFFF，先发送寄存器地址
 * 2. 然后读取指定长度的数据
 *
 * @note 这种两步操作确保可以读取任意寄存器的数据
 */
HAL_StatusTypeDef I2C_Read(I2C_Instance_t instance, uint16_t dev_addr,
                           uint16_t reg_addr, uint8_t* data, uint16_t size)
{
    if (instance >= I2C_INSTANCE_MAX || data == NULL)
    {
        return HAL_ERROR;
    }

    I2C_HandleTypeDef* hi2c = i2c_handles[instance];
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    HAL_StatusTypeDef status;

    if (reg_addr != 0xFFFF)
    {
        /* 需要先发送寄存器地址 */
        uint8_t reg_buf[2];
        reg_buf[0] = (reg_addr >> 8) & 0xFF;  /* 高字节 */
        reg_buf[1] = reg_addr & 0xFF;           /* 低字节 */

        /* 发送寄存器地址 */
        status = HAL_I2C_Master_Transmit(hi2c, dev_addr, reg_buf, 2, 100);
        if (status != HAL_OK)
        {
            return status;
        }

        /* 读取数据 */
        status = HAL_I2C_Master_Receive(hi2c, dev_addr, data, size, 100);
    }
    else
    {
        /* 无寄存器地址，直接读取 */
        status = HAL_I2C_Master_Receive(hi2c, dev_addr, data, size, 100);
    }

    if (status != HAL_OK)
    {
        /* 记录错误 */
        switch (instance)
        {
            case I2C_INSTANCE_CAMERA:
                hi2c_camera.error_count++;
                break;
            case I2C_INSTANCE_IMU:
                hi2c_imu.error_count++;
                break;
            default:
                break;
        }
    }

    return status;
}

/*============================================================================*
 *                      I2C 单寄存器操作实现
 *============================================================================*/

/**
 * @brief 向I2C设备写入单个寄存器
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址
 * @param reg_addr  寄存器地址
 * @param value     要写入的字节值
 * @return HAL状态码
 * @note 这是最常用的寄存器写入函数简写
 */
HAL_StatusTypeDef I2C_WriteReg(I2C_Instance_t instance, uint16_t dev_addr,
                               uint16_t reg_addr, uint8_t value)
{
    return I2C_Write(instance, dev_addr, reg_addr, &value, 1);
}

/**
 * @brief 从I2C设备读取单个寄存器
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址
 * @param reg_addr  寄存器地址
 * @return 读取到的寄存器值
 * @note 这是最常用的寄存器读取函数简写
 */
uint8_t I2C_ReadReg(I2C_Instance_t instance, uint16_t dev_addr, uint16_t reg_addr)
{
    uint8_t value = 0;
    I2C_Read(instance, dev_addr, reg_addr, &value, 1);
    return value;
}

/*============================================================================*
 *                      I2C 设备检测实现
 *============================================================================*/

/**
 * @brief 检查I2C设备是否就绪
 * @param instance  I2C实例ID
 * @param dev_addr  设备地址
 * @return HAL状态码 (HAL_OK=设备存在)
 * @note 使用HAL_I2C_IsDeviceReady检测设备ACK响应
 *       重试10次，等待超时100ms
 */
HAL_StatusTypeDef I2C_IsDeviceReady(I2C_Instance_t instance, uint16_t dev_addr)
{
    if (instance >= I2C_INSTANCE_MAX)
    {
        return HAL_ERROR;
    }

    I2C_HandleTypeDef* hi2c = i2c_handles[instance];
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }

    return HAL_I2C_IsDeviceReady(hi2c, dev_addr, 10, 100);
}

/*============================================================================*
 *                      I2C 句柄和状态查询实现
 *============================================================================*/

/**
 * @brief 获取I2C实例的HAL句柄
 * @param instance I2C实例ID
 * @return HAL I2C句柄指针
 */
I2C_HandleTypeDef* I2C_GetHandle(I2C_Instance_t instance)
{
    if (instance >= I2C_INSTANCE_MAX)
    {
        return NULL;
    }

    return i2c_handles[instance];
}

/**
 * @brief 获取I2C实例的状态
 * @param instance I2C实例ID
 * @return I2C状态枚举
 */
I2C_State_t I2C_GetState(I2C_Instance_t instance)
{
    if (instance >= I2C_INSTANCE_MAX)
    {
        return I2C_STATE_UNINIT;
    }

    switch (instance)
    {
        case I2C_INSTANCE_CAMERA:
            return hi2c_camera.state;
        case I2C_INSTANCE_IMU:
            return hi2c_imu.state;
        default:
            return I2C_STATE_UNINIT;
    }
}

/**
 * @brief 获取摄像头I2C的HAL句柄
 * @return I2C1句柄指针
 */
I2C_HandleTypeDef* I2C_GetCameraHandle(void)
{
    return i2c_handles[I2C_INSTANCE_CAMERA];
}

/**
 * @brief 获取IMU I2C的HAL句柄
 * @return I2C2句柄指针
 */
I2C_HandleTypeDef* I2C_GetIMUHandle(void)
{
    return i2c_handles[I2C_INSTANCE_IMU];
}

/*============================================================================*
 *                      I2C 错误处理实现
 *============================================================================*/

/**
 * @brief 获取I2C实例的错误计数
 * @param instance I2C实例ID
 * @return 累计错误次数
 * @note 每次传输失败时错误计数加1
 */
uint32_t I2C_GetErrorCount(I2C_Instance_t instance)
{
    switch (instance)
    {
        case I2C_INSTANCE_CAMERA:
            return hi2c_camera.error_count;
        case I2C_INSTANCE_IMU:
            return hi2c_imu.error_count;
        default:
            return 0;
    }
}

/**
 * @brief 重置I2C实例
 * @param instance I2C实例ID
 * @note 先反初始化再重新初始化I2C外设
 *       清除错误计数并恢复就绪状态
 */
void I2C_Reset(I2C_Instance_t instance)
{
    if (instance >= I2C_INSTANCE_MAX)
    {
        return;
    }

    I2C_HandleTypeDef* hi2c = i2c_handles[instance];
    if (hi2c == NULL)
    {
        return;
    }

    /* 重新初始化I2C外设 */
    HAL_I2C_DeInit(hi2c);
    HAL_I2C_Init(hi2c);

    /* 恢复就绪状态 */
    switch (instance)
    {
        case I2C_INSTANCE_CAMERA:
            hi2c_camera.state = I2C_STATE_READY;
            break;
        case I2C_INSTANCE_IMU:
            hi2c_imu.state = I2C_STATE_READY;
            break;
        default:
            break;
    }
}
