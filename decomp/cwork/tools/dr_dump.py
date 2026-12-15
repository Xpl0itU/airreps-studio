#!/usr/bin/env python3
"""Linear disassembly: dr_dump.py HEXADDR NBYPES"""
import sys
from pathlib import Path

sys.path.insert(0, "cwork/tools")
import cprobe
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

addr = int(sys.argv[1], 16)
n = int(sys.argv[2])
img = Path("/home/hatch/workspace/airreps/firmware/"
           "unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
code = img[addr - cprobe.FLASH_OF_RAW0: addr - cprobe.FLASH_OF_RAW0 + n]
for i in md.disasm(code, addr):
    print(f"0x{i.address:08x}  {i.mnemonic:10s} {i.op_str}")
