import json,sys
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
from pathlib import Path
img=Path.home().joinpath("workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
BASE=0x08122000
cen=json.load(open("decomp/census-s865.json"))
fl=cen["functions"]
funcs={}
for f in fl:
    try: funcs[f["address"]]=f
    except Exception: pass
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB)
for a in [int(x,16) for x in sys.argv[1:]]:
    f=funcs.get(a); print(f"== {a:#x} census={f}")
    n=200
    if f:
        for k in ("size","length","extent"):
            if isinstance(f.get(k),int): n=f[k]
    for i in md.disasm(img[a-BASE:a-BASE+n],a):
        print(f"{i.address:#010x}  {i.mnemonic:8} {i.op_str}")
