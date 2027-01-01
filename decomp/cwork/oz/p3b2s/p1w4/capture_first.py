#!/usr/bin/env python3
"""PR-P1-W4: capture every ft.run_case invocation during corpus_a
for one record (C leg then R leg), in order, with full spec, so the
first R-leg non-pass spec can be replayed exactly. Form: 'blob'
(segment bytes, like blob_fn_diff) or 'src' (oa relocated compile,
like oa_fn_diff). Usage: capture_first.py <addr> <cave> <form> [blobfile]"""
import hashlib, json, os, pickle, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)

import fn_diff_test as fdt
import oa_reloc
import gi_formed

ft = fdt.ft
ADDR = int(sys.argv[1], 16)
CAVE = int(sys.argv[2], 16)
FORM = sys.argv[3]
BLOB = Path(sys.argv[4]).read_bytes() if len(sys.argv) > 4 else None

RS = fdt._load_rs_driver()
fdt.RS = RS
if FORM == "blob":
    def blob_compile(cfg, src, opt, symbol, addr, span, tag):
        return BLOB
    RS.rs_compile_candidate = blob_compile
else:
    RS.rs_compile_candidate = oa_reloc.make_relocated_compile(RS, CAVE)

orig_adjudicate = fdt.adjudicate
def adjudicate_at(addr_, size, src_rel, build):
    ft.CAND_ADDR = CAVE if str(src_rel).endswith(".rs") else None
    try:
        return orig_adjudicate(addr_, size, src_rel, build)
    finally:
        ft.CAND_ADDR = None
fdt.adjudicate = adjudicate_at

rec = fdt.resolve_record(ADDR, fdt.registry(), fdt.ledger())
print("record:", rec, flush=True)
orig_b, c_b, r_b = fdt.compile_candidates(ADDR, rec, fdt.registry())
print("orig", len(orig_b), "c", None if c_b is None else len(c_b),
      "r", None if r_b is None else len(r_b), flush=True)
(HERE / f"blob-{ADDR:08x}-orig.bin").write_bytes(orig_b)
if c_b: (HERE / f"blob-{ADDR:08x}-c.bin").write_bytes(c_b)
if r_b: (HERE / f"blob-{ADDR:08x}-r.bin").write_bytes(r_b)

captured = []
real_run_case = ft.run_case
def cap_run_case(orig, cand, addr, regs, image, pokes, case,
                 cap=40000, call_model=None):
    st, detail = real_run_case(orig, cand, addr, regs, image, pokes,
                               case, cap=cap, call_model=call_model)
    leg = "R" if bytes(cand) == bytes(r_b) else ("C" if bytes(cand) == bytes(c_b) else "?")
    captured.append({
        "idx": len(captured), "leg": leg, "status": st,
        "detail": detail, "case": case, "cap": cap,
        "regs": [int(x) for x in regs],
        "image": bytes(image), "pokes": pokes,
        "call_model": call_model,
        "cand_sha": hashlib.sha256(bytes(cand)).hexdigest()[:12],
        "cand_addr": ft.CAND_ADDR})
    return st, detail
gi_formed.run_case = cap_run_case
ft.run_case = cap_run_case

res = fdt.corpus_a(ADDR, rec)
for leg in ("C", "R"):
    if leg in res:
        from collections import Counter
        print(leg, Counter(c["status"] for c in res[leg]), flush=True)
with open(HERE / f"capture-{ADDR:08x}.pkl", "wb") as f:
    pickle.dump({"rec": {k: rec[k] for k in rec if k != "image"},
                 "captured": captured}, f)
meta = [{k: v for k, v in c.items() if k not in ("image", "pokes", "call_model")}
        | {"pokes": repr(c["pokes"]), "call_model": repr(c["call_model"])}
        for c in captured]
(HERE / f"capture-{ADDR:08x}.json").write_text(json.dumps(meta, indent=1))
rfails = [c for c in captured if c["leg"] == "R" and c["status"] != "pass"]
print("R non-pass captures:", [(c["idx"], c["case"], c["status"], c["detail"]) for c in rfails[:5]])
