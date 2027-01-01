#!/usr/bin/env python3
"""OZ P3-B2S step 1b: in-span byte-check with the faithful
in-place gate compile (fw_opt_driver_rs.rs_compile_candidate
at the stock entry, NY recipe env per JV4 placed-a) vs the
packaged segment. Replaces bytecheck.py's in-span rows, which
used the relocated wrapper (wrong geometry at the entry)."""
import json, os, sys
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
OZ = DECOMP / "cwork/oz"
BASE = 0x81CA000
SEG = (OZ / "p3b2/segment-v8-ext.bin").read_bytes()
RS = None
LED = None
CB = None


def init_worker():
    global RS, LED, CB
    sys.path.insert(0, str(HERE))
    import compile_blob
    CB = compile_blob
    RS = compile_blob.load_rs()
    LED = json.loads((DECOMP / "ledger.json").read_text())


def do(task):
    addr, form = task
    import re
    for k in ("NY_RS_OPT", "NY_RS_TARGET_DIR", "RUSTC_BOOTSTRAP",
              "NY_RS_EXTRA"):
        os.environ.pop(k, None)
    os.environ.update(CB.form_env(form))
    e = LED[addr]
    src_rel = e["c_conversion"]["source"]
    src = DECOMP / src_rel
    symbol = Path(src_rel).stem
    span = int(e["size"])
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)",
                  e["c_conversion"]["proof"])
    build = m.group(1) if m else "gcc13@-Os"
    cname, opt = build.split("@")
    ft = RS.ft
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    RS.RS_ENTRY_SYMBOL = symbol
    try:
        blob = RS.rs_compile_candidate(cfg, src, opt, symbol,
                                       int(addr, 16), span,
                                       f"b2sin_{addr[2:]}")
    except Exception as ex:
        return {"addr": addr, "error": str(ex)[:300]}
    off = int(addr, 16) - BASE
    seg_slice = SEG[off:off + len(blob)]
    return {"addr": addr, "gate_len": len(blob),
            "seg_equal": seg_slice == blob}


def main():
    pop = json.loads((OZ / "p3b1/population.json").read_text())
    jv4a = json.loads((HERE / "jv4-placed-a.json").read_text())
    jv4_recipe = {r["addr"]: r["rs_recipe"] for r in jv4a["in_span"]}
    tasks = []
    for r in pop["records"]:
        if r["route"] != "in-span":
            continue
        recipe = jv4_recipe.get(r["address"]) or \
            (r["recipe"]["rs"] if isinstance(r.get("recipe"), dict)
             else "standing")
        form = {"json": "json-ny", "o3": "o3"}.get(recipe,
                                                   "standing")
        tasks.append((r["address"], form))
    with Pool(6, initializer=init_worker) as pool:
        res = {r["addr"]: r for r in pool.imap_unordered(do, tasks)}
    json.dump(res, open(HERE / "bytecheck-inspan.json", "w"),
              indent=1)
    diff = [a for a, r in res.items()
            if r.get("seg_equal") is False]
    errs = [a for a, r in res.items() if r.get("error")]
    print("in-span checked", len(res), "differ", len(diff),
          "errors", len(errs))
    for a in sorted(diff):
        print("DIFF", a, res[a]["gate_len"])
    for a in sorted(errs):
        print("ERR", a, res[a]["error"][:120])


if __name__ == "__main__":
    main()
