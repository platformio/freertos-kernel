/* The only part that knows the hardware: a lamp and a serial port. */
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void board_init(void);
void board_led_toggle(void);
void board_print(const char *text);

#ifdef __cplusplus
}
#endif
