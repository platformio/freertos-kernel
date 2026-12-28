/* Second file of the ports that have one. */
#include "freertos_port_select.h"

#if defined(FREERTOS_PORT_POSIX)
#include "../kernel/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c"
#elif defined(FREERTOS_PORT_CM0)
#include "../kernel/portable/GCC/ARM_CM0/portasm.c"
#elif defined(FREERTOS_PORT_CM23)
#include "../kernel/portable/GCC/ARM_CM23_NTZ/non_secure/portasm.c"
#elif defined(FREERTOS_PORT_CM33)
#include "../kernel/portable/GCC/ARM_CM33_NTZ/non_secure/portasm.c"
#endif
