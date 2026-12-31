import struct, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
IMG = Path.home()/"workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
BASE = 0x08122000
img = IMG.read_bytes()
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB|CS_MODE_MCLASS); md.detail=True
def dis(addr, size):
    raw = img[addr-BASE: addr-BASE+size]
    for i in md.disasm(raw, addr):
        print(f"{i.address:#010x}: {i.bytes.hex():<10} {i.mnemonic:<8} {i.op_str}")
if __name__ == "__main__":
    dis(int(sys.argv[1],16), int(sys.argv[2]))
