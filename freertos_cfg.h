/**
 ******************************************************************************
 * @file    freertos_cfg.h
 * @brief   FreeRTOS 配置文件
 *
 * 本文件定义了FreeRTOS内核的所有配置选项
 *
 * 主要配置:
 * - 内核调度器配置（抢占式、时间片）
 * - 内存管理配置（堆大小、动态分配）
 * - 任务配置（优先级、栈大小）
 * - 同步原语配置（互斥量、信号量、队列）
 * - 钩子函数配置（栈溢出、内存分配失败、空闲任务）
 ******************************************************************************
 */

#ifndef FREERTOS_CFG_H
#define FREERTOS_CFG_H

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"
#include "event_groups.h"

/** @brief FreeRTOS 版本号 (10.4.3) */
#define FREERTOS_VERSION_10_4_3  1

/*============================================================================*
 *                          内核调度器配置
 *============================================================================*/

/** @brief 启用抢占式调度（1=启用，0=协作式） */
#define configUSE_PREEMPTION                     1

/** @brief 启用时间片（相同优先级任务轮转） */
#define configUSE_TIME_SLICING                   1

/** @brief 使用优化的任务选择算法（针对ARM Cortex-M） */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION  1

/*============================================================================*
 *                          钩子函数配置
 *============================================================================*/

/** @brief 不使用最小空闲钩子 */
#define configUSE_MINIMAL_IDLE_HOOK              0

/** @brief 启用空闲任务钩子（空闲时调用） */
#define configUSE_IDLE_HOOK                      1

/** @brief 不使用Tick钩子 */
#define configUSE_TICK_HOOK                      0

/** @brief 启用内存分配失败钩子 */
#define configUSE_MALLOC_FAILED_HOOK             1

/** @brief 栈溢出检查方法（2=检查指针和模式） */
#define configCHECK_FOR_STACK_OVERFLOW            2

/*============================================================================*
 *                          时钟和时间配置
 *============================================================================*/

/** @brief CPU时钟频率 (160MHz) */
#define configCPU_CLOCK_HZ                       160000000

/** @brief SysTick时钟频率 */
#define configSYSTICK_CLOCK_HZ                   160000000

/** @brief Tick频率（1000Hz = 1ms一次Tick） */
#define configTICK_RATE_HZ                      1000

/*============================================================================*
 *                          任务配置
 *============================================================================*/

/** @brief 最大优先级数（0=最低） */
#define configMAX_PRIORITIES                     16

/** @brief 最小栈大小（字，空闲任务使用） */
#define configMINIMAL_STACK_SIZE                 256

/** @brief 任务名称最大长度 */
#define configMAX_TASK_NAME_LEN                  16

/*============================================================================*
 *                          内存管理配置
 *============================================================================*/

/** @brief 堆总大小（16KB） */
#define configTOTAL_HEAP_SIZE                    16384

/** @brief 支持动态内存分配 */
#define configSUPPORT_DYNAMIC_ALLOCATION          1

/** @brief 不支持静态内存分配 */
#define configSUPPORT_STATIC_ALLOCATION           0

/*============================================================================*
 *                          队列和同步原语配置
 *============================================================================*/

/** @brief 队列注册表大小（用于调试） */
#define configQUEUE_REGISTRY_SIZE                8

/** @brief 启用互斥量 */
#define configUSE_MUTEXES                        1

/** @brief 启用递归互斥量 */
#define configUSE_RECURSIVE_MUTEXES              1

/** @brief 启用计数信号量 */
#define configUSE_COUNTING_SEMAPHORES            1

/** @brief 启用信号量 */
#define configUSE_SEMAPHORES                      1

/** @brief 启用软件定时器 */
#define configUSE_TIMERS                          1

/** @brief 定时器任务优先级（仅次于最高优先级） */
#define configTIMER_TASK_PRIORITY                (configMAX_PRIORITIES - 1)

/** @brief 定时器命令队列长度 */
#define configTIMER_QUEUE_LENGTH                 4

/** @brief 定时器任务栈大小 */
#define configTIMER_TASK_STACK_DEPTH             256

/*============================================================================*
 *                          其他配置
 *============================================================================*/

/** @brief 使用32位Tick（0=32位，1=16位） */
#define configUSE_16_BIT_TICKS                  0

/** @brief 启用任务通知（轻量级同步） */
#define configUSE_TASK_NOTIFICATIONS             1

/** @brief 启用跟踪功能（调试用） */
#define configUSE_TRACE_FACILITY                 1

/** @brief 不启用统计格式化函数 */
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/** @brief 启用向后兼容性 */
#define configENABLE_BACKWARD_COMPATIBILITY     1

/** @brief 线程本地存储指针数量 */
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS  4

/** @brief 禁止在ISR中分配内存 */
#define configKERNEL_PROHIBITED_ALLOCATIONS       1

/** @brief 不使用应用程序分配的堆 */
#define configAPPLICATION_ALLOCATED_HEAP          0

