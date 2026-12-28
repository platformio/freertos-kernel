/* Your computer: the lamp is a line of text. */
#if defined(__linux__) || defined(__APPLE__) || defined(_WIN32)

#include "board.h"

#include <stdio.h>

void board_init(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
}

void board_led_toggle(void)
{
    static int on;

    on = !on;
    printf("LED %s\n", on ? "on" : "off");
}

void board_print(const char *text)
{
    fputs(text, stdout);
}

#endif
