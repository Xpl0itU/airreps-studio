import sys
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
from pathlib import Path
img=Path.home().joinpath("workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
# CM4 segment: census base
import json
cen=json.load(open("decomp/census-s865.json")); seg=cen["summary"]["segment"]; BASE=seg["base"]; ROFF=seg["raw_offset"]; LEN=seg["length"]
code=img[ROFF:ROFF+LEN]
targets={int(x,16) for x in sys.argv[1:]}
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB)
# linear sweep thumb 2-byte steps is unreliable; instead scan BL encoding: BL is 2 halfwords: 11110 S imm10 / 11 J1 1 J2 imm11
import struct
hits={t:[] for t in targets}
for off in range(0,LEN-4,2):
    hw1,hw2=struct.unpack_from("<HH",code,off)
    if (hw1 & 0xF800)==0xF000 and (hw2 & 0xD000)==0xD000:
        S=(hw1>>10)&1; imm10=hw1&0x3FF; J1=(hw2>>13)&1; J2=(hw2>>11)&1; imm11=hw2&0x7FF
        I1=1-((J1^S)&1); I2=1-((J2^S)&1)
        imm=(S<<24)|(I1<<23)|(I2<<22)|(imm10<<12)|(imm11<<1)
        if imm & (1<<24): imm-= (1<<25)
        pc=BASE+off; tgt=pc+4+imm
        if tgt in targets: hits[tgt].append(pc)
    # BLX immediate not thumb-callable here; also 32-bit literal refs: check word equals target|1 or target
for t in sorted(targets):
    print(f"{t:#x}: BL sites {[hex(x) for x in hits[t]]}")
