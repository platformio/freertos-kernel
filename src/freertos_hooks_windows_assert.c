/*
 * Windows only: the default vAssertCalled(), see freertos_hooks.c.
 *
 * The MinGW linker does not always resolve weak functions, so on Windows this default is
 * a plain function in a file of its own. The linker takes it from the library only when
 * the project has none: write vAssertCalled() in your project and yours is used.
 */
#if defined(_WIN32)

#include <stdio.h>
#include <stdlib.h>

void vAssertCalled(const char *pcFile, int iLine);

/* A rule of the kernel was broken: `file` and `line` say where */
void vAssertCalled(const char *pcFile, int iLine)
{
    fprintf(stderr, "FreeRTOS: assertion failed: %s:%d\n", pcFile, iLine);
    abort();
}

#endif
