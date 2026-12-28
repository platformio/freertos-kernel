/*
 * Memory for xTaskCreate(), xQueueCreate() and the others.
 *
 * FREERTOS_HEAP selects the official implementation, 1 to 5. The default is 4: memory can
 * be freed, and free blocks that touch are joined. 0 means that the project brings its own.
 */
#include "FreeRTOSConfig.h"

#ifndef FREERTOS_HEAP
#define FREERTOS_HEAP 4
#endif

#if !defined(configSUPPORT_DYNAMIC_ALLOCATION) || (configSUPPORT_DYNAMIC_ALLOCATION == 1)
#if FREERTOS_HEAP == 1
#include "../kernel/portable/MemMang/heap_1.c"
#elif FREERTOS_HEAP == 2
#include "../kernel/portable/MemMang/heap_2.c"
#elif FREERTOS_HEAP == 3
#include "../kernel/portable/MemMang/heap_3.c"
#elif FREERTOS_HEAP == 4
#include "../kernel/portable/MemMang/heap_4.c"
#elif FREERTOS_HEAP == 5
#include "../kernel/portable/MemMang/heap_5.c"
#elif FREERTOS_HEAP != 0
#error "FREERTOS_HEAP must be 0, 1, 2, 3, 4 or 5."
#endif
#endif
