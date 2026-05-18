#ifndef FREERTOS_CFG_H
#define FREERTOS_CFG_H

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"
#include "event_groups.h"

#define FREERTOS_VERSION_10_4_3  1

#define configUSE_PREEMPTION                     1
#define configUSE_TIME_SLICING                   1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION  1

#define configUSE_MINIMAL_IDLE_HOOK              0
#define configUSE_IDLE_HOOK                      1
#define configUSE_TICK_HOOK                      0
#define configUSE_MALLOC_FAILED_HOOK             1
#define configCHECK_FOR_STACK_OVERFLOW            2

#define configCPU_CLOCK_HZ                       160000000
#define configSYSTICK_CLOCK_HZ                   160000000
#define configTICK_RATE_HZ                      1000
#define configMAX_PRIORITIES                     16
#define configMINIMAL_STACK_SIZE                 256
#define configMAX_TASK_NAME_LEN                  16

#define configTOTAL_HEAP_SIZE                    16384
#define configSUPPORT_DYNAMIC_ALLOCATION          1
#define configSUPPORT_STATIC_ALLOCATION           0

#define configQUEUE_REGISTRY_SIZE                8

#define configUSE_MUTEXES                        1
#define configUSE_RECURSIVE_MUTEXES              1
#define configUSE_COUNTING_SEMAPHORES            1
#define configUSE_SEMAPHORES                      1
#define configUSE_TIMERS                          1
#define configTIMER_TASK_PRIORITY                (configMAX_PRIORITIES - 1)
#define configTIMER_QUEUE_LENGTH                 4
#define configTIMER_TASK_STACK_DEPTH             256

#define configUSE_16_BIT_TICKS                  0
#define configUSE_TASK_NOTIFICATIONS             1
#define configUSE_TRACE_FACILITY                 1
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

#define configENABLE_BACKWARD_COMPATIBILITY     1
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS  4

#define configKERNEL_PROHIBITED_ALLOCATIONS       1

#define configAPPLICATION_ALLOCATED_HEAP          0

#define configUSE_NEWLIB_REENTRANT               0

#define configUSE_GLIBC_PRINTF                   0

#define INCLUDE_vTaskDelay                       1
#define INCLUDE_xTaskDelayUntil                 1
#define INCLUDE_vTaskDelete                      1
#define INCLUDE_xTaskCreate                      1
#define INCLUDE_vTaskSuspend                     1
#define INCLUDE_xTaskResume                      1
#define INCLUDE_vTaskPrioritySet                 1
#define INCLUDE_uxTaskPriorityGet                1
#define INCLUDE_vTaskIncrementTick               1
#define INCLUDE_xTaskGetTickCount                1
#define INCLUDE_xTaskGetIdleTaskHandle           1
#define INCLUDE_xQueueGetMutexHolder             1
#define INCLUDE_vSemaphoreCreateBinary           1
#define INCLUDE_xSemaphoreTake                   1
#define INCLUDE_xSemaphoreGive                   1
#define INCLUDE_xSemaphoreCreateMutex            1
#define INCLUDE_xQueueSend                       1
#define INCLUDE_xQueueReceive                    1
#define INCLUDE_xQueuePeek                      1
#define INCLUDE_xQueueGenericSend                1
#define INCLUDE_xQueueGenericReceive             1
#define INCLUDE_xEventGroupSetBits               1
#define INCLUDE_xEventGroupClearBits             1
#define INCLUDE_xEventGroupWaitBits             1
#define INCLUDE_xEventGroupCreate               1
#define INCLUDE_pvTimerGetTimerID               1
#define INCLUDE_xTimerGetTimerDaemonTaskHandle  1
#define INCLUDE_pcTaskGetTaskName               1
#define INCLUDE_uxTimerGetTimerNumber           1
#define INCLUDE_xTimerIsTimerActive             1
#define INCLUDE_eTaskGetState                   1

#define vPortSVCHandler    SVC_Handler
#define xPortPendSVHandler PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

#if configCHECK_FOR_STACK_OVERFLOW > 0
extern void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);
#define configAPPLICATION_STACK_OVERFLOW_HOOK(v,x) vApplicationStackOverflowHook(v,x)
#endif

#if configUSE_MALLOC_FAILED_HOOK > 0
extern void vApplicationMallocFailedHook(void);
#define configMALLOC_FAILED_HOOK() vApplicationMallocFailedHook()
#endif

#if configUSE_IDLE_HOOK > 0
extern void vApplicationIdleHook(void);
#define configIDLE_HOOK() vApplicationIdleHook()
#endif

#endif
