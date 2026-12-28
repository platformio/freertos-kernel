/*
 * One task measures, another one reports. A queue carries the values between them, so no
 * variable is shared and nothing can be read while it is half written.
 *
 * All memory is reserved by the compiler (the ...Static functions). If the program fits
 * into the chip, it cannot run out of memory later.
 */
#include <stdio.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "board.h"

typedef struct {
    TickType_t time;
    int temperature; /* in tenths of a degree */
} reading_t;

#define QUEUE_LENGTH 8

static QueueHandle_t readings;
static StaticQueue_t readings_state;
static uint8_t readings_memory[QUEUE_LENGTH * sizeof(reading_t)];

static StaticTask_t sensor_state, report_state;
static StackType_t sensor_stack[configMINIMAL_STACK_SIZE];
static StackType_t report_stack[2 * configMINIMAL_STACK_SIZE];

/* Stands for a real sensor, so that the example needs no wires */
static int read_temperature(void)
{
    static int value = 200;

    value += (value < 230) ? 5 : -30;
    return value;
}

static void sensor_task(void *arg)
{
    TickType_t next = xTaskGetTickCount();

    (void) arg;

    for (;;) {
        reading_t reading = {.time = xTaskGetTickCount(), .temperature = read_temperature()};

        /* Do not wait when the queue is full: a new value is better than an old one */
        if (xQueueSend(readings, &reading, 0) != pdPASS) {
            board_print("queue is full, value lost\r\n");
        }
        /* Exactly every 250 ms, however long the work above takes */
        vTaskDelayUntil(&next, pdMS_TO_TICKS(250));
    }
}

static void report_task(void *arg)
{
    reading_t reading;
    char line[64];

    (void) arg;

    for (;;) {
        /* Sleeps until a value arrives; needs no processor time while it waits */
        if (xQueueReceive(readings, &reading, portMAX_DELAY) == pdPASS) {
            snprintf(line, sizeof(line), "%6lu ms  %d.%d C\r\n",
                     (unsigned long) (reading.time * portTICK_PERIOD_MS), reading.temperature / 10,
                     reading.temperature % 10);
            board_print(line);
        }
    }
}

int main(void)
{
    board_init();

    readings = xQueueCreateStatic(QUEUE_LENGTH, sizeof(reading_t), readings_memory, &readings_state);

    /* The sensor has the higher priority: its rhythm is more important than the text */
    xTaskCreateStatic(sensor_task, "sensor", configMINIMAL_STACK_SIZE, NULL, 2, sensor_stack,
                      &sensor_state);
    xTaskCreateStatic(report_task, "report", 2 * configMINIMAL_STACK_SIZE, NULL, 1, report_stack,
                      &report_state);

    vTaskStartScheduler(); /* does not return */
    return 0;
}
