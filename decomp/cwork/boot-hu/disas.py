import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
BASE = Path('/home/hatch/workspace/airreps/fork-rewrite/decomp/build/bootregion/probe-baseline.bin').read_bytes()
XIP = 0x08000000
def words(addr, n):
    off = addr - XIP
    return [int.from_bytes(BASE[off+i:off+i+4],'little') for i in range(0, n*4, 4)]
def dis(addr, size):
    off = addr - XIP
    code = BASE[off:off+size]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    for i in md.disasm(code, addr):
        print(f"{i.address:#010x}: {i.mnemonic:8s} {i.op_str}")
if __name__ == '__main__':
    a = int(sys.argv[1], 16); s = int(sys.argv[2])
    dis(a, s)
