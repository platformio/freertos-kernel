# PlatformIO runs this script when it builds the library.
#
# It does only what a compiler cannot find out by itself:
#   1. where FreeRTOSConfig.h of the project is, or that there is none
#   2. that the chip has a Cortex-M7 core (GCC has no macro for it)
#   3. which system libraries a program on the computer needs
# The port itself is selected by the preprocessor, see port/portmacro.h.

import os
import sys

Import("env")  # noqa: F821  pylint: disable=undefined-variable

LIBRARY_DIR = os.path.dirname(os.getcwd())  # this script is in <library>/scripts
CONFIG_NAME = "FreeRTOSConfig.h"


def library_path(*parts):
    return os.path.join(LIBRARY_DIR, *parts)


def project_config_dir():
    folders = [env.subst("$PROJECT_INCLUDE_DIR"), env.subst("$PROJECT_SRC_DIR")]
    folders += [env.subst(str(path)) for path in env.get("CPPPATH", [])]
    for folder in folders:
        if os.path.isfile(os.path.join(folder, CONFIG_NAME)):
            return folder
    return None


platform = env.get("PIOPLATFORM", "")

if platform.startswith("espressif"):
    sys.stderr.write(
        "FreeRTOS-Kernel: ESP-IDF and the Arduino core for ESP32 already contain "
        "FreeRTOS. Remove this library from `lib_deps`.\n"
    )
    env.Exit(1)

config_dir = project_config_dir()
if config_dir:
    env.Prepend(CPPPATH=[config_dir])
else:
    env.Append(CPPPATH=[library_path("config")])
    print(
        "FreeRTOS-Kernel: using the default configuration. To change it, copy "
        "%s to `include/`" % library_path("config", CONFIG_NAME)
    )

env.Append(CPPPATH=[library_path("port")])

if platform == "native":
    if sys.platform.startswith("win"):
        env.Append(LIBS=["winmm"])
    elif sys.platform.startswith("linux"):
        env.Append(LIBS=["pthread"])
elif env.BoardConfig().get("build.cpu", "") == "cortex-m7":
    env.Append(CPPPATH=[library_path("port", "cortex-m7")])
