/*
 * Two tasks that know nothing about each other: one blinks, one reports.
 *
 * In one big loop, a slow report would disturb the blinking. Here each task has its own
 * loop and its own rhythm, and FreeRTOS switches between them.
 */
#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"

static void blink_task(void *arg)
{
    (void) arg;

    for (;;) {
        board_led_toggle();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void report_task(void *arg)
{
    char line[48];

    (void) arg;

    for (;;) {
        snprintf(line, sizeof(line), "running for %lu ms\r\n",
                 (unsigned long) (xTaskGetTickCount() * portTICK_PERIOD_MS));
        board_print(line);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    board_init();

    /* function, name, stack in words (not bytes), argument, priority, handle */
    if (xTaskCreate(blink_task, "blink", configMINIMAL_STACK_SIZE, NULL, 1, NULL) != pdPASS ||
        xTaskCreate(report_task, "report", 2 * configMINIMAL_STACK_SIZE, NULL, 1, NULL) != pdPASS) {
        board_print("not enough memory for the tasks\r\n");
        return 1;
    }

    vTaskStartScheduler(); /* does not return */
    return 0;
}
