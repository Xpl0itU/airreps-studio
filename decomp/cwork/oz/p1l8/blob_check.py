import sys
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
ADDRS = [int(x, 16) for x in sys.argv[1:]] or [0x081EC070, 0x0833E464, 0x0828F1A8]
for addr in ADDRS:
    reg = fd.registry(); led = fd.ledger(); rec = fd.resolve_record(addr, reg, led)
    print("record:", hex(addr), rec.get("c_src"), rec.get("rs_src"))
    if rec.get("untestable"):
        print("  untestable:", rec["untestable"]); continue
    orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
    for name, code in (("C", c_bytes), ("RS", r_bytes)):
        if code is None:
            print(f"=== {addr:#x} {name} blob NONE ==="); continue
        print(f"=== {addr:#x} {name} blob {len(code)} B ===")
        for ins in md.disasm(code, addr):
            print(f"{ins.address:#x}: {ins.mnemonic} {ins.op_str}")
