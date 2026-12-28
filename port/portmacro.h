/* Forwards to the portmacro.h of the selected official port. */
#include "freertos_port_select.h"

#if defined(FREERTOS_PORT_WINDOWS)
#include "../kernel/portable/MSVC-MingW/portmacro.h"
#elif defined(FREERTOS_PORT_POSIX)
#include "../kernel/portable/ThirdParty/GCC/Posix/portmacro.h"
#elif defined(FREERTOS_PORT_CM0)
#include "../kernel/portable/GCC/ARM_CM0/portmacro.h"
#elif defined(FREERTOS_PORT_CM3)
#include "../kernel/portable/GCC/ARM_CM3/portmacro.h"
#elif defined(FREERTOS_PORT_CM4F)
#include "../kernel/portable/GCC/ARM_CM4F/portmacro.h"
#elif defined(FREERTOS_PORT_CM7)
#include "../kernel/portable/GCC/ARM_CM7/r0p1/portmacro.h"
#elif defined(FREERTOS_PORT_CM23)
#include "../kernel/portable/GCC/ARM_CM23_NTZ/non_secure/portmacro.h"
#elif defined(FREERTOS_PORT_CM33)
#include "../kernel/portable/GCC/ARM_CM33_NTZ/non_secure/portmacro.h"
#endif
