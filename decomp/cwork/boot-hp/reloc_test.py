import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
import ho, bootregion_probe as bp

for ENTRY in (0x08006424, 0x080061d0):
    pth, meta = ho.gen(ENTRY, 0x08005e64, 0x080065f4)
    cand = ho.compile_cand(pth, ENTRY, f"hp_{ENTRY:08x}")
    d_lo, d_hi = (int(x, 16) for x in meta["descent"])
    orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
    callees = [int(t, 16) for t in meta["ext_calls"]]
    print(f"== {ENTRY:#x} cand len {len(cand)} callees {[hex(c) for c in callees]}", flush=True)
    v, det, cov = bp.semantic_check_nonleaf(
        orig, cand, d_lo, ho.BASELINE, callees, meta["returns_value"], False,
        entry=ENTRY, cand_addr=0x0800d000, cand_entry=0x0800d000)
    print("  relocated:", v, (det or '')[:160], "cov", cov, flush=True)
