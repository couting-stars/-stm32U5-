# STM32U5 智能眼镜项目配置指南

## 1. 新建 STM32CubeMX 项目

### 1.1 芯片选择
- 打开 STM32CubeMX
- File → New Project
- 选择 STM32U5 系列（建议：STM32U575ZITxQ 或根据实际硬件选择）
- 点击 Start Project

---

## 2. 基础配置

### 2.1 系统核心 (SYS)
- 点击左侧 **SYS**
- **Debug** → **Serial Wire** (SWD)
- **Timebase Source** → **TIM6** (FreeRTOS 需要独立时基)

### 2.2 时钟配置 (Clock Configuration)
点击顶部 **Clock Configuration** 标签页：

1. **HSE** (外部晶振) → 25MHz (根据实际晶振调整)
2. **PLL1** 配置：
   - PLL Source: HSE
   - PLL1M: 5
   - PLL1N: 160
   - PLL1P: 2
   - PLL1Q: 4
   - PLL1R: 2
3. **System Clock Mux**: PLL1CLK
4. **HCLK**: 160 MHz
5. **APB1**: 160 MHz
6. **APB2**: 160 MHz
7. **APB3**: 160 MHz
8. **USB 时钟**: PLL1Q (48 MHz)

### 2.3 电源配置 (PWR)
- 点击左侧 **PWR**
- **Voltage Scaling**: Range 1 (高性能模式)
- **Low Power Mode**: 保持默认

### 2.4 内存配置 (Linker Settings)
在 **Project Manager → Linker Settings** 标签页：

- **RAM1**: 0x20000000, 64KB (默认 SRAM1)
- **RAM2**: 0x20010000, 384KB (保留给摄像头双缓冲)

如需将摄像头缓冲区放到 SRAM4：

- **RAM3 (SRAM4)**: 0x24000000, 256KB

---

## 3. FreeRTOS 配置

### 3.1 启用 FreeRTOS
- 点击左侧 **Middleware and Software Packs** → **FREERTOS**
- **Mode**: CMSIS_RTOS_V2
- **Interface**: Cortex-M33

### 3.2 FreeRTOS 参数配置
在 **Configuration** 标签页：

- **MEM_SIZE**: 16384 (16KB 堆空间)
- **MINIMAL_STACK_SIZE**: 256
- **MAX_TASK_NAME_LEN**: 16
- **USE_MUTEXES**: Enabled
- **USE_RECURSIVE_MUTEXES**: Enabled
- **USE_COUNTING_SEMAPHORES**: Enabled
- **QUEUE_REGISTRY_SIZE**: 8
- **USE_APPLICATION_TASK_TAG**: Enabled
- **ENABLE_BACKWARD_COMPATIBILITY**: Enabled
- **NUM_PRIORITIES**: 16
- **IDLE_SHOULD_YIELD**: Enabled

### 3.3 添加任务
在 **Tasks and Queues** 标签页添加以下任务：

| 任务名称 | 优先级 | 堆栈大小 | 入口函数 |
|---------|--------|---------|---------|
| CameraTask | Priority high | 512 | StartCameraTask |
| AudioTask | Priority above normal | 512 | StartAudioTask |
| USBTask | Priority normal | 512 | StartUSBTask |
| IMUTask | Priority below normal | 256 | StartIMUTask |

---

## 4. DCMI 摄像头配置

### 4.1 启用 DCMI
- 点击左侧 **DCMI**
- **Mode**: Slave 8 bits External Synchro
- **Pixel Clock Polarity**: Falling edge active (根据摄像头模组调整)
- **Horizontal Synchronization Polarity**: Low active (VSYNC)
- **Vertical Synchronization Polarity**: Low active (HSYNC)

### 4.2 DCMI DMA 配置
在 **DMA Settings** 标签页：
- 点击 **Add**
- **DMA Request**: DCMI
- **Channel**: DMA1_Stream0
- **Direction**: Peripheral To Memory
- **Priority**: Very High
- **Mode**: Circular
- **Data Width**: Word (Word)
- **Use FIFO**: Enabled
- **FIFO Threshold**: Full

