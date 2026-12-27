#!/usr/bin/env python3
"""hm_regen4 — Task HM item 4 completion: the differs
set's asm records that carry no candidate source in
any payload get one generated with the current
gen_band at their adjudicated span (the census4 size)
into cwork/hm-gen4/, and population-hm4b.json is
written for hm_run. Promoted records are excluded —
their proofs are hand-written / std-chain era and do
not run on the formed chain (named in RESULTS-HM).
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402
import fp_probe  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True


def main():
    pop = json.loads((CW / "population-hm4.json")
                     .read_text())["functions"]
    raw = json.loads((CW / "hm-item4-raw.json").read_text())
    cen4 = json.loads((CW / "hm-census4.json").read_text())
    rows = []
    for r in pop:
        a = r["address"]
        if raw.get(a, {}).get("verdict") != "ERROR":
            continue
        if r.get("hm_form_before") == "C-semantic":
            continue
        size = cen4["population"][a]["size"]
        fp_probe.gen_candidates(
            {"address": a, "symbol": f"fn_{a[2:]}",
             "size": size}, CW / "hm-gen4", MD)
        r2 = dict(r)
        r2["prior"] = {
            "probe_source":
                f"cwork/hm-gen4/sim/fn_{a[2:]}__{a[2:]}.c",
            "probe_semantic_build": "gcc13@-Os",
            "size_correction": r.get("size_correction"),
        }
        rows.append(r2)
        print(a, "generated at span", size, flush=True)
    (CW / "population-hm4b.json").write_text(json.dumps(
        {"functions": rows}, indent=1))
    print(len(rows), "rows")


if __name__ == "__main__":
    main()
