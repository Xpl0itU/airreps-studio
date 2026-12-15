#!/usr/bin/env python3
"""Print gen_band block graph for a unit: dr_blocks.py HEXADDR SIZE [LO HI]"""
import sys

sys.path.insert(0, "cwork/tools")
import gen_band
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

addr = int(sys.argv[1], 16)
size = int(sys.argv[2])
lo = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0
hi = int(sys.argv[4], 16) if len(sys.argv) > 4 else 1 << 32
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
fn = gen_band.Func(addr, size, md)
for b in sorted(fn.blocks):
    if not (lo <= b < hi):
        continue
    succ = [hex(s) for s in fn.successors(fn.blocks[b])]
    print(f"-- block 0x{b:08x} succ {succ}")
    for i in fn.blocks[b]:
        print(f"   0x{i.address:08x}  {i.mnemonic:10s} {i.op_str}")
