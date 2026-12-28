# FreeRTOS Kernel for PlatformIO

The official [FreeRTOS kernel](https://github.com/FreeRTOS/FreeRTOS-Kernel), unchanged, ready to use in PlatformIO. One line in `platformio.ini`, and tasks run on your STM32 or on your computer, without a board.

```ini
lib_deps = platformio/FreeRTOS-Kernel @ ^11.3.300
```

**Kernel:** V11.3.3 · **License:** MIT · **Boards:** STM32 with STM32Cube, and `native`

> **ESP32?** You already have FreeRTOS: it is part of ESP-IDF and of the Arduino core. Do not add this library.

## Quick start

**1.** Create `platformio.ini`:

```ini
[env:nucleo_f767zi]
platform = ststm32
board = nucleo_f767zi
framework = stm32cube
lib_deps = platformio/FreeRTOS-Kernel @ ^11.3.300
```

**2.** Create `src/main.c`:

```c
#include "FreeRTOS.h"
#include "task.h"
#include "stm32f7xx_hal.h"

static void blink(void *arg)
{
    for (;;) {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_7);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void)
{
    HAL_Init();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef led = {.Pin = GPIO_PIN_7, .Mode = GPIO_MODE_OUTPUT_PP};
    HAL_GPIO_Init(GPIOB, &led);

    xTaskCreate(blink, "blink", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    vTaskStartScheduler();
}
```

**3.** Build and upload: `pio run -t upload`. The LED blinks. No `FreeRTOSConfig.h`, no changes in `stm32f7xx_it.c`, no port files to copy.

**No board at hand?** Run the example [`two-tasks`](examples/two-tasks) on your computer. The tasks are the same source code:

```
pio run -e native -t exec
```

```
LED on
running for 1 ms
LED off
running for 1002 ms
```

## What the library does for you

| Usual problem | Here |
|---|---|
| Copy the right `port.c` and `portmacro.h` out of dozens of folders | Selected from the compiler settings of your project |
| `#error This port can only be used when ... hardware floating point support` | The port fits, with or without the floating point unit |
| The program stops after `vTaskStartScheduler()`, because SVC, PendSV or SysTick do not reach the kernel | All three are connected |
| `HAL_Delay()` never returns, or HAL timeouts do not work | The tick of the HAL goes on, also when the kernel tick is not 1 ms |
| A full stack or heap destroys other data without a message | Both are checked, and the program stops at a place with a name |

## Configuration

**Start without one.** The library uses its own [`config/FreeRTOSConfig.h`](config/FreeRTOSConfig.h): preemptive, 1000 ticks a second, 7 priorities, 8 KB of heap, software timers, stack check.

**Change one value** in `platformio.ini`:

```ini
build_flags =
  -D configTOTAL_HEAP_SIZE=20480
```

This works for `configTICK_RATE_HZ`, `configMAX_PRIORITIES`, `configMINIMAL_STACK_SIZE`, `configTOTAL_HEAP_SIZE`, `configTIMER_TASK_STACK_DEPTH`, `configSUPPORT_DYNAMIC_ALLOCATION`, `configSUPPORT_STATIC_ALLOCATION`, `configPRIO_BITS` and `configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY`.

**Change everything:** copy the file to `include/FreeRTOSConfig.h`. The library then uses yours. A file from STM32CubeMX works too.

Two options of the library itself:

| Option | Default | Meaning |
|---|---|---|
| `FREERTOS_HEAP` | `4` | Which official heap is used, `1` to `5`. `0`: your project has its own `pvPortMalloc()` |
| `FREERTOS_SYSTICK_HANDLER` | `1` | `0`: you write `SysTick_Handler()` and call `xPortSysTickHandler()` in it |

## Five things to know

**Stack sizes are in words, not bytes.** One word has 4 bytes: `128` are 512 bytes. In ESP-IDF the same argument is in bytes, so do not copy numbers from ESP32 examples. `uxTaskGetStackHighWaterMark()` shows how much was never used.

**Interrupts that call FreeRTOS need a priority number of 5 or higher.** Use only functions that end in `FromISR`, and set the priority: `HAL_NVIC_SetPriority(EXTI15_10_IRQn, 5, 0);`. With 0 to 4 the kernel stops the program. See the example [`button-interrupt`](examples/button-interrupt).

**In a task, use `vTaskDelay()`, not `HAL_Delay()`.** `HAL_Delay()` works, but it keeps the processor busy, and tasks with a lower priority do not run.

**Without your own clock setup, the chip is slow.** After a reset, an STM32L476 runs at 4 MHz and an STM32F767 at 16 MHz, far below what they can do. Call `SystemClock_Config()` from STM32CubeMX after `HAL_Init()`. The library reads the new clock by itself.

**The floating point unit needs a flag for the compiler and the linker.** STM32Cube projects in PlatformIO calculate in software unless you switch the unit on. Add a script, and the library changes to the right port:

```ini
extra_scripts = pre:fpu.py
```

```python
# fpu.py, for Cortex-M4. For the Cortex-M7 of an STM32F767: -mfpu=fpv5-d16
Import("env")
flags = ["-mfpu=fpv4-sp-d16", "-mfloat-abi=hard"]
env.Append(CCFLAGS=flags, LINKFLAGS=flags, ASFLAGS=flags)
```

## When the program stops

Pause it in the debugger (`pio debug`) and read two variables:

| `pcFreeRTOSStoppedIn` | Reason | Repair |
|---|---|---|
| the name of a task | its stack is too small | more words in `xTaskCreate()` |
| `raise configTOTAL_HEAP_SIZE` | the heap is full | a larger heap, or the `...Static()` functions |
| a file of the kernel, and `iFreeRTOSStoppedAtLine` | a rule was broken | read the comment at this line; often the priority of an interrupt |

To react in your own way, write `vApplicationStackOverflowHook()`, `vApplicationMallocFailedHook()` or `vAssertCalled()` in your project. Yours replaces the default.

**`multiple definition of SysTick_Handler`** (or `SVC_Handler`, `PendSV_Handler`): your project has these functions too, usually in `stm32..._it.c` from STM32CubeMX. Delete them there. To keep your own `SysTick_Handler()`, set `FREERTOS_SYSTICK_HANDLER=0`.

## Examples

| Example | Shows | Runs on |
|---|---|---|
| [`two-tasks`](examples/two-tasks) | two independent tasks | your computer, F767ZI, L476RG |
| [`sensor-queue`](examples/sensor-queue) | a queue between tasks, all memory reserved by the compiler | your computer, F767ZI, L476RG |
| [`button-interrupt`](examples/button-interrupt) | an interrupt that wakes a task | F767ZI, L476RG |

## What is tested

[`tests/kernel`](tests/kernel) checks delays, queues, priority inheritance, timers, the heap, the HAL tick and the floating point registers of two tasks.

It prints `ALL TESTS PASSED` every three seconds: `pio run -d tests/kernel -e l476rg -t upload -t monitor`.

| Core | Floating point unit | How |
|---|---|---|
| Cortex-M4 (STM32L476, Nucleo-L476RG) | off | **run on the real board** |
| Computer (Linux) | yes | run |
| Cortex-M0 (STM32F072) | none | run in Renode |
| Cortex-M4 (STM32F407) | off and on | run in Renode |
| Cortex-M7 (STM32F767) | off and on | run in Renode |
| Cortex-M33 (STM32L552) | off | run in Renode |

Cortex-M0+, M3 and M23, macOS and Windows use official ports that are included but not tested here yet. TrustZone and the memory protection unit are not supported.

## For maintainers

The folder `kernel/` holds the official files without a change. To update it:

```
python scripts/update_kernel.py V11.3.3
```

To try a change before it is published, use the library from this folder. In the `platformio.ini` of an example or of `tests/kernel`:

```ini
lib_deps = file://../../
```

Use `file://`, not `symlink://`: these projects are inside the library, and PlatformIO cannot link a folder into itself. Delete `.pio` after a change in the library.

FreeRTOS is a trademark of its owner. This package is maintained by [PlatformIO Labs](https://piolabs.com).
