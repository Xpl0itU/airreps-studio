import sys
sys.path.insert(0,"/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB+CS_MODE_MCLASS)
addr=0x08270758
reg=fd.registry(); led=fd.ledger(); rec=fd.resolve_record(addr, reg, led)
orig,c_bytes,r_bytes = fd.compile_candidates(addr, rec, reg)
for name,code in (("C",c_bytes),("RS",r_bytes)):
    print(f"=== {name} {len(code)} B ===")
    for ins in md.disasm(code, addr):
        print(f"{ins.address:#x}: {ins.bytes.hex():12s} {ins.mnemonic:8s} {ins.op_str}")
