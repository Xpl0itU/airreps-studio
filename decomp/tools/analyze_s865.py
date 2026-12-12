#!/usr/bin/env python3
"""Static analysis of the AB157x (S865) CM4 application segment.

Reads the *unpacked* FOTA image (decrypted+decompressed plaintext produced by
scripts/unpack_tb.py / the community builders), decodes the reset/startup
path with literal-pool resolution, maps helper functions, locates the NVDM
record-checksum function and the CRC-8 table + its users, and scans function
boundaries. Pure capstone; no execution of target code.

Usage:
    python3 analyze_s865.py [path-to-unpacked-raw]
Default image: ~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw

Address conventions (all evidenced, see docs/firmware-analysis.md):
  unpacked/raw offset 0        == flash 0x08122000 (builder BASE)
  CM4 app segment: raw 0xA8000, length 0x19D000, flash XIP base 0x081CA000
"""
import struct
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

RAW_DEFAULT = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
APP_RAW = 0xA8000
APP_LEN = 0x19D000
APP_BASE = 0x081CA000  # flash XIP base of the CM4 app segment


def flash2app(flash: int) -> int:
    return flash - APP_BASE


def app2raw(appoff: int) -> int:
    return APP_RAW + appoff


class Image:
    def __init__(self, path: Path):
        self.raw = path.read_bytes()
        assert len(self.raw) >= APP_RAW + APP_LEN, "image too small"
        self.app = self.raw[APP_RAW:APP_RAW + APP_LEN]
        self.md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        self.md.detail = True

    def u32(self, appoff: int) -> int:
        return struct.unpack_from("<I", self.app, appoff)[0]

    def disasm(self, appoff: int, length: int):
        return list(self.md.disasm(self.app[appoff:appoff + length], APP_BASE + appoff))

    def literal_of(self, ins) -> int | None:
        """Resolve `ldr rX, [pc, #imm]` to the literal value."""
        if ins.mnemonic.startswith("ldr") and "[pc" in ins.op_str:
            from capstone.arm import ARM_OP_MEM
            for op in ins.operands:
                if op.type == ARM_OP_MEM:
                    ea = ((ins.address + 4) & ~3) + op.mem.disp
                    if APP_BASE <= ea < APP_BASE + APP_LEN:
                        return self.u32(flash2app(ea))
        return None


def dump_reset(img: Image):
    print("=" * 78)
    print("RESET / STARTUP PATH  (app+0x000, flash 0x081CA000)")
    print("=" * 78)
    for ins in img.disasm(0, 0xD0):
        lit = img.literal_of(ins)
        note = f"   ; literal = 0x{lit:08X}" if lit is not None else ""
        print(f"0x{ins.address:08X}: {ins.mnemonic:8s} {ins.op_str}{note}")


def dump_func(img: Image, flash: int, length: int, title: str):
    print()
    print("=" * 78)
    print(f"{title}  (flash 0x{flash:08X}, app+0x{flash2app(flash):X})")
    print("=" * 78)
    for ins in img.disasm(flash2app(flash), length):
        lit = img.literal_of(ins)
        note = f"   ; literal = 0x{lit:08X}" if lit is not None else ""
        print(f"0x{ins.address:08X}: {ins.mnemonic:8s} {ins.op_str}{note}")


def find_function_start(img: Image, appoff: int) -> int:
    """Walk backwards over halfwords looking for a push{...,lr} prologue."""
    off = appoff
    while off > 2:
        hw = struct.unpack_from("<H", img.app, off - 2)[0]
        if 0xB500 <= hw <= 0xB5FF:  # push {..., lr}
            return off - 2
        off -= 2
        if appoff - off > 0x200:
            break
    return appoff


def crc8_table() -> bytes:
    t = bytearray()
    for i in range(256):
        crc = i
        for _ in range(8):
            crc = ((crc << 1) ^ 0x31) & 0xFF if crc & 0x80 else (crc << 1) & 0xFF
        t.append(crc)
    return bytes(t)


