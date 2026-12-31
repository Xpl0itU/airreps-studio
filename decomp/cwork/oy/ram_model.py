#!/usr/bin/env python3
"""ram_model — Task OY-B prototype: boot RAM image for the S865 CM4 app.

The ae2 harness seeds the RAM windows (0x04000000+8MB, 0x14000000+4MB)
with deterministic pseudo-random bytes, so code the firmware copies
to RAM at boot executes as garbage. The app's reset code at
0x081CA000 performs a hand-rolled scatter-load (helpers
scatter_copy 0x081CA180 / scatter_zero 0x081CA190, arguments from the
literal pool at 0x081CA0D4+) before pre-main. This module rebuilds
exactly that boot RAM state from the flash image itself:

  COPIES: flash source bytes -> RAM destination (word copy loop)
  ZEROS:  RAM ranges zeroed by scatter_zero / the inline zero loop

Mapping (independently re-derived here from the reset disassembly;
matches decomp/s865-app-map.md):
  flash 0x08342828 -> RAM 0x04000000, 0x243CC B (vector table + SRAM code/data)
  flash 0x08366BF4 -> RAM 0x040243CC, 0x110 B
  flash 0x083394E0 -> RAM 0x14200000, 0x6D20 B
  flash 0x08340200 -> RAM 0x14206D20, 0x22A0 B
  flash 0x083424A0 -> RAM 0x04249340, 0x24 B   (alias-view window)
  flash 0x083424C4 -> RAM 0x04290000, 0x364 B (alias-view window)

Use as a harness overlay: build_overlay() returns {addr: bytes}
suitable for ae2_probe/ft_formed `pokes` (applied after seeding,
identically to both legs). RAM the scatter-load does not touch keeps
the harness's seeded behaviour — see UNMODELLED in RESULTS-OY-B.md.
"""
import struct
from pathlib import Path

FLASH_BASE = 0x08122000  # raw offset 0 of the unpacked .10 image
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"

COPIES = [  # (flash_src, ram_dst, size)
    (0x08342828, 0x04000000, 0x243CC),
    (0x08366BF4, 0x040243CC, 0x110),
    (0x083394E0, 0x14200000, 0x6D20),
    (0x08340200, 0x14206D20, 0x22A0),
    (0x083424A0, 0x04249340, 0x24),
    (0x083424C4, 0x04290000, 0x364),
]
ZEROS = [  # (ram_dst, size) — scatter_zero ranges + inline [0x0402F000,0x04030000)
    (0x040244DC, 0x421C),
    (0x14208FC0, 0x40364),
    (0x04249364, 0x1CF4),
    (0x0424B058, 0x11A18),
    (0x04290364, 0x9F74),
    (0x0402F000, 0x1000),
]
# reset literal pool: every scatter argument must appear as a word in
# [0x081CA0D4, 0x081CA180) — the derivation check, run by self_check().
POOL = (0x081CA0D4, 0x081CA180)


def build_overlay(img: bytes = None) -> dict:
    """{ram_addr: bytes} boot-state overlay over the seeded windows."""
    if img is None:
        img = IMAGE.read_bytes()
    ov = {}
    for dst, n in ZEROS:
        ov[dst] = b"\x00" * n
    for src, dst, n in COPIES:  # copies win over zeros where they overlap
        ov[dst] = img[src - FLASH_BASE: src - FLASH_BASE + n]
    return ov


def ram_bytes(ram_addr: int, n: int, img: bytes = None) -> bytes:
    """Boot-state bytes at a RAM address, or None if not scatter-covered."""
    if img is None:
        img = IMAGE.read_bytes()
    for src, dst, sz in COPIES:
        if dst <= ram_addr and ram_addr + n <= dst + sz:
            off = src + (ram_addr - dst) - FLASH_BASE
            return img[off: off + n]
    for dst, sz in ZEROS:
        if dst <= ram_addr and ram_addr + n <= dst + sz:
            return b"\x00" * n
    return None


def _pool_words(img):
    a, b = POOL[0] - FLASH_BASE, POOL[1] - FLASH_BASE
    return [struct.unpack_from("<I", img, o)[0] for o in range(a, b, 4)]


def self_check():
    img = IMAGE.read_bytes()
    pool = set(_pool_words(img))
    missing = []
    for src, dst, n in COPIES:
        for v in (src, dst, dst + n):
            if v not in pool:
                missing.append((hex(v), "copy", hex(dst)))
    for dst, n in ZEROS:
        for v in (dst, dst + n):
            if v not in pool:
                missing.append((hex(v), "zero", hex(dst)))
    assert not missing, f"scatter args absent from reset literal pool: {missing}"
    print(f"pool check OK: all {len(COPIES)} copy + {len(ZEROS)} zero "
          f"(src,dst,end) triples present in reset literal pool")

    # memcpy behaviour: execute the RAM-resident memcpy at 0x04000379
    # from the built image in Unicorn and compare against bytes copies.
    from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_SP,
                                   UC_ARM_REG_LR)
    ov = build_overlay(img)
    cases = [(0x30000000, 0x30010000, 0), (0x30000000, 0x30010000, 1),
             (0x30000003, 0x30010001, 37), (0x30000001, 0x30010002, 255),
             (0x30000000, 0x30010000, 4099)]
    srcdata = bytes((i * 7 + 3) & 0xFF for i in range(8192))
    for dst, src, n in cases:
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        uc.mem_map(0x04000000, 0x800000)
        uc.mem_map(0x14000000, 0x400000)
        for a, data in ov.items():
            uc.mem_write(a, data)
        uc.mem_map(0x30000000, 0x20000)
        uc.mem_write(src, srcdata[:8192])
        uc.mem_map(0x20000000, 0x10000)
        uc.reg_write(UC_ARM_REG_SP, 0x20008000)
        uc.reg_write(UC_ARM_REG_LR, 0x20000001)  # odd return into zero page? no:
        # return to a bx lr stub at 0x20000000
        uc.mem_write(0x20000000, b"\x70\x47")
        uc.reg_write(UC_ARM_REG_R0, dst)
        uc.reg_write(UC_ARM_REG_R1, src)
        uc.reg_write(UC_ARM_REG_R2, n)
        uc.emu_start(0x04000379, 0x20000000, count=100000)
        got = bytes(uc.mem_read(dst, n)) if n else b""
        assert got == srcdata[:n], f"memcpy case n={n} dst={dst:#x} src={src:#x} MISMATCH"
        # observed convention of this implementation: r0 = dst + n
        # (end pointer), verified on hardware-image bytes, not assumed.
        assert uc.reg_read(UC_ARM_REG_R0) == dst + n, "memcpy r0 convention"
    print(f"memcpy self-check OK: {len(cases)} cases at RAM 0x04000379 "
          f"(byte-exact copy, r0=dst+n end-pointer convention)")


if __name__ == "__main__":
    self_check()
