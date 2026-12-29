import struct, sys
from pathlib import Path

img = Path.home().joinpath("workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
BASE = 0x08122000
SEG_LO, SEG_HI = 0x081CA000, 0x0835D000

def hw(off):
    return struct.unpack_from("<H", img, off)[0]

targets = {int(x, 16) for x in sys.argv[1:]}
hits = {t: [] for t in targets}
for off in range(SEG_LO - BASE, SEG_HI - BASE - 2, 2):
    h = hw(off)
    pc = BASE + off
    if (h & 0xF800) == 0x4800:  # ldr rT, [pc, #imm8*4]
        tgt = ((pc + 4) & ~3) + (h & 0xFF) * 4
        if tgt in targets:
            hits[tgt].append(pc)
    if (h & 0xFF7F) == 0xF85F and off + 4 <= SEG_HI - BASE:  # ldr.w literal (approx: F8 5F / F8 DF forms)
        pass
    # 32-bit ldr literal: hw1 = 11111000 U101 1111 (0xF85F with U bit), hw2 = Rt(4) imm12
    if (h & 0xFEFF) == 0xF85F or (h & 0xFEFF) == 0xF85D:
        h2 = hw(off + 2)
        imm12 = h2 & 0xFFF
        U = (h >> 7) & 1
        base = (pc + 4) & ~3
        tgt = base + imm12 if U else base - imm12
        if tgt in targets:
            hits[tgt].append(pc)
for t in sorted(targets):
    print(f"pool {t:#x} loaded by: {[hex(s) for s in hits[t]]}")