def scan_crc8(img: Image):
    print()
    print("=" * 78)
    print("CRC-8 (poly 0x31, MSB-first) TABLE SEARCH")
    print("=" * 78)
    tab = crc8_table()
    idx = img.app.find(tab)
    if idx < 0:
        # maybe the table lives in the bootloader segment or is bit-reversed form
        idx_raw = img.raw.find(tab)
        print(f"not in app segment; whole-image search: raw off 0x{idx_raw:X}" if idx_raw >= 0
              else "table not found verbatim anywhere in the image")
        return
    tflash = APP_BASE + idx
    print(f"table found at app+0x{idx:X}  flash 0x{tflash:08X}")
    # find literal-pool words equal to the table address -> candidate user functions
    needle = struct.pack("<I", tflash)
    users = []
    pos = 0
    while True:
        p = img.app.find(needle, pos)
        if p < 0:
            break
        users.append(p)
        pos = p + 4
    print(f"literal-pool references to table address: {len(users)}")
    for u in users:
        fs = find_function_start(img, u)
        print(f"  literal at app+0x{u:X} (flash 0x{APP_BASE + u:08X}); "
              f"enclosing push{{lr}} at app+0x{fs:X} (flash 0x{APP_BASE + fs:08X})")


def scan_boundaries(img: Image):
    print()
    print("=" * 78)
    print("FUNCTION BOUNDARY SCAN (whole app segment)")
    print("=" * 78)
    push_lr = pop_pc = bx_lr = push_w = 0
    starts = []
    app = img.app
    for off in range(0, len(app) - 4, 2):
        hw = struct.unpack_from("<H", app, off)[0]
        if 0xB500 <= hw <= 0xB5FF:
            push_lr += 1
            starts.append(off)
        elif hw == 0xBD00 or 0xBD00 <= hw <= 0xBDFF:
            if hw & 0xFF:
                pop_pc += 1
        elif hw == 0x4770:
            bx_lr += 1
        hw2 = struct.unpack_from("<I", app, off)[0]
        if hw2 & 0xFFFFFE00 == 0xE92D4000:  # push.w/stmdb sp!, {..., lr}
            push_w += 1
    print(f"push{{...,lr}} 16-bit prologues : {push_lr}")
    print(f"push.w (stmdb) prologues       : {push_w}")
    print(f"pop{{...,pc}} 16-bit epilogues  : {pop_pc}")
    print(f"bx lr                          : {bx_lr}")
    print(f"=> order of {push_lr + push_w} function entries (upper bound; "
          f"includes some false positives in literal pools/data)")


def main() -> None:
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else RAW_DEFAULT
    img = Image(path)
    print(f"image: {path}  ({len(img.raw):#x} bytes)")
    print(f"app segment: raw 0x{APP_RAW:X}..0x{APP_RAW + APP_LEN:X}, flash base 0x{APP_BASE:08X}")
    dump_reset(img)
    dump_func(img, 0x081CA180, 0x10, "scatter helper A (called with r1,r2,r3)")
    dump_func(img, 0x081CA190, 0x40, "scatter helper B (called with r2,r3)")
    dump_func(img, 0x08266298, 0x80, "early-init call from reset (bl target)")
    # NVDM record checksum: builder scripts state the firmware routine is at
    # flash 0x081E64C0 (scripts/build_ultra_launch.py: checksum()).
    cs_flash = 0x081E64C0
    start = find_function_start(img, flash2app(cs_flash))
    print(f"\nNVDM checksum: builder-cited address 0x{cs_flash:08X}; "
          f"nearest preceding push{{lr}} at flash 0x{APP_BASE + start:08X}")
    dump_func(img, APP_BASE + start, 0x120, "NVDM checksum candidate function")
    # popup gate patch site (builder record): flash 0x08263B0C, stock 73B5114C
    gate_raw = 0x08263B0C - 0x08122000
    print(f"\npopup-gate site flash 0x08263B0C (raw 0x{gate_raw:X}): "
          f"bytes {img.raw[gate_raw:gate_raw + 4].hex()} (builder says stock = 73b5114c)")
    scan_crc8(img)
    scan_boundaries(img)


if __name__ == "__main__":
    main()
