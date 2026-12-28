/*
 * The blue button wakes a task.
 *
 * An interrupt must be short, so it only sends a notification. The slow work, here
 * printing, is done by a task. The task needs no processor time while it waits.
 */
#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#include "board.h"

#if defined(STM32F7)
#include "stm32f7xx_hal.h"
#else
#include "stm32l4xx_hal.h"
#endif

static TaskHandle_t button_task_handle;

/* Both Nucleo boards: button on PC13, pressed = high on the F767ZI, low on the L476RG */
static void button_init(void)
{
    GPIO_InitTypeDef pin = {0};

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    pin.Pin = GPIO_PIN_13;
#if defined(STM32F7)
    pin.Mode = GPIO_MODE_IT_RISING;
#else
    pin.Mode = GPIO_MODE_IT_FALLING;
#endif
    HAL_GPIO_Init(GPIOC, &pin);

    /*
     * This number matters. An interrupt that calls FreeRTOS must have a priority number of
     * configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY (5) or higher. With 0 to 4 the kernel
     * stops in vAssertCalled(), because such an interrupt could damage its lists.
     */
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

void EXTI15_10_IRQHandler(void)
{
    BaseType_t woken = pdFALSE;

    __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_13);
    vTaskNotifyGiveFromISR(button_task_handle, &woken);
    /* If a more important task is ready now, run it at once and not at the next tick */
    portYIELD_FROM_ISR(woken);
}

static void button_task(void *arg)
{
    char line[48];
    unsigned count = 0;

    (void) arg;

    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        snprintf(line, sizeof(line), "button pressed %u times\r\n", ++count);
        board_print(line);
        board_led_toggle();
    }
}

int main(void)
{
    board_init();
    xTaskCreate(button_task, "button", 2 * configMINIMAL_STACK_SIZE, NULL, 2, &button_task_handle);
    button_init(); /* after the task exists: the interrupt uses its handle */
    board_print("press the blue button\r\n");
    vTaskStartScheduler(); /* does not return */
    return 0;
}
