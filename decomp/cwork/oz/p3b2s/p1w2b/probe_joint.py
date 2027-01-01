#!/usr/bin/env python3
"""PR-P1-W2C ground-truth probe for the 0x0828f5bc joint case
joint@0828f620:arg0=0xffffffff,arg1=0x60,fld2:140=0x0,fld2:41=0x1,
ret0x828f5a4=0x0.

Independent Unicorn run (not the daemon): stock bytes at entry
and the oa_fn_diff-compiled Rust blob at cave 0x838fc08, same
formed input, callees abstracted identically on both sides
(0828d860 -> 0x1234, log callees -> 0, 0828f5a4 -> 0 steered).
Compares final r0 and the struct writes at +140/+142."""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import fn_diff_test as fdt  # noqa: E402

from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_HOOK_CODE
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                               UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_SP, UC_ARM_REG_LR,
                               UC_ARM_REG_PC)

FLASH = fdt.ft.FLASH
img = fdt.ft.IMAGE.read_bytes()
ENTRY = 0x0828F5BC
SIZE = 116
CAVE = 0x838FC08
RAM = 0x20000000
RAM_SZ = 0x20000
RET = RAM + 0x1FFF0
STEER = {0x0828D860: 0x1234, 0x081FC310: 0, 0x081FC7FC: 0,
         0x0828F5A4: 0x0}  # ret0x828f5a4=0 per the case


def run(blob, base, struct_addr):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB)
    uc.mem_map(FLASH, 0x400000)
    uc.mem_write(FLASH, img[:0x400000])
    if base != ENTRY:
        uc.mem_write(base, blob)
    uc.mem_map(RAM, RAM_SZ)
    struct = bytearray(512)
    struct[41] = 1          # fld2:41 = 0x1
    struct[140:142] = (0).to_bytes(2, "little")  # fld2:140 = 0x0
    uc.mem_write(struct_addr, bytes(struct))
    uc.reg_write(UC_ARM_REG_R0, 0xFFFFFFFF)  # arg0
    uc.reg_write(UC_ARM_REG_R1, 0x60)        # arg1
    uc.reg_write(UC_ARM_REG_R2, struct_addr)  # arg2
    uc.reg_write(UC_ARM_REG_R3, 0)
    uc.reg_write(UC_ARM_REG_SP, RAM + 0x1F000)
    uc.reg_write(UC_ARM_REG_LR, RET)
    calls = []

    def hook(uc, address, size, _):
        if address in STEER:
            calls.append((address, uc.reg_read(UC_ARM_REG_R0),
                          uc.reg_read(UC_ARM_REG_R1),
                          uc.reg_read(UC_ARM_REG_R2),
                          uc.reg_read(UC_ARM_REG_R3)))
            uc.reg_write(UC_ARM_REG_R0, STEER[address])
            uc.reg_write(UC_ARM_REG_PC,
                         uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.emu_start(base | 1, RET, count=100000)
    out = bytes(uc.mem_read(struct_addr, 512))
    return uc.reg_read(UC_ARM_REG_R0), out, calls


blob = (HERE / "blob-0828f5bc-rust-cave.bin").read_bytes()
stock = img[ENTRY - FLASH:ENTRY - FLASH + SIZE]
for struct_addr in (0x20001000, 0x20000000):
    branch = "report" if ((0x60 - 0x60) ^ struct_addr) & 0xFFFF \
        else "no-report"
    so, sout, scalls = run(stock, ENTRY, struct_addr)
    ro, rout, rcalls = run(blob, CAVE, struct_addr)
    print(f"struct=0x{struct_addr:08x} ({branch} branch)")
    print(f"  stock r0=0x{so:08x} +140={sout[140:142].hex()} "
          f"+142={sout[142]:#x}")
    print(f"  rust  r0=0x{ro:08x} +140={rout[140:142].hex()} "
          f"+142={rout[142]:#x}")
    print(f"  stock calls={[(hex(a), [hex(x) for x in c[1:]]) for a, *c in [(x[0], x[1:]) for x in scalls]]}")
    print(f"  rust  calls={[(hex(a), [hex(x) for x in c[1:]]) for a, *c in [(x[0], x[1:]) for x in rcalls]]}")
    print(f"  struct equal: {sout == rout}, r0 equal: {so == ro}")
