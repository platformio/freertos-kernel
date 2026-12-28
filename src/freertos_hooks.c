/*
 * What happens after an error, if the project does not decide it.
 *
 * All functions are weak: write a function with the same name in your project and yours is
 * used. The defaults stop the program at a place that a debugger shows by name.
 */
#include "FreeRTOS.h"
#include "task.h"

#if !defined(_WIN32) /* Windows: see freertos_hooks_windows_*.c */

#define FREERTOS_WEAK __attribute__((weak))

/* Read these in a debugger after a stop */
const char *volatile pcFreeRTOSStoppedIn = NULL;
volatile int iFreeRTOSStoppedAtLine = 0;

#if defined(__linux__) || defined(__APPLE__)

#include <stdio.h>
#include <stdlib.h>

static void prvStop(const char *pcReason, const char *pcWhere, int iLine)
{
    fprintf(stderr, "FreeRTOS: %s: %s", pcReason, pcWhere);
    if (iLine)
    {
        fprintf(stderr, ":%d", iLine);
    }
    fprintf(stderr, "\n");
    abort();
}

#else

static void prvStop(const char *pcReason, const char *pcWhere, int iLine)
{
    (void) pcReason;
    pcFreeRTOSStoppedIn = pcWhere;
    iFreeRTOSStoppedAtLine = iLine;
    __asm volatile("cpsid i");
    for (;;)
    {
    }
}

#endif

/* A rule of the kernel was broken: `file` and `line` say where */
void vAssertCalled(const char *pcFile, int iLine);

FREERTOS_WEAK void vAssertCalled(const char *pcFile, int iLine)
{
    prvStop("assertion failed", pcFile, iLine);
}

#if (configCHECK_FOR_STACK_OVERFLOW > 0)
/* A task used more stack than it has: give it more in xTaskCreate() */
FREERTOS_WEAK void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void) xTask;
    prvStop("stack overflow in task", pcTaskName, 0);
}
#endif

#if (configUSE_MALLOC_FAILED_HOOK == 1)
/* The heap is too small: raise configTOTAL_HEAP_SIZE */
FREERTOS_WEAK void vApplicationMallocFailedHook(void)
{
    prvStop("out of memory", "raise configTOTAL_HEAP_SIZE", 0);
}
#endif

#endif /* !_WIN32 */
