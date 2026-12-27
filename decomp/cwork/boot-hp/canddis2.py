import sys
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
import ho
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
pth, meta = ho.gen(0x08006424, 0x08005e64, 0x080065f4)
cand = ho.compile_cand(pth, 0x08006424, "hp_08006424")
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail=True
for i in md.disasm(cand, 0x08006424):
    if 0x08006580 <= i.address <= 0x080065c0 or i.address in (0x08006458,):
        print(f"{i.address:#010x}: {i.mnemonic:9s} {i.op_str}")
