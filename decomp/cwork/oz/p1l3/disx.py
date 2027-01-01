#!/usr/bin/env python3
"""P1-L3: branch-aware capstone sweep of stock 0x08270758 full extent
(entry + each TBB arm entry + shared tail) on the stock .10 image."""
import struct
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
IMG = Path.home()/"workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
BASE = 0x08122000
img = IMG.read_bytes()
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail = True
def word(a): return struct.unpack_from("<I", img, a-BASE)[0]
starts = [0x08270758, 0x08270794, 0x082707d0, 0x08270802, 0x0827080e]
seen = {}
for s in starts:
    for i in md.disasm(img[s-BASE:s-BASE+0x180], s):
        if i.address in seen: continue
        seen[i.address] = i
        if i.address >= 0x08270878: break
for a in sorted(seen):
    i = seen[a]
    extra = ""
    if "[pc" in i.op_str and i.operands and i.operands[-1].type == 5:
        p = ((i.address+4) & ~3) + i.operands[-1].mem.disp
        extra = f"  ; pool@{p:#x} = {word(p):#x}"
    print(f"{i.address:#010x}: {i.bytes.hex():12s} {i.mnemonic:8s} {i.op_str}{extra}")
print("pool:", " ".join(f"{a:#x}={word(a):#010x}" for a in range(0x08270878, 0x08270890, 4)))
