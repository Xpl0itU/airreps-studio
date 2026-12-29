import struct, sys
from pathlib import Path

img = Path.home().joinpath("workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
BASE = 0x08122000
SEG_LO, SEG_HI = 0x081CA000, 0x0835D000  # census CM4 segment VA range

def word(a):
    return struct.unpack_from("<I", img, a - BASE)[0]

def bl_sites(target):
    hits = []
    for off in range(SEG_LO - BASE, SEG_HI - BASE - 4, 2):
        hw1, hw2 = struct.unpack_from("<HH", img, off)
        if (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0xD000:
            S = (hw1 >> 10) & 1; imm10 = hw1 & 0x3FF; J1 = (hw2 >> 13) & 1; J2 = (hw2 >> 11) & 1; imm11 = hw2 & 0x7FF
            I1 = 1 - ((J1 ^ S) & 1); I2 = 1 - ((J2 ^ S) & 1)
            imm = (S << 24) | (I1 << 23) | (I2 << 22) | (imm10 << 12) | (imm11 << 1)
            if imm & (1 << 24):
                imm -= (1 << 25)
            pc = BASE + off
            if pc + 4 + imm == target:
                hits.append(pc)
    return hits

def lit_sites(value):
    hits = []
    for off in range(SEG_LO - BASE, SEG_HI - BASE - 4, 4):
        if struct.unpack_from("<I", img, off)[0] == value:
            hits.append(BASE + off)
    # also unaligned
    for off in range(SEG_LO - BASE + 2, SEG_HI - BASE - 4, 4):
        if struct.unpack_from("<I", img, off)[0] == value:
            hits.append(BASE + off)
    return sorted(hits)

if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "bl":
        for x in sys.argv[2:]:
            t = int(x, 16)
            print(f"BL->{t:#x}: {[hex(s) for s in bl_sites(t)]}")
    elif mode == "lit":
        for x in sys.argv[2:]:
            v = int(x, 16)
            print(f"LIT {v:#x}: {[hex(s) for s in lit_sites(v)]}")
    elif mode == "words":
        a = int(sys.argv[2], 16); n = int(sys.argv[3], 0)
        for i in range(0, n, 4):
            print(f"{a+i:#010x}  {word(a+i):#010x}")
