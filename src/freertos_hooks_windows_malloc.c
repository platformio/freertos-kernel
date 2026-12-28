/*
 * Windows only: the default vApplicationMallocFailedHook(), see freertos_hooks.c.
 *
 * The MinGW linker does not always resolve weak functions, so on Windows this default is
 * a plain function in a file of its own. The linker takes it from the library only when
 * the project has none: write vApplicationMallocFailedHook() in your project and yours is used.
 */
#if defined(_WIN32)

#include <stdio.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include "task.h"

#if (configUSE_MALLOC_FAILED_HOOK == 1)
/* The heap is too small: raise configTOTAL_HEAP_SIZE */
void vApplicationMallocFailedHook(void)
{
    fprintf(stderr, "FreeRTOS: out of memory: raise configTOTAL_HEAP_SIZE\n");
    abort();
}
#endif

#endif
