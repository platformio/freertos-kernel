/* Nucleo boards: green LED, and the serial port of the USB cable (115200 baud). */
#if defined(USE_HAL_DRIVER)

#include "board.h"

#include <string.h>

#if defined(STM32F767xx) /* Nucleo-F767ZI: LED on PB7, USART3 on PD8 */
#include "stm32f7xx_hal.h"
#define LED_PORT GPIOB
#define LED_PIN GPIO_PIN_7
#define UART USART3
#define UART_PORT GPIOD
#define UART_PIN GPIO_PIN_8
#define UART_AF GPIO_AF7_USART3
#define CLOCKS_ON()                                                                                \
    do {                                                                                           \
        __HAL_RCC_GPIOB_CLK_ENABLE();                                                              \
        __HAL_RCC_GPIOD_CLK_ENABLE();                                                              \
        __HAL_RCC_USART3_CLK_ENABLE();                                                             \
    } while (0)

#elif defined(STM32L476xx) /* Nucleo-L476RG: LED on PA5, USART2 on PA2 */
#include "stm32l4xx_hal.h"
#define LED_PORT GPIOA
#define LED_PIN GPIO_PIN_5
#define UART USART2
#define UART_PORT GPIOA
#define UART_PIN GPIO_PIN_2
#define UART_AF GPIO_AF7_USART2
#define CLOCKS_ON()                                                                                \
    do {                                                                                           \
        __HAL_RCC_GPIOA_CLK_ENABLE();                                                              \
        __HAL_RCC_USART2_CLK_ENABLE();                                                             \
    } while (0)

#elif defined(STM32F407xx) /* STM32F4 Discovery: LED on PD12, USART2 on PA2 */
#include "stm32f4xx_hal.h"
#define LED_PORT GPIOD
#define LED_PIN GPIO_PIN_12
#define UART USART2
#define UART_PORT GPIOA
#define UART_PIN GPIO_PIN_2
#define UART_AF GPIO_AF7_USART2
#define CLOCKS_ON()                                                                                \
    do {                                                                                           \
        __HAL_RCC_GPIOA_CLK_ENABLE();                                                              \
        __HAL_RCC_GPIOD_CLK_ENABLE();                                                              \
        __HAL_RCC_USART2_CLK_ENABLE();                                                             \
    } while (0)

#elif defined(STM32F072xB) /* STM32F072B Discovery: LED on PC6, USART1 on PA9 */
#include "stm32f0xx_hal.h"
#define LED_PORT GPIOC
#define LED_PIN GPIO_PIN_6
#define UART USART1
#define UART_PORT GPIOA
#define UART_PIN GPIO_PIN_9
#define UART_AF GPIO_AF1_USART1
#define CLOCKS_ON()                                                                                \
    do {                                                                                           \
        __HAL_RCC_GPIOA_CLK_ENABLE();                                                              \
        __HAL_RCC_GPIOC_CLK_ENABLE();                                                              \
        __HAL_RCC_USART1_CLK_ENABLE();                                                             \
    } while (0)

#elif defined(STM32L552xx) /* STM32L552: LED on PC7, USART1 on PA9 */
#include "stm32l5xx_hal.h"
#define LED_PORT GPIOC
#define LED_PIN GPIO_PIN_7
#define UART USART1
#define UART_PORT GPIOA
#define UART_PIN GPIO_PIN_9
#define UART_AF GPIO_AF7_USART1
#define CLOCKS_ON()                                                                                \
    do {                                                                                           \
        __HAL_RCC_GPIOA_CLK_ENABLE();                                                              \
        __HAL_RCC_GPIOC_CLK_ENABLE();                                                              \
        __HAL_RCC_USART1_CLK_ENABLE();                                                             \
    } while (0)

#else
#error "Add the pins of your board here."
#endif

static UART_HandleTypeDef uart;

void board_init(void)
{
    GPIO_InitTypeDef pin = {0};

    HAL_Init();
    CLOCKS_ON();

    pin.Pin = LED_PIN;
    pin.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(LED_PORT, &pin);

    pin.Pin = UART_PIN;
    pin.Mode = GPIO_MODE_AF_PP;
    pin.Alternate = UART_AF;
    HAL_GPIO_Init(UART_PORT, &pin);

    uart.Instance = UART;
    uart.Init.BaudRate = 115200;
    uart.Init.WordLength = UART_WORDLENGTH_8B;
    uart.Init.StopBits = UART_STOPBITS_1;
    uart.Init.Mode = UART_MODE_TX;
    HAL_UART_Init(&uart);
}

void board_led_toggle(void)
{
    HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
}

void board_print(const char *text)
{
    HAL_UART_Transmit(&uart, (uint8_t *) text, strlen(text), HAL_MAX_DELAY);
}

#endif
