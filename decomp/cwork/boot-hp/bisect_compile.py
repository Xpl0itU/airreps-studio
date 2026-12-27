import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
import ho, bootregion_probe as bp
from pathlib import Path

ENTRY = 0x08006424
pth, meta = ho.gen(ENTRY, 0x08005e64, 0x080065f4)
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
callees = [int(t, 16) for t in meta["ext_calls"]]
for cfgname, opt in (('gcc13','-O0'), ('gcc13','-O1'), ('gcc13','-Os'), ('gcc15','-Os'), ('llvm-et','-Os')):
    cfg = bp.COMPILERS[cfgname]
    obj = bp.compile_obj(cfg, Path(pth), opt, f"hpb_{ENTRY:08x}_{cfgname}")
    cand = bp.vma_bytes(cfg, obj, f"boot_{ENTRY:08x}", ENTRY, f"hpb_{ENTRY:08x}_{cfgname}")
    v, det, cov = bp.semantic_check_nonleaf(orig, cand, d_lo, ho.BASELINE, callees,
                                            meta["returns_value"], False, entry=ENTRY, cand_addr=ENTRY)
    print(cfgname, opt, "len", len(cand), "->", v, (det or '')[:110], flush=True)
