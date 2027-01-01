import sys
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
img = open("/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw","rb").read()
BASE = 0x08122000
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
for start, n in [(0x0833ec54, 0x60), (0x0828380c, 8), (0x081fc7d0, 8), (0x082665c0, 0x20), (0x081ebc0c, 0x40)]:
    print(f"=== {start:#x} ===")
    for ins in md.disasm(img[start-BASE:start-BASE+n], start):
        print(f"{ins.address:#x}: {ins.mnemonic} {ins.op_str}")
