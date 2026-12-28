/*
 * Checks that the port, the interrupt handlers and the default configuration work together.
 * It prints one line for each check and "ALL TESTS PASSED" at the end.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "FreeRTOS.h"
#include "event_groups.h"
#include "message_buffer.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
#include "timers.h"

#include "board.h"

#if defined(USE_HAL_DRIVER)
extern uint32_t HAL_GetTick(void);
extern void HAL_Delay(uint32_t);
#endif

/* For a debugger or simulator without a serial port */
volatile int tests_run, tests_failed, tests_done;

#define failures tests_failed

static void check(int ok, const char *name)
{
    char line[80];

    tests_run++;
    if (!ok) {
        failures++;
    }
    snprintf(line, sizeof(line), "%s %s\r\n", ok ? "PASS" : "FAIL", name);
    board_print(line);
}

/* --- floating point registers must survive a task switch ---
 * The tasks calculate for a fixed time, not a fixed number of rounds: a chip without a
 * floating point unit that runs at 4 MHz is thousands of times slower than a computer. */
static volatile int fpu_stop, fpu_errors, fpu_ended;
static volatile int fpu_rounds[2];

static void fpu_task(void *arg)
{
    int index = (int) (intptr_t) arg;
    volatile float start = index ? 7.0f : 1.0f;

    while (!fpu_stop) {
        float a = start, b = start * 2, c = start * 3, d = start * 5;

        for (int i = 0; i < 100; i++) {
            a += 1.0f, b += 1.0f, c += 1.0f, d += 1.0f;
            if ((i % 10) == 0) {
                taskYIELD();
            }
        }
        if (a != start + 100 || b != start * 2 + 100 || c != start * 3 + 100 || d != start * 5 + 100) {
            fpu_errors++;
        }
        fpu_rounds[index]++;
    }
    fpu_ended++;
    vTaskDelete(NULL);
}

/* --- priority inheritance --- */
static SemaphoreHandle_t mutex;
static volatile UBaseType_t inherited;

static void low_task(void *arg)
{
    xSemaphoreTake(mutex, portMAX_DELAY);
    vTaskDelay(20);
    inherited = uxTaskPriorityGet(NULL);
    xSemaphoreGive(mutex);
    xTaskNotifyGive((TaskHandle_t) arg);
    vTaskDelete(NULL);
}

/* --- a function of the project replaces the default of the library ---
 * The default stops the program, so the test cannot go on if it is used. */
static volatile int malloc_failed_calls;

void vApplicationMallocFailedHook(void)
{
    malloc_failed_calls++;
}

static volatile int timer_calls;

static void timer_callback(TimerHandle_t timer)
{
    (void) timer;
    timer_calls++;
}

static void echo_task(void *arg)
{
    QueueHandle_t *queues = arg;
    int value;

    for (;;) {
        xQueueReceive(queues[0], &value, portMAX_DELAY);
        value *= 2;
        xQueueSend(queues[1], &value, portMAX_DELAY);
    }
}

static void test_task(void *arg)
{
    TickType_t before;

    (void) arg;

    before = xTaskGetTickCount();
    vTaskDelay(100);
    check(xTaskGetTickCount() - before >= 100 && xTaskGetTickCount() - before <= 105, "vTaskDelay");

#if defined(USE_HAL_DRIVER)
    {
        uint32_t hal = HAL_GetTick();
        uint32_t ms;

        before = xTaskGetTickCount();
        vTaskDelay(pdMS_TO_TICKS(100));
        ms = (xTaskGetTickCount() - before) * portTICK_PERIOD_MS;
        hal = HAL_GetTick() - hal;
        check(hal + portTICK_PERIOD_MS >= ms && hal <= ms + portTICK_PERIOD_MS, "HAL_GetTick follows the kernel");
        before = xTaskGetTickCount();
        HAL_Delay(50);
        ms = (xTaskGetTickCount() - before) * portTICK_PERIOD_MS;
        check(ms >= 50 && ms <= 75, "HAL_Delay in a task");
    }
#endif

    {
        QueueHandle_t queues[2] = {xQueueCreate(4, sizeof(int)), xQueueCreate(4, sizeof(int))};
        TaskHandle_t echo;
        int sum = 0;

        xTaskCreate(echo_task, "echo", configMINIMAL_STACK_SIZE, queues, 4, &echo);
        for (int i = 1; i <= 100; i++) {
            int value = i;

            xQueueSend(queues[0], &value, portMAX_DELAY);
            xQueueReceive(queues[1], &value, portMAX_DELAY);
            sum += value;
        }
        vTaskDelete(echo);
        check(sum == 10100, "queue, 200 messages");
        vQueueDelete(queues[0]);
        vQueueDelete(queues[1]);
    }

    mutex = xSemaphoreCreateMutex();
    xTaskCreate(low_task, "low", configMINIMAL_STACK_SIZE, xTaskGetCurrentTaskHandle(), 1, NULL);
    vTaskDelay(5);
    xSemaphoreTake(mutex, portMAX_DELAY);
    xSemaphoreGive(mutex);
    ulTaskNotifyTake(pdTRUE, 100);
    check(inherited == uxTaskPriorityGet(NULL), "mutex lends its priority");

    {
        TimerHandle_t timer = xTimerCreate("timer", 10, pdTRUE, NULL, timer_callback);

        xTimerStart(timer, portMAX_DELAY);
        vTaskDelay(105);
        xTimerStop(timer, portMAX_DELAY);
        check(timer_calls >= 9 && timer_calls <= 11, "software timer");
    }

    xTaskCreate(fpu_task, "fpu1", 2 * configMINIMAL_STACK_SIZE, (void *) 0, 2, NULL);
    xTaskCreate(fpu_task, "fpu2", 2 * configMINIMAL_STACK_SIZE, (void *) 1, 2, NULL);
    vTaskDelay(pdMS_TO_TICKS(1000));
    fpu_stop = 1;
    for (int i = 0; i < 100 && fpu_ended < 2; i++) {
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    check(fpu_ended == 2 && fpu_rounds[0] > 1 && fpu_rounds[1] > 1 && fpu_errors == 0,
          "floating point in two tasks");

    vTaskDelay(20); /* the idle task frees the memory of deleted tasks */
    {
        size_t free_before = xPortGetFreeHeapSize();
        void *block = pvPortMalloc(100);

        vPortFree(block);
        check(block && xPortGetFreeHeapSize() == free_before, "heap");
    }

    check(pvPortMalloc(configTOTAL_HEAP_SIZE) == NULL && malloc_failed_calls == 1,
          "own vApplicationMallocFailedHook replaces the default");

    check(uxTaskGetStackHighWaterMark(NULL) > 0, "stack is large enough");

    tests_done = 1;
#if defined(__linux__) || defined(__APPLE__) || defined(_WIN32)
    board_print(failures ? "TESTS FAILED\r\n" : "ALL TESTS PASSED\r\n");
    exit(failures);
#else
    /* Again and again: a serial monitor often opens after the test has started */
    for (;;) {
        char line[64];

        snprintf(line, sizeof(line), "%s: %d checks, %d failed\r\n",
                 failures ? "TESTS FAILED" : "ALL TESTS PASSED", tests_run, tests_failed);
        board_print(line);
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
#endif
}

int main(void)
{
    board_init();
    xTaskCreate(test_task, "test", 4 * configMINIMAL_STACK_SIZE, NULL, 3, NULL);
    vTaskStartScheduler();
    return 1;
}
