# Changelog

The version follows the kernel: `11.3.300` is FreeRTOS **V11.3.3**, first release of this package. The last two digits count our own changes to the same kernel, so `^11.3.300` in `lib_deps` always gets the newest one.

## 11.3.300

- FreeRTOS kernel V11.3.3, unchanged.
- Ports for Cortex-M0, M0+, M3, M4, M7, M23 and M33, selected from the compiler settings.
- Runs on the computer with `platform = native`.
- Interrupt handlers and the 1 ms tick of the STM32 HAL are connected.
- Default configuration, used when the project has no `FreeRTOSConfig.h`.
