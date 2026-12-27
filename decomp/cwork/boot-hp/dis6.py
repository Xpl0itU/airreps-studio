import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
for a, n in ((0x08006930, 0x80), (0x08006a50, 0x70), (0x08006ae0, 0x30)):
    lo = a - ho.BASE
    print(f"--- {a:#x}")
    for i in md.disasm(bytes(ho.BASELINE[lo:lo+n]), a):
        print(f"{i.address:#010x}: {i.mnemonic} {i.op_str}")
