# Ground-truth diagnosis ONLY (Python reference runner); no verdict taken.
import os, sys, json
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/oz/p1l7")
import fn_diff_test as fd
import directed as D
addr, stubs, cases = D.RECS["08279960"]
pokes_stub={}
for sa, slot, kind in stubs: pokes_stub[sa]=D.stub(slot)
reg=fd.registry(); led=fd.ledger(); rec=fd.resolve_record(addr, reg, led)
img=fd.ft.IMAGE.read_bytes()
orig,c_bytes,r_bytes=fd.compile_candidates(addr, rec, reg)
struct=fd.ft.derive(addr, rec["size"], img)
prof0=dict(fd.ft.PROFILES)["all-zero"]; regs0=fd.ft.base_regs(struct)
name, regov, extra = cases[0]
image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
pokes={**pokes, **pokes_stub, **extra}
regs=list(regs0)
for k,v in regov.items(): regs[k]=v
cm=D.CALL_MODELS["08279960"]
import ae2_probe as ae2
for label, blob in (("stock",orig),("C",c_bytes),("RS",r_bytes)):
    kw={"cap":40000,"pokes":pokes,"call_model":cm}
    out,err,_=ae2._run_vma(blob, addr, regs, image, 999999, **kw)
    if out is None: print(label,"None",err); continue
    regs_out, sp, mem = out
    capw = mem.get("win_04000000", b"")
    # capture slot 0x04006000 is within RAM window; find its offset via mem dict keys
    print(label, "regs", [hex(x) for x in regs_out[:6]], "sp", hex(sp))
    for k,v in mem.items():
        if k!="stack": print(" ", k, len(v))
