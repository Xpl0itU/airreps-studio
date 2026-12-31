#!/usr/bin/env python3
"""Unicorn probe for mp_pb_caps_advertised in the built module.

Loads the post-change 865 module.bin at the harness's module
base, calls the new entry (address read from module.elf via
arm-none-eabi-nm by the driver, passed as argv[2]) with the
default and trim flag words, and prints the returned length
and buffer bytes for comparison against the reference.
The function is pure (no firmware calls), so no stubs are
installed.
"""
import subprocess
import sys
from pathlib import Path

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_MCLASS, UC_MODE_THUMB
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP

HERE = Path(__file__).resolve().parent
MODULE = Path(sys.argv[1]) if len(sys.argv) > 1 else HERE / "module-post.bin"
NM = Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-nm"
ELF = HERE.parents[3] / "decomp/build/segment/865-custom/mp-module/module.elf"

out = subprocess.run([str(NM), str(ELF)], capture_output=True, text=True).stdout
addr = None
for line in out.splitlines():
    parts = line.split()
    if len(parts) == 3 and parts[2] == "mp_pb_caps_advertised":
        addr = int(parts[0], 16)
if addr is None:
    print("FAIL: mp_pb_caps_advertised not in module.elf")
    sys.exit(1)
print(f"mp_pb_caps_advertised @ 0x{addr:08X}")

uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
uc.mem_map(0x08000000, 0x800000)
uc.mem_map(0x14000000, 0x400000)
uc.mem_map(0x20000000, 0x100000)
uc.mem_write(0x0822F300, MODULE.read_bytes())
OUT = 0x20003000
STOP = 0x2000FFF0

def call(flags, cap):
    uc.mem_write(OUT, bytes(128))
    uc.reg_write(UC_ARM_REG_R0, flags)
    uc.reg_write(UC_ARM_REG_R1, OUT)
    uc.reg_write(UC_ARM_REG_R2, cap)
    uc.reg_write(UC_ARM_REG_SP, 0x2000F000)
    uc.reg_write(UC_ARM_REG_LR, STOP | 1)
    uc.emu_start(addr | 1, STOP, count=100000)
    n = uc.reg_read(UC_ARM_REG_R0)
    return n, bytes(uc.mem_read(OUT, n)).hex().upper()

for flags, cap in [(3, 128), (7, 128), (3, 4), (3, 0)]:
    n, hexs = call(flags, cap)
    print(f"flags={flags} cap={cap} len={n} hex={hexs}")
# null out pointer
uc.reg_write(UC_ARM_REG_R0, 3)
uc.reg_write(UC_ARM_REG_R1, 0)
uc.reg_write(UC_ARM_REG_R2, 128)
uc.reg_write(UC_ARM_REG_SP, 0x2000F000)
uc.reg_write(UC_ARM_REG_LR, STOP | 1)
uc.emu_start(addr | 1, STOP, count=100000)
print(f"flags=3 out=null len={uc.reg_read(UC_ARM_REG_R0)}")
