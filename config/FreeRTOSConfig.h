/*
 * Default FreeRTOS configuration of the PlatformIO library FreeRTOS-Kernel.
 *
 * To change it, copy this file to the `include` folder of your project: the library then
 * uses your copy. A single value can also be set in platformio.ini:
 *
 *     build_flags = -D configTOTAL_HEAP_SIZE=20480
 *
 * All options: https://www.freertos.org/a00110.html
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#if defined(__linux__) || defined(__APPLE__) || defined(_WIN32)
#define FREERTOS_ON_COMPUTER 1
#include <limits.h>
#else
#include <stdint.h>
/* The clock that the startup code or SystemClock_Config() has set */
extern uint32_t SystemCoreClock;
#define configCPU_CLOCK_HZ SystemCoreClock
#endif

/* ---- Scheduler --------------------------------------------------------------------- */

#define configUSE_PREEMPTION 1
#define configUSE_TIME_SLICING 1

/* Ticks per second. 1000 gives delays in steps of 1 ms. */
#ifndef configTICK_RATE_HZ
#define configTICK_RATE_HZ 1000
#endif

/* Priorities 0 (lowest, idle task) to 6 (highest) */
#ifndef configMAX_PRIORITIES
#define configMAX_PRIORITIES 7
#endif

#define configTICK_TYPE_WIDTH_IN_BITS TICK_TYPE_WIDTH_32_BITS
#define configMAX_TASK_NAME_LEN 16
#define configIDLE_SHOULD_YIELD 1

/* ---- Memory ------------------------------------------------------------------------ */

/* Stack of the idle task, and a useful smallest stack for simple tasks.
 * The unit is a word of 4 bytes, not a byte: 128 are 512 bytes. */
#ifndef configMINIMAL_STACK_SIZE
#if defined(FREERTOS_ON_COMPUTER)
#define configMINIMAL_STACK_SIZE 4096
#else
#define configMINIMAL_STACK_SIZE 128
#endif
#endif

/* Memory for all tasks, queues and other objects, in bytes */
#ifndef configTOTAL_HEAP_SIZE
#if defined(FREERTOS_ON_COMPUTER)
#define configTOTAL_HEAP_SIZE (1024 * 1024)
#else
#define configTOTAL_HEAP_SIZE (8 * 1024)
#endif
#endif

#ifndef configSUPPORT_DYNAMIC_ALLOCATION
#define configSUPPORT_DYNAMIC_ALLOCATION 1
#endif
#ifndef configSUPPORT_STATIC_ALLOCATION
#define configSUPPORT_STATIC_ALLOCATION 1
#endif
/* The kernel brings the memory of its own tasks */
#define configKERNEL_PROVIDED_STATIC_MEMORY 1

/* ---- What is included -------------------------------------------------------------- */

#define configUSE_TASK_NOTIFICATIONS 1
#define configUSE_MUTEXES 1
#define configUSE_RECURSIVE_MUTEXES 1
#define configUSE_COUNTING_SEMAPHORES 1
#define configUSE_QUEUE_SETS 0

#define configUSE_TIMERS 1
#define configTIMER_TASK_PRIORITY (configMAX_PRIORITIES - 1)
#define configTIMER_QUEUE_LENGTH 10
#ifndef configTIMER_TASK_STACK_DEPTH
#define configTIMER_TASK_STACK_DEPTH (2 * configMINIMAL_STACK_SIZE)
#endif

#define INCLUDE_vTaskPrioritySet 1
#define INCLUDE_uxTaskPriorityGet 1
#define INCLUDE_vTaskDelete 1
#define INCLUDE_vTaskSuspend 1
#define INCLUDE_vTaskDelayUntil 1
#define INCLUDE_vTaskDelay 1
#define INCLUDE_xTaskGetSchedulerState 1
#define INCLUDE_xTaskGetCurrentTaskHandle 1
#define INCLUDE_uxTaskGetStackHighWaterMark 1
#define INCLUDE_eTaskGetState 1
#define INCLUDE_xTimerPendFunctionCall 1

/* ---- Finding errors ----------------------------------------------------------------- */

/* Names and numbers for debuggers, vTaskList() and uxTaskGetSystemState() */
#define configUSE_TRACE_FACILITY 1
#define configQUEUE_REGISTRY_SIZE 8

/* Check for a full stack and a full heap, and call the functions in src/freertos_hooks.c */
#if defined(FREERTOS_ON_COMPUTER)
#define configCHECK_FOR_STACK_OVERFLOW 0 /* the operating system owns the stacks */
#else
#define configCHECK_FOR_STACK_OVERFLOW 2
#endif
#define configUSE_MALLOC_FAILED_HOOK 1

#define configUSE_IDLE_HOOK 0
#define configUSE_TICK_HOOK 0

#ifdef __cplusplus
extern "C" {
#endif
void vAssertCalled(const char *pcFile, int iLine);
#ifdef __cplusplus
}
#endif
#define configASSERT(x) do { if (!(x)) vAssertCalled(__FILE__, __LINE__); } while (0)

/* ---- Interrupts of Cortex-M ---------------------------------------------------------- */

#if !defined(FREERTOS_ON_COMPUTER)

/* Number of priority bits in the chip: 4 in STM32, 3 in STM32L5 */
#ifndef configPRIO_BITS
#if defined(__NVIC_PRIO_BITS)
#define configPRIO_BITS __NVIC_PRIO_BITS
#elif defined(STM32L5) || defined(STM32L5xx) || defined(STM32L552xx) || defined(STM32L562xx)
#define configPRIO_BITS 3
#else
#define configPRIO_BITS 4
#endif
#endif

/*
 * Interrupts that call a FreeRTOS function (...FromISR) must have a priority NUMBER of
 * this value or higher. The STM32 HAL gives 0 to many interrupts, and 0 is not allowed:
 *
 *     HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);
 *
 * On Cortex-M0 and M0+ every priority is allowed.
 */
#ifndef configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5
#endif

#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configKERNEL_INTERRUPT_PRIORITY 255

/* Only for the ports of Cortex-M23 and M33 */
#define configENABLE_MPU 0
#define configENABLE_TRUSTZONE 0
#define configRUN_FREERTOS_SECURE_ONLY 1
#if defined(__ARM_FP)
#define configENABLE_FPU 1
#else
#define configENABLE_FPU 0
#endif
#define configENABLE_MVE 0

#endif

#endif /* FREERTOS_CONFIG_H */
