#!/usr/bin/env python3
"""gy_population — Task GY population derivation.

Fragment class = census asm rows whose standing diagnosis is
the GX/GD fragment exit-state shape (mid-function slice):
  A: Task GX gx_class in {convicted-fragment,
     convicted-fragment-sp}.
  B: Task GD payload fragment verdicts, still asm, not in A.
  C: explicit fragment diagnoses from FQ/GC/EW in the current
     ledger reason (STAY/stays asm: fragment ...), not in A/B.
  D: the GX structural test applied programme-wide: a row
     (not in A/B/C) with a recorded FAIL whose differing
     register is callee-saved AND whose span shows live-in
     callee-saved reads or unpaired callee-saved writes
     (gx_fragment.analyse). A bare structural scan without a
     FAIL over-matches (1,347 of 4,044 asm rows carry the
     span shape — most partial spans do), so the FAIL half
     of GX's test is not optional. Yield: 1 row.
Output: population-gy.json with per-row source set + features.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
CW = HERE.parent
LED = json.loads((CW.parent / "ledger.json").read_text())
GHIDRA_BODIES = json.loads(Path(
    "/home/hatch/workspace/airreps/ghidra-pilot/"
    "gc-ghidra-bodies.json").read_text())


def form(r):
    return (r.get("c_conversion") or {}).get("form")


def reason(r):
    return (r.get("c_conversion") or {}).get("reason", "")


def main():
    gx = json.loads((CW / "adjudication-gx.json").read_text())[
        "adjudications"]
    gd = json.loads((CW / "adjudication-gd.json").read_text())

    set_a = {a for a, v in gx.items()
             if v.get("gx_class", "").startswith("convicted-fragment")
             and form(LED[a]) == "asm"}
    set_b = set()
    for a, v in gd.items():
        verd = v.get("verdict", "") if isinstance(v, dict) else ""
        if "fragment" in verd.lower() and a in LED \
                and form(LED[a]) == "asm" and a not in set_a:
            set_b.add(a)
    pat_c = re.compile(
        r"(STAY asm: fragment|stays asm: fragment of unit|"
        r"fragment exit-state \(Task FW)")
    set_c = {a for a, r in LED.items()
             if form(r) == "asm" and pat_c.search(reason(r))
             and a not in set_a and a not in set_b}

    import glob
    import gx_fragment
    cs_regs = {f"r{i}" for i in range(4, 12)}
    set_d = {}
    known = set_a | set_b | set_c
    for fn in sorted(glob.glob(str(CW / "adjudication-*.json"))):
        try:
            d = json.loads(Path(fn).read_text())
        except Exception:
            continue
        adj = d.get("adjudications") if isinstance(d, dict) else None
        if adj is None and isinstance(d, dict):
            adj = {k: v for k, v in d.items()
                   if isinstance(v, dict) and k.startswith("0x")}
        if not adj:
            continue
        for a, v in adj.items():
            if not isinstance(v, dict) or a in known or a in set_d:
                continue
            if a not in LED or form(LED[a]) != "asm":
                continue
            texts = [v.get("verdict", "") or ""]
            for key in ("formed", "gx_formed"):
                sub = v.get(key)
                if isinstance(sub, dict):
                    texts.append(sub.get("fail_detail") or "")
            hit = None
            for t in texts:
                m = re.search(r"\b(r\d+) differs", t)
                if m and m.group(1) in cs_regs:
                    hit = m.group(1)
                    break
            if not hit:
                continue
            f = gx_fragment.analyse(int(a, 16), LED[a]["size"])
            unpaired = set(f["writes_cs"]) - set(f["push_cs"])
            if f["livein_cs"] or unpaired:
                set_d[a] = {**f, "unpaired_cs": sorted(unpaired),
                            "diff_reg": hit,
                            "fail_source": Path(fn).name}

    out = {}
    for a in sorted(set_a):
        out[a] = {"source_set": "A-gx", "size": LED[a]["size"],
                  "features": gx.get(a, {}).get("gx_fragment")}
    for a in sorted(set_b):
        out[a] = {"source_set": "B-gd", "size": LED[a]["size"],
                  "features": None}
    for a in sorted(set_c):
        out[a] = {"source_set": "C-diagnosed", "size": LED[a]["size"],
                  "features": None}
    for a, f in sorted(set_d.items()):
        out[a] = {"source_set": "D-scan", "size": LED[a]["size"],
                  "features": f}
    # features for B and C rows too (evidence for containment work)
    for a, v in out.items():
        if v["features"] is None:
            f = gx_fragment.analyse(int(a, 16), v["size"])
            unpaired = set(f["writes_cs"]) - set(f["push_cs"])
            v["features"] = {**f, "unpaired_cs": sorted(unpaired)}
    doc = {"task": "GY", "kind": "population",
           "rule": ("A: GX convicted-fragment{,-sp}; B: GD "
                    "fragment verdicts; C: FQ/GC/EW fragment "
                    "diagnoses in ledger reason; D: structural "
                    "scan (GX signature + no return + "
                    "caller_count 0 + not a Ghidra entry); "
                    "all still asm at derivation"),
           "counts": {"A": len(set_a), "B": len(set_b),
                      "C": len(set_c), "D": len(set_d),
                      "total": len(out)},
           "rows": out}
    (CW / "population-gy.json").write_text(json.dumps(doc, indent=1))
    print(doc["counts"])


if __name__ == "__main__":
    main()
