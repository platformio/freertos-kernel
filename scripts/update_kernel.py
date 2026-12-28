#!/usr/bin/env python3
"""Copy an official release of the FreeRTOS kernel into kernel/, without changes.

Usage: python scripts/update_kernel.py V11.3.3
"""
import pathlib
import shutil
import subprocess
import sys
import tempfile

URL = "https://github.com/FreeRTOS/FreeRTOS-Kernel.git"
KEEP = [
    "*.c",
    "include",
    "LICENSE.md",
    "History.txt",
    "manifest.yml",
    "portable/MemMang/*.c",
    "portable/GCC/ARM_CM0",
    "portable/GCC/ARM_CM3",
    "portable/GCC/ARM_CM4F",
    "portable/GCC/ARM_CM7/r0p1",
    "portable/GCC/ARM_CM23_NTZ/non_secure",
    "portable/GCC/ARM_CM33_NTZ/non_secure",
    "portable/MSVC-MingW",
    "portable/ThirdParty/GCC/Posix",
]


def main(tag):
    target = pathlib.Path(__file__).resolve().parent.parent / "kernel"
    with tempfile.TemporaryDirectory() as tmp:
        source = pathlib.Path(tmp) / "kernel"
        subprocess.run(
            ["git", "clone", "-q", "--depth", "1", "-b", tag, URL, str(source)],
            check=True,
        )
        if target.exists():
            shutil.rmtree(target)
        for pattern in KEEP:
            found = sorted(source.glob(pattern))
            if not found:
                sys.exit(f"{pattern} is not in {tag}: check the ports")
            for item in found:
                copy = target / item.relative_to(source)
                copy.parent.mkdir(parents=True, exist_ok=True)
                if item.is_dir():
                    shutil.copytree(item, copy)
                else:
                    shutil.copy2(item, copy)
    print(f"kernel/ is now the official {tag}. Update the version in library.json.")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