### 4.3 引脚配置 (GPIO)
在 **GPIO Settings** 标签页确认引脚分配（根据实际硬件）：

| 功能 | 引脚 | 模式 |
|-----|-----|-----|
| DCMI_D0 | PA9 | Alternate Function Push Pull |
| DCMI_D1 | PA10 | Alternate Function Push Pull |
| DCMI_D2 | PA11 | Alternate Function Push Pull |
| DCMI_D3 | PA12 | Alternate Function Push Pull |
| DCMI_D4 | PB6 | Alternate Function Push Pull |
| DCMI_D5 | PB7 | Alternate Function Push Pull |
| DCMI_D6 | PB8 | Alternate Function Push Pull |
| DCMI_D7 | PB9 | Alternate Function Push Pull |
| DCMI_PIXCLK | PA6 | Alternate Function Push Pull |
| DCMI_HSYNC | PA4 | Alternate Function Push Pull |
| DCMI_VSYNC | PB7 | Alternate Function Push Pull |
| CAM_PWDN | 任意GPIO | Output Push Pull |
| CAM_RESET | 任意GPIO | Output Push Pull |
| CAM_SCL | I2Cx_SCL | I2C |
| CAM_SDA | I2Cx_SDA | I2C |

### 4.4 I2C 配置 (摄像头控制)
- 点击左侧 **I2C1** (或其他 I2C)
- **Mode**: I2C
- **Speed Mode**: Fast Mode (400 KHz)
- **Clock Speed**: 400000 Hz

---

## 5. SAI 音频配置

### 5.1 启用 SAI
- 点击左侧 **SAI1**
- **Mode**: Master Receive (麦克风输入)
- **Protocol**: I2S
- **Data Size**: 16 bits on 16 bits frame
- **Audio Frequency**: 48 kHz
- **MCLK Output**: Disabled (或启用如果 codec 需要)

### 5.2 SAI DMA 配置
在 **DMA Settings** 标签页：
- 点击 **Add**
- **DMA Request**: SAI1_A
- **Channel**: DMA1_Stream1
- **Direction**: Peripheral To Memory
- **Priority**: High
- **Mode**: Circular
- **Data Width**: Half Word (Half Word)

### 5.3 引脚配置
| 功能 | 引脚 |
|-----|-----|
| SAI1_SD_A | PE2 |
| SAI1_FS_A | PE4 |
| SAI1_SCK_A | PE5 |
| SAI1_MCLK_A | PE6 |

---

## 6. USB 复合设备配置

### 6.1 启用 USB
- 点击左侧 **Connectivity** → **USB_OTG_FS**
- **Mode**: Device Only
- **Speed**: Full Speed
- **Low Power**: Disabled
- **Wake-up Feature**: Disabled

### 6.2 USB 设备类配置
- 点击左侧 **Middleware and Software Packs** → **USB_DEVICE**
- **Class For FS IP**: Composite Device (Class III)

### 6.3 复合设备配置
在 **Configuration** 标签页：

#### Video Class (UVC)
- **Enable Video Class**: Checked
- **Video Streaming**: Enabled
- **Video Format**: MJPEG (推荐，压缩率高)
- **Frame Width**: 640
- **Frame Height**: 480
- **Frame Rate**: 30
- **Payload Format**: MJPEG

#### Audio Class (UAC)
- **Enable Audio Class**: Checked
- **Audio Type**: Microphone (Input)
- **Sample Frequency**: 48000 Hz
- **Bit Resolution**: 16 bits
- **Channels**: 1 (Mono)

#### CDC Class
- **Enable CDC Class**: Checked
- **Virtual COM Port**: Enabled
- **Baud Rate**: 115200 (默认)

---

## 7. 生成代码

### 7.1 项目设置
点击顶部 **Project Manager** 标签页：

**Project** 标签：
- **Project Name**: STM32U5_Glass
- **Project Location**: 选择你的工作目录
- **Toolchain/IDE**: MDK-ARM V5
- **Firmware Package**: 选择最新的 STM32CubeU5 固件包

