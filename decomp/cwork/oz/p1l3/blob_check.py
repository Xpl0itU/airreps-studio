import sys
sys.path.insert(0,"/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB+CS_MODE_MCLASS)
for addr in (0x08270758, 0x08236162):
    reg=fd.registry(); led=fd.ledger(); rec=fd.resolve_record(addr, reg, led)
    print("record:", addr, hex(addr), rec.get("c_src"), rec.get("rs_src"))
    orig,c_bytes,r_bytes = fd.compile_candidates(addr, rec, reg)
    for name,code in (("C",c_bytes),("RS",r_bytes)):
        print(f"=== {addr:#x} {name} blob {len(code)} B ===")
        for ins in md.disasm(code, addr):
            if ins.mnemonic.startswith("b") or ins.mnemonic=="bl":
                print(f"{ins.address:#x}: {ins.mnemonic} {ins.op_str}")
