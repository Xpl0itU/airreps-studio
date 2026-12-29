import struct,sys
from pathlib import Path
img=Path.home().joinpath("workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
BASE=0x08122000
def word(a): return struct.unpack_from("<I",img,a-BASE)[0]
# parse dis-leads for ldr pc lines
import re
for line in open("decomp/cwork/ne/dis-leads.txt"):
    m=re.match(r"(0x[0-9a-f]+)\s+ldr\w*\s+(\w+), \[pc, #(0x[0-9a-f]+)\]",line)
    if m:
        a=int(m.group(1),16); off=int(m.group(3),16); tgt=((a+4)&~3)+off
        print(f"{m.group(1)} ldr {m.group(2)} <- [{tgt:#x}] = {word(tgt):#010x}")
