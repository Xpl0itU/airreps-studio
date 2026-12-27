import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
BASE=0x08000000
img=open('decomp/build/bootregion/probe-baseline.bin','rb').read()
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail=True
lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
for i in md.disasm(img[lo-BASE:hi-BASE], lo):
    print(f"0x{i.address:08x}: {i.mnemonic:10s} {i.op_str}")
