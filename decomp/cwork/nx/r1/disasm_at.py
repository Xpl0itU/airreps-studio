import sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
raw=(Path.home()/"workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
app=raw[0xA8000:0xA8000+0x19D000]; BASE=0x081CA000
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail=True
for spec in sys.argv[1:]:
    a,n=spec.split(':'); a=int(a,16); n=int(n)
    print(f"--- {a:#x} len {n}")
    for ins in md.disasm(app[a-BASE:a-BASE+n], a):
        print(f"{ins.address:#010x}: {ins.mnemonic:8s} {ins.op_str}")
