"""Diagnosis only (ground truth): where does the 08202eb8
directed case fault?"""
import json, os, sys
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP/"cwork/tools")); sys.path.insert(0, str(DECOMP/"tools"))
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
import fn_diff_test as fdt
sys.path.insert(0, str(DECOMP/"cwork/oz/p1l5a"))
import directed as D
ft = fdt.ft
addr = 0x08202EB8
reg=fdt.registry(); led=fdt.ledger(); rec=fdt.resolve_record(addr, reg, led)
orig,c_bytes,r_bytes = fdt.compile_candidates(addr, rec, reg)
img = ft.IMAGE.read_bytes(); struct = ft.derive(addr, rec["size"], img)
prof = dict(ft.PROFILES)["all-zero"]
image, pokes = ft.build_case(struct, "all-zero", prof, img)
pokes[0x081D6A4C] = D.stub(D.CAP)
pokes[0x08202D60] = D.ret_stub(D.RAM)
pokes[D.RAM+0x14] = (0x081D6A4D).to_bytes(4,"little")
regs = list(ft.base_regs(struct)); regs[1]=0
import ae2_probe as ae2
callees = ft._callees_for(orig, addr)
print("callees:", [hex(c) for c in (callees or ())])
for name, code in (("stock",orig),("C",c_bytes),("R",r_bytes)):
    o, err, _ = ae2._run_vma(code, addr, regs, image, 7, pokes=pokes or None, callees=callees or None)
    print(name, "error" if o is None else f"r0={o[0][0]:#010x}", err if o is None else "")
