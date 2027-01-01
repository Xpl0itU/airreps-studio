import sys
sys.path.insert(0,"/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
img = fd.ft.IMAGE.read_bytes()
base = 0x08122000
# find image base offset: ft uses VMA==file offset mapping via IMAGE; use known: addr 0x081f8d70 bytes known
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB+CS_MODE_MCLASS); md.detail=False
for start,length in [(0x081f8a94,0x6a),(0x081f8afe,0xbc),(0x081f8bba,0x40),(0x081f8bfa,0x5a),(0x081f8c54,0x40),(0x081f8c94,0x30),(0x081f8cc4,0xac)]:
    off = start-base if img[start-0x08000000:start-0x08000000+2] else 0
    code = img[start-base:start-base+length]
    print(f"=== handler {start:#x} len {length} ===")
    for ins in md.disasm(code, start):
        print(f"{ins.address:#x}: {ins.mnemonic} {ins.op_str}")
