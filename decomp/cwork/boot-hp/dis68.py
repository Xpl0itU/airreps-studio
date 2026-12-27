import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho')
import ho
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
for a, n in ((0x080068b0, 48), (0x080068e0, 0x60)):
    lo = a - ho.BASE
    print(f"--- {a:#x}")
    for i in md.disasm(bytes(ho.BASELINE[lo:lo+n]), a):
        print(f"{i.address:#010x}: {i.mnemonic} {i.op_str}")
print("--- bytes at 6c90:", ho.BASELINE[0x08006c90-ho.BASE:0x08006c90-ho.BASE+32].hex())
lo = 0x08006c60 - ho.BASE
print("--- around 6c60-6cd0")
for i in md.disasm(bytes(ho.BASELINE[lo:lo+0x70]), 0x08006c60):
    print(f"{i.address:#010x}: {i.mnemonic} {i.op_str}")
