import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
lo = 0x08006270 - ho.BASE
for i in md.disasm(bytes(ho.BASELINE[lo:lo+0x110]), 0x08006270):
    print(f"{i.address:#010x}: {i.mnemonic} {i.op_str}")