/** @brief 不使用NewLib重入 */
#define configUSE_NEWLIB_REENTRANT               0

/** @brief 不使用GLIBC printf */
#define configUSE_GLIBC_PRINTF                   0

/*============================================================================*
 *                          包含的API函数
 *============================================================================*/

/** @brief 包含vTaskDelay函数 */
#define INCLUDE_vTaskDelay                       1

/** @brief 包含xTaskDelayUntil函数 */
#define INCLUDE_xTaskDelayUntil                 1

/** @brief 包含vTaskDelete函数 */
#define INCLUDE_vTaskDelete                      1

/** @brief 包含xTaskCreate函数 */
#define INCLUDE_xTaskCreate                      1

/** @brief 包含vTaskSuspend函数 */
#define INCLUDE_vTaskSuspend                     1

/** @brief 包含xTaskResume函数 */
#define INCLUDE_xTaskResume                      1

/** @brief 包含vTaskPrioritySet函数 */
#define INCLUDE_vTaskPrioritySet                 1

/** @brief 包含uxTaskPriorityGet函数 */
#define INCLUDE_uxTaskPriorityGet                1

/** @brief 包含vTaskIncrementTick函数 */
#define INCLUDE_vTaskIncrementTick               1

/** @brief 包含xTaskGetTickCount函数 */
#define INCLUDE_xTaskGetTickCount                1

/** @brief 包含xTaskGetIdleTaskHandle函数 */
#define INCLUDE_xTaskGetIdleTaskHandle           1

/** @brief 包含xQueueGetMutexHolder函数 */
#define INCLUDE_xQueueGetMutexHolder             1

/** @brief 包含vSemaphoreCreateBinary函数 */
#define INCLUDE_vSemaphoreCreateBinary           1

/** @brief 包含xSemaphoreTake函数 */
#define INCLUDE_xSemaphoreTake                   1

/** @brief 包含xSemaphoreGive函数 */
#define INCLUDE_xSemaphoreGive                   1

/** @brief 包含xSemaphoreCreateMutex函数 */
#define INCLUDE_xSemaphoreCreateMutex            1

/** @brief 包含xQueueSend函数 */
#define INCLUDE_xQueueSend                       1

/** @brief 包含xQueueReceive函数 */
#define INCLUDE_xQueueReceive                    1

/** @brief 包含xQueuePeek函数 */
#define INCLUDE_xQueuePeek                      1

/** @brief 包含xQueueGenericSend函数 */
#define INCLUDE_xQueueGenericSend                1

/** @brief 包含xQueueGenericReceive函数 */
#define INCLUDE_xQueueGenericReceive             1

/** @brief 包含xEventGroupSetBits函数 */
#define INCLUDE_xEventGroupSetBits               1

/** @brief 包含xEventGroupClearBits函数 */
#define INCLUDE_xEventGroupClearBits             1

/** @brief 包含xEventGroupWaitBits函数 */
#define INCLUDE_xEventGroupWaitBits             1

/** @brief 包含xEventGroupCreate函数 */
#define INCLUDE_xEventGroupCreate               1

/** @brief 包含pvTimerGetTimerID函数 */
#define INCLUDE_pvTimerGetTimerID               1

/** @brief 包含xTimerGetTimerDaemonTaskHandle函数 */
#define INCLUDE_xTimerGetTimerDaemonTaskHandle  1

/** @brief 包含pcTaskGetTaskName函数 */
#define INCLUDE_pcTaskGetTaskName               1

/** @brief 包含uxTimerGetTimerNumber函数 */
#define INCLUDE_uxTimerGetTimerNumber           1

/** @brief 包含xTimerIsTimerActive函数 */
#define INCLUDE_xTimerIsTimerActive             1

/** @brief 包含eTaskGetState函数 */
#define INCLUDE_eTaskGetState                   1

/*============================================================================*
 *                          中断处理函数映射
 *============================================================================*/

/** @brief 映射SVC中断处理函数 */
#define vPortSVCHandler    SVC_Handler

/** @brief 映射PendSV中断处理函数 */
#define xPortPendSVHandler PendSV_Handler

/** @brief 映射SysTick中断处理函数 */
#define xPortSysTickHandler SysTick_Handler

/*============================================================================*
 *                          钩子函数声明
 *============================================================================*/

#if configCHECK_FOR_STACK_OVERFLOW > 0
/** @brief 栈溢出钩子函数声明 */
extern void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);
#define configAPPLICATION_STACK_OVERFLOW_HOOK(v,x) vApplicationStackOverflowHook(v,x)
#endif

#if configUSE_MALLOC_FAILED_HOOK > 0
/** @brief 内存分配失败钩子函数声明 */
extern void vApplicationMallocFailedHook(void);
#define configMALLOC_FAILED_HOOK() vApplicationMallocFailedHook()
#endif

#if configUSE_IDLE_HOOK > 0
/** @brief 空闲任务钩子函数声明 */
extern void vApplicationIdleHook(void);
#define configIDLE_HOOK() vApplicationIdleHook()
#endif

#endif
