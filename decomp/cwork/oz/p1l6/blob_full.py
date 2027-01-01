import sys
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
for a in sys.argv[1:]:
    addr = int(a, 16)
    reg = fd.registry(); led = fd.ledger(); rec = fd.resolve_record(addr, reg, led)
    orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
    for name, code in (("C", c_bytes), ("RS", r_bytes)):
        print(f"=== {addr:#x} {name} blob {len(code)} B ===")
        for ins in md.disasm(code, addr):
            print(f"{ins.address:#x}: {ins.mnemonic} {ins.op_str}")
