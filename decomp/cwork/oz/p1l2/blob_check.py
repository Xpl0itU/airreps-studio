import sys
sys.path.insert(0,"/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
reg=fd.registry(); led=fd.ledger(); rec=fd.resolve_record(0x081f8d70, reg, led)
orig,c_bytes,r_bytes = fd.compile_candidates(0x081f8d70, rec, reg)
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB+CS_MODE_MCLASS)
for name,code in (("C",c_bytes),("RS",r_bytes)):
    print(f"=== {name} blob {len(code)} B ===")
    for ins in md.disasm(code, 0x081f8d70):
        if ins.mnemonic.startswith("b") or ins.mnemonic=="bl":
            print(f"{ins.address:#x}: {ins.mnemonic} {ins.op_str}")
