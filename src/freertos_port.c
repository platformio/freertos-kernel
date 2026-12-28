/*
 * Compiles the selected official port and connects it to the interrupt vectors.
 *
 * Three handlers must reach the kernel: SVC, PendSV and SysTick. Forgetting one of them,
 * or losing the 1 ms tick of the STM32 HAL, are the usual reasons why a first FreeRTOS
 * project stops right after vTaskStartScheduler(). This file takes care of both.
 *
 * FREERTOS_SYSTICK_HANDLER
 *   1 (default)  SysTick_Handler() is defined here. It drives the kernel and the HAL.
 *   0            you define SysTick_Handler() and call xPortSysTickHandler() from it.
 */
#include "freertos_port_select.h"

#if defined(FREERTOS_PORT_WINDOWS)
#include "../kernel/portable/MSVC-MingW/port.c"

#elif defined(FREERTOS_PORT_POSIX)
#include "../kernel/portable/ThirdParty/GCC/Posix/port.c"

#else /* Cortex-M */

#include "FreeRTOSConfig.h"

#ifndef FREERTOS_SYSTICK_HANDLER
#define FREERTOS_SYSTICK_HANDLER 1
#endif

/* The older ports use their own names for the handlers. The names of the vector table
 * may already be in FreeRTOSConfig.h; both ways work. */
#ifndef vPortSVCHandler
#define vPortSVCHandler SVC_Handler
#endif
#ifndef xPortPendSVHandler
#define xPortPendSVHandler PendSV_Handler
#endif

/* Whatever the port or the configuration calls it, the tick function of the kernel is
 * xPortSysTickHandler() here, and SysTick_Handler() is free for the function below. */
#undef xPortSysTickHandler
#define SysTick_Handler xPortSysTickHandler
#define xPortStartScheduler prvStartPort

#if defined(FREERTOS_PORT_CM0)
#include "../kernel/portable/GCC/ARM_CM0/port.c"
#elif defined(FREERTOS_PORT_CM3)
#include "../kernel/portable/GCC/ARM_CM3/port.c"
#elif defined(FREERTOS_PORT_CM4F)
#include "../kernel/portable/GCC/ARM_CM4F/port.c"
#elif defined(FREERTOS_PORT_CM7)
#include "../kernel/portable/GCC/ARM_CM7/r0p1/port.c"
#elif defined(FREERTOS_PORT_CM23)
#include "../kernel/portable/GCC/ARM_CM23_NTZ/non_secure/port.c"
#elif defined(FREERTOS_PORT_CM33)
#include "../kernel/portable/GCC/ARM_CM33_NTZ/non_secure/port.c"
#endif

#undef SysTick_Handler
#undef xPortStartScheduler

static volatile uint32_t ulKernelStarted = 0;

BaseType_t xPortStartScheduler(void);

BaseType_t xPortStartScheduler(void)
{
    ulKernelStarted = 1;
    return prvStartPort();
}

#if FREERTOS_SYSTICK_HANDLER

#if defined(USE_HAL_DRIVER)
/* Not #if: the configuration of STM32CubeMX says ((TickType_t)1000), which #if cannot read */
_Static_assert((configTICK_RATE_HZ <= 1000) && ((1000 % configTICK_RATE_HZ) == 0),
               "The STM32 HAL needs a tick of 1 ms. Set configTICK_RATE_HZ to 1000, 500, 250, 200, 125, "
               "100 ... or define FREERTOS_SYSTICK_HANDLER=0 and give the HAL its own timer.");

extern void HAL_IncTick(void);
#endif

void SysTick_Handler(void);

void SysTick_Handler(void)
{
#if defined(USE_HAL_DRIVER)
    /* Before the scheduler starts, HAL_Init() runs SysTick at 1 kHz. After that, one
     * tick of the kernel can be longer than 1 ms. */
    uint32_t ulMilliseconds = ulKernelStarted ? (1000 / configTICK_RATE_HZ) : 1;

    while (ulMilliseconds--)
    {
        HAL_IncTick();
    }
#endif

    if (ulKernelStarted)
    {
        xPortSysTickHandler();
    }
}

#endif /* FREERTOS_SYSTICK_HANDLER */
#endif /* Cortex-M */