**Code Generator** 标签：
- ✅ Copy only the necessary library files
- ✅ Generate peripheral initialization as a pair of '.c/.h' files per peripheral
- ✅ Delete previously generated files when not re-generated
- ✅ Set all free pins as analog (to optimize the power consumption)
- ✅ Generate Makefile

### 7.2 生成代码
点击右上角 **GENERATE CODE**

---

## 8. Keil 项目补充代码

生成项目后，在 Keil 中打开，需要在以下位置添加用户代码。

### 8.1 添加源文件到工程
将以下文件添加到 Keil 工程中：
- `buffers.c` → Core/Src 组
- `app_tasks.c` → Core/Src 组
- `usb_callbacks.c` → Core/Src 组
- `buffers.h`、`app_tasks.h`、`usb_callbacks.h` → Core/Inc 目录

### 8.2 freertos.c 用户代码位置

在 `freertos.c` 的任务入口函数中：

```c
/* USER CODE BEGIN Header_StartCameraTask */
void StartCameraTask(void *argument);
/* USER CODE END Header_StartCameraTask */
```

在任务函数定义处替换为我们的实现：

```c
/* USER CODE BEGIN Includes */
#include "app_tasks.h"
/* USER CODE END Includes */

/* USER CODE BEGIN 4 */
extern void StartCameraTask(void *argument);
/* USER CODE END 4 */
```

### 8.3 main.c 用户代码位置

在 `main.c` 中：

```c
/* USER CODE BEGIN Includes */
#include "app_tasks.h"
/* USER CODE END Includes */
```

在 `/* USER CODE BEGIN 2 */ 和 /* USER CODE END 2 */` 之间启动 FreeRTOS 内核后，创建任务：

```c
/* USER CODE BEGIN 2 */
osKernelStart();

/* 创建 FreeRTOS 任务 */
osThreadNew(StartCameraTask, NULL, &CameraTask_attributes);
osThreadNew(StartAudioTask, NULL, &AudioTask_attributes);
osThreadNew(StartUSBTask, NULL, &USBTask_attributes);
osThreadNew(StartIMUTask, NULL, &IMUTask_attributes);
/* USER CODE END 2 */
```

---

## 9. 内存布局说明

### 9.1 默认内存布局
```
0x20000000 ┌─────────────────┐ SRAM1 (64KB) - 常规变量、堆、栈
           │ FreeRTOS 堆     │
           │ 任务栈          │
           │ 环形缓冲        │
0x20010000 └─────────────────┘

0x24000000 ┌─────────────────┐ SRAM4 (256KB) - 摄像头双缓冲
           │ 摄像头 Buf0    │ 640×480×2 = 614400 bytes
0x2401E000 ├─────────────────┤
           │ 摄像头 Buf1    │ 614400 bytes
0x2403C000 └─────────────────┘
```

### 9.2 在链接脚本中配置 SRAM4
如果需要将摄像头缓冲区放到 SRAM4，修改 `.sct` 链接脚本：

```分散加载文件
LR_IROM1 0x08000000 0x00200000 {
  ER_IROM1 0x08000000 0x00200000 {
   *.o (RESET, +First)
   *(InRoot$$Sections)
   .ANY (+RO)
  }
  RW_IRAM1 0x20000000 0x00010000 {
   .ANY (+RW +ZI)
  }
  RW_IRAM2 0x24000000 0x00040000 {
   cameraBuf0.o (+ZI)
   cameraBuf1.o (+ZI)
  }
}
```

---

## 10. 关键约束

- ✅ 只使用 **HAL 库**（不使用 LL 库）
- ✅ 无 `HAL_Delay()`，使用 FreeRTOS 任务阻塞
- ✅ 双缓冲 Ping-Pong 机制处理图像/音频数据
- ✅ DMA 传输，无 CPU 阻塞
- ✅ 摄像头缓冲区可配置到 SRAM4（高带宽）
