"""Diagnosis only (ground truth): dump capture-slot words
for stock vs candidates on the failing directed cases."""
import json, os, sys
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP/"cwork/tools")); sys.path.insert(0, str(DECOMP/"tools"))
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
import fn_diff_test as fdt
sys.path.insert(0, str(DECOMP/"cwork/oz/p1l6"))
import directed as D
ft = fdt.ft
import ae2_probe as ae2

def run(tag, case_idx):
    addr, stubs, cases = D.RECS[tag]
    name, regov, extra = cases[case_idx]
    reg=fdt.registry(); led=fdt.ledger(); rec=fdt.resolve_record(addr, reg, led)
    orig,c_bytes,r_bytes = fdt.compile_candidates(addr, rec, reg)
    img = ft.IMAGE.read_bytes(); struct = ft.derive(addr, rec["size"], img)
    prof = dict(ft.PROFILES)["all-zero"]
    image, pokes = ft.build_case(struct, "all-zero", prof, img)
    kind = D.STUBKIND.get(tag)
    for sa, slot in stubs:
        st = D.stub_sp(slot) if kind and kind[0]=="sp" else D.stub(slot)
        pokes[sa]=st
    pokes.update(extra)
    regs = list(ft.base_regs(struct))
    for k,v in regov.items(): regs[k]=v
    callees = ft._callees_for(orig, addr)
    print(f"== {tag} case {name!r} callees={[hex(c) for c in (callees or ())]}")
    for nm, code in (("stock",orig),("C",c_bytes),("R",r_bytes)):
        o, err, wr = ae2._run_vma(code, addr, regs, image, 7, pokes=pokes or None, callees=callees or None)
        if o is None:
            print(nm, "ERROR", err); continue
        regs_out, writes = o[0], wr
        cap = {}
        for a, b in (writes or {}).items():
            if 0x04006000 <= a < 0x04006080:
                cap[hex(a)] = b.hex() if isinstance(b,(bytes,bytearray)) else b
        print(nm, f"r0={regs_out[0]:#010x} r1={regs_out[1]:#010x} r2={regs_out[2]:#010x} r3={regs_out[3]:#010x}", "capwrites:", cap)

run("082d0d90", 1)
run("082de568", 0)
run("08238dbc", 0)
