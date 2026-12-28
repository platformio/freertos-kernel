/*
 * Selects the official FreeRTOS port that fits the compiler settings of the project.
 *
 * Cortex-M4 and M7 have two choices. If the project uses the floating point unit, the
 * kernel must save its registers for each task (ports CM4F and CM7). If the project does
 * not use it, these ports do not compile, and the Cortex-M3 port is the right one.
 * PlatformIO's STM32Cube projects do not use the unit unless you ask for it in
 * `build_flags`, so the name of the chip alone is not enough to decide.
 */
#pragma once

#if defined(ESP_PLATFORM)
#error "ESP-IDF already contains FreeRTOS. Remove this library from lib_deps."

#elif defined(ARDUINO)
#error "This library is for STM32Cube and CMSIS projects. With Arduino on STM32, use stm32duino/STM32duino FreeRTOS."

#elif defined(_WIN32)
#define FREERTOS_PORT_WINDOWS 1

#elif defined(__linux__) || defined(__APPLE__)
#define FREERTOS_PORT_POSIX 1

#elif defined(__ARM_ARCH_6M__)
#define FREERTOS_PORT_CM0 1

#elif defined(__ARM_ARCH_7M__)
#define FREERTOS_PORT_CM3 1

#elif defined(__ARM_ARCH_7EM__)
#if !defined(__ARM_FP)
#define FREERTOS_PORT_CM3 1
#elif __has_include("freertos_cortex_m7.h")
#define FREERTOS_PORT_CM7 1
#else
#define FREERTOS_PORT_CM4F 1
#endif

#elif defined(__ARM_ARCH_8M_BASE__)
#define FREERTOS_PORT_CM23 1

#elif defined(__ARM_ARCH_8M_MAIN__)
#define FREERTOS_PORT_CM33 1

#else
#error "FreeRTOS-Kernel: no port for this processor. Supported: Cortex-M0, M0+, M3, M4, M7, M23, M33, and native (Linux, macOS, Windows)."
#endif
