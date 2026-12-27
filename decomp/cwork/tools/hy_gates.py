#!/usr/bin/env python3
"""hy_gates — Task HY Ship-It gates.

(a) the promotion's staged header figures re-derived
    from hy-raw.json (100% of promotions), plus the
    regression controls: every field that carries a
    verdict (verdict, comparable, fail_detail,
    blocks covered/total/uncovered) in
    hy-controls-raw.json compared against the HW
    standings of record in hw-controls-raw.json.
(b) counts re-derived: payload composition; ledger
    census fraction pre-merge (7,237 of 11,228) and
    the post-merge projection (+1 -> 7,238).
(c) staged source + candidate source of record
    syntax-checked as a set (arm-none-eabi-gcc
    -fsyntax-only).
(d) name-scrub over every HY deliverable.
(e) is run separately (build_segment confinement
    with the source staged) and recorded in
    RESULTS-HY.
"""
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
A = "0x081ca76c"
CONTROLS = ["0x081ca518", "0x0824cec0",
            "0x08342dd8", "0x08342ea8"]


def main():
    ok = True
    payload = json.loads(
        (CW / "adjudication-hy.json").read_text())
    raw = json.loads((CW / "hy-raw.json").read_text())[A]

    # (a) payload + staged header vs raw
    e = payload[A]
    f = e["formed"]
    a_ok = True
    for k in ("comparable", "blocks_total",
              "blocks_covered", "blocks_uncovered",
              "joint_diag"):
        if f.get(k) != raw.get(k):
            print("MISMATCH", A, k, f.get(k), raw.get(k))
            a_ok = False
    hdr = (DECOMP / e["source"]).read_text()
    m = re.search(r"(\d+) formed cases completed", hdr)
    a_ok = a_ok and m and int(m.group(1)) == \
        raw["comparable"]
    m = re.search(r"Block coverage[\s*]+(\d+)/(\d+)", hdr)
    a_ok = a_ok and m and \
        (int(m.group(1)), int(m.group(2))) == \
        (raw["blocks_covered"], raw["blocks_total"])
    a_ok = a_ok and raw["verdict"] == "C-semantic" and \
        raw["fail_detail"] is None
    print("(a) promotion header vs raw (1/1):",
          "PASS" if a_ok else "FAIL")
    ok = ok and a_ok

    # (a2) regression controls vs HW standings
    new = json.loads(
        (CW / "hy-controls-raw.json").read_text())
    old = json.loads(
        (CW / "hw-controls-raw.json").read_text())
    a2 = True
    for c in CONTROLS:
        for k in ("verdict", "comparable", "fail_detail",
                  "blocks_covered", "blocks_total",
                  "blocks_uncovered"):
            if new[c].get(k) != old[c].get(k):
                print("CONTROL MISMATCH", c, k,
                      new[c].get(k), old[c].get(k))
                a2 = False
    print("(a2) regression controls (4/4, all verdict "
          "fields vs HW standings):",
          "PASS" if a2 else "FAIL")
    ok = ok and a2

    # (b) recounts
    kinds = Counter(
        "PROMOTE" if e["verdict"].startswith("PROMOTE")
        else "STAY" for e in payload.values())
    led = json.loads((DECOMP / "ledger.json").read_text())
    forms = Counter(
        (row.get("c_conversion") or {}).get("form", "")
        for row in led.values())
    inc = sum(n for fm, n in forms.items()
              if fm.startswith("C-"))
    active = len(led) - sum(
        n for fm, n in forms.items()
        if fm.startswith("dissolved"))
    print("(b) payload:", dict(kinds),
          f"| ledger pre-merge: {inc} in C of {active} "
          f"active; post-merge projection: {inc + 1}")
    b_ok = kinds == Counter({"PROMOTE": 1}) and \
        (inc, active) == (7237, 11228)
    print("(b) recounts:", "PASS" if b_ok else "FAIL")
    ok = ok and b_ok

    # (c) syntax check, staged + candidate, as a set
    srcs = [DECOMP / e["source"],
            DECOMP / e["probe_source"]]
    c_ok = True
    for s in srcs:
        r = subprocess.run(
            ["arm-none-eabi-gcc", "-fsyntax-only",
             "-mcpu=cortex-m4", "-mthumb", str(s)],
            capture_output=True, text=True)
        if r.returncode != 0:
            print("SYNTAX FAIL", s, r.stderr[-200:])
            c_ok = False
    print(f"(c) syntax check ({len(srcs)} sources):",
          "PASS" if c_ok else "FAIL")
    ok = ok and c_ok

    # (d) name scrub
    pat = "Sam" + "uel"
    files = [CW / "adjudication-hy.json",
             CW / "hy-raw.json",
             CW / "hy-controls-raw.json",
             CW / "hy-gen-report.json",
             CW / "population-hy.json",
             CW / "hy-gen" / "sim" /
             "fn_081ca76c__081ca76c.c",
             DECOMP / e["source"]] + \
        list((CW / "tools").glob("hy_*.py")) + \
        [CW / "tools" / "ft_formed.py"]
    res = CW / "RESULTS-HY.md"
    if res.exists():
        files.append(res)
    hits = [str(fp) for fp in files
            if fp.exists() and pat in
            fp.read_text(errors="replace")]
    print("(d) name scrub:", "PASS" if not hits else hits)
    ok = ok and not hits
    print("GATES:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
