# The compiler AND the linker need the flags of the floating point unit
Import("env")
flags = env.GetProjectOption("custom_fpu").split()
env.Append(CCFLAGS=flags, LINKFLAGS=flags, ASFLAGS=flags)
