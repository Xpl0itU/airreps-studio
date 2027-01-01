"""Diagnosis only: ground-truth r0 read-out for the directed
code-3 case of 0x08270758 (AE2RUN_GROUND_TRUTH=1)."""
import json, os, sys
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP/"cwork/tools")); sys.path.insert(0, str(DECOMP/"tools"))
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
import fn_diff_test as fdt
ft = fdt.ft
addr = 0x08270758
REC, MSG, SUB, P = 0x04006100, 0x04006200, 0x04006300, 0x04006400
reg=fdt.registry(); led=fdt.ledger(); rec=fdt.resolve_record(addr, reg, led)
orig,c_bytes,r_bytes = fdt.compile_candidates(addr, rec, reg)
img = ft.IMAGE.read_bytes(); struct = ft.derive(addr, rec["size"], img)
prof = dict(ft.PROFILES)["all-zero"]
image, pokes = ft.build_case(struct, "all-zero", prof, img)
def hw(v): return v.to_bytes(2,"little")
def wd(v): return v.to_bytes(4,"little")
pokes[MSG]=bytes([4]); pokes[MSG+8]=wd(P); pokes[P+4]=hw(0x120); pokes[P+6]=hw(0x20)
pokes[REC+12]=wd(SUB); pokes[SUB+22]=hw(0x55); pokes[REC+26]=hw(0x66); pokes[REC+36]=hw(0)
regs = list(ft.base_regs(struct)); regs[0]=REC; regs[1]=MSG
import ae2_probe as ae2
callees = ft._callees_for(orig, addr)
print("callees:", [hex(c) for c in (callees or ())])
for name, code in (("stock",orig),("C",c_bytes),("R",r_bytes)):
    o, err, _ = ae2._run_vma(code, addr, regs, image, 7, pokes=pokes or None, callees=callees or None)
    print(name, "error" if o is None else f"r0={o[0][0]:#010x} sp={o[1]:#x}", err if o is None else "")
