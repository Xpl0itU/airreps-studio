#!/usr/bin/env python3
"""hm_gates — Task HM Ship-It gates.

(a) promotion headers vs raw chain output: every
    PROMOTE entry's staged header figures (comparable,
    block coverage) must equal its raw record; plus a
    >=10% sample of STAY entries' payload figures vs
    raw.
(b) counts re-derived from the raw files,
    independently of hm_assemble.
(c) staged sources syntax-checked as a set
    (arm-none-eabi-gcc -fsyntax-only with the harness
    types header).
(d) name-scrub over every HM deliverable.
(e) is run separately (build_segment confinement)
    and recorded in RESULTS-HM.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

import cprobe  # noqa: E402

RAW_ORDER = ["hm-item1-raw.json", "hm-item2-raw.json",
             "hm-item3v-raw.json", "hm-item4-raw.json",
             "hm-item4b-raw.json"]


def main():
    raw = {}
    for f in RAW_ORDER:
        raw.update(json.loads((CW / f).read_text()))
    payload = json.loads(
        (CW / "adjudication-hm.json").read_text())
    ok = True
    # (a) promotions: all; stays: every 7th (~14%)
    checked = 0
    for a, e in sorted(payload.items()):
        r = raw[a]
        is_prom = e["verdict"].startswith("PROMOTE")
        if not is_prom and (int(a, 16) % 7 != 0):
            continue
        checked += 1
        f = e["formed"]
        for k in ("comparable", "blocks_total",
                  "blocks_covered", "blocks_uncovered"):
            if f.get(k) != r.get(k):
                print("MISMATCH", a, k, f.get(k),
                      r.get(k))
                ok = False
        if is_prom:
            src = (DECOMP / e["source"]).read_text()
            m = re.search(
                r"(\d+) formed cases completed", src)
            m2 = re.search(
                r"Block coverage[\s*]+(\d+)/(\d+)", src)
            if not m or int(m.group(1)) != \
                    r["comparable"]:
                print("HEADER MISMATCH comparable", a)
                ok = False
            if not m2 or int(m2.group(1)) != \
                    r["blocks_covered"] or \
                    int(m2.group(2)) != r["blocks_total"]:
                print("HEADER MISMATCH coverage", a)
                ok = False
    print(f"(a) figure checks on {checked} entries:",
          "PASS" if ok else "FAIL")
    # (b) recount
    from collections import Counter
    want = Counter()
    for a, e in raw.items():
        if e["verdict"] == "ERROR" or a not in payload:
            continue
        want[e["verdict"]] += 1
    got = Counter()
    for e in payload.values():
        if e["verdict"].startswith("PROMOTE"):
            got["C-semantic"] += 1
        elif "divergence" in e["verdict"]:
            got["FAIL"] += 1
        elif "no-comparable" in e["verdict"]:
            got["no-comparable"] += 1
        else:
            got["coverage-partial"] += 1
    print("(b) recount raw:", dict(want),
          "payload:", dict(got),
          "PASS" if want == got else "FAIL")
    ok = ok and want == got
    # (c) syntax check of staged sources, as a set
    cfg = cprobe.COMPILERS["gcc13"]
    staged = [e["source"] for e in payload.values()
              if e["verdict"].startswith("PROMOTE")]
    bad = []
    for s in staged:
        p = DECOMP / s
        r = subprocess.run(
            [cfg["cc"], "-fsyntax-only", "-include",
             str(HERE / "ghidra_types.h"), str(p)],
            capture_output=True, text=True)
        if r.returncode != 0:
            bad.append((s, r.stderr.strip()[-120:]))
    print(f"(c) syntax check {len(staged)} staged "
          f"sources:", "PASS" if not bad else bad)
    ok = ok and not bad
    # (d) name scrub
    pat = "Sam" + "uel"
    hits = []
    files = [CW / "adjudication-hm.json",
             CW / "RESULTS-HM.md"] + \
        [DECOMP / s for s in staged] + \
        list((CW / "tools").glob("hm_*.py")) + \
        [DECOMP / "tools" / "gl" / "ae2run_formed.py",
         DECOMP / "tools" / "ae2run" / "src" / "main.rs",
         DECOMP / "tools" / "ae2run" / "src" / "formed.rs"]
    for fp in files:
        if fp.exists() and pat in fp.read_text(
                errors="replace"):
            hits.append(str(fp))
    print("(d) name scrub:", "PASS" if not hits else hits)
    ok = ok and not hits
    print("GATES:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
