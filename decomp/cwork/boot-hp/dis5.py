import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
for a, n in ((0x08007360, 0x50), (0x08006e18, 0x64)):
    lo = a - ho.BASE
    print(f"--- {a:#x}")
    for i in md.disasm(bytes(ho.BASELINE[lo:lo+n]), a):
        print(f"{i.address:#010x}: {i.mnemonic} {i.op_str}")
