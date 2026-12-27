#!/usr/bin/env python3
"""hw_gates — Task HW Ship-It gates.

(a) payload figures vs raw chain output (100% of the
    payload — a single STAY entry; there are no
    promotions, so the staged-header check is vacuous),
    plus the A/B and regression-control figures cited
    in RESULTS-HW checked against their raw files and
    standings of record.
(b) counts re-derived: payload composition, the
    ledger census fraction (HW changes no form), and
    the below-entry census tallies from hw-census.json.
(c) the payload entry's candidate source syntax-
    checked (arm-none-eabi-gcc -fsyntax-only).
(d) name-scrub over every HW deliverable.
(e) is run separately (build_segment confinement)
    and recorded in RESULTS-HW.
"""
import json
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"


def fig(r):
    return (r["verdict"], r["comparable"],
            r["blocks_covered"], r["blocks_total"])


def main():
    ok = True
    payload = json.loads(
        (CW / "adjudication-hw.json").read_text())
    raw = json.loads((CW / "hw-a76c-raw.json").read_text())
    off = json.loads(
        (CW / "hw-a76c-off-raw.json").read_text())
    ctrl = json.loads(
        (CW / "hw-controls-raw.json").read_text())

    # (a) payload entry vs raw
    a = "0x081ca76c"
    e, r = payload[a], raw[a]
    f = e["formed"]
    for k in ("comparable", "blocks_total", "blocks_covered",
              "blocks_uncovered", "joint_diag"):
        if f.get(k) != r.get(k):
            print("MISMATCH", a, k, f.get(k), r.get(k))
            ok = False
    print("(a) payload figures vs raw (1/1 entries):",
          "PASS" if ok else "FAIL")
    # (a2) A/B arm: HT's FAIL reproduced exactly
    want_off = ("FAIL", 21, 10, 13)
    got_off = fig(off[a])
    det = off[a]["fail_detail"]
    ab_ok = got_off == want_off and \
        det == "case arg1=0x0: r0 differs"
    print("(a2) flag-off A/B arm vs HT standing "
          f"{want_off} + fail detail: got {got_off}, "
          f"{det!r}:", "PASS" if ab_ok else "FAIL")
    ok = ok and ab_ok
    # (a3) regression controls vs standings of record
    want_ctrl = {
        "0x081ca518": ("C-semantic", 46, 15, 15),
        "0x0824cec0": ("coverage-partial", 30, 3, 8),
        "0x08342dd8": ("C-semantic", 36, 5, 5),
        "0x08342ea8": ("C-semantic", 36, 5, 5)}
    c_ok = True
    for ca, want in want_ctrl.items():
        got = fig(ctrl[ca])
        if got != want:
            print("CONTROL MISMATCH", ca, "want", want,
                  "got", got)
            c_ok = False
    print("(a3) regression controls (4/4):",
          "PASS" if c_ok else "FAIL")
    ok = ok and c_ok

    # (b) recounts
    kinds = Counter(
        "PROMOTE" if e["verdict"].startswith("PROMOTE")
        else "STAY" for e in payload.values())
    led = json.loads((DECOMP / "ledger.json").read_text())
    forms = Counter(
        (r.get("c_conversion") or {}).get("form", "")
        for r in led.values())
    inc = sum(n for f, n in forms.items()
              if f.startswith("C-"))
    active = len(led) - sum(
        n for f, n in forms.items()
        if f.startswith("dissolved"))
    print("(b) payload:", dict(kinds),
          f"| ledger: {inc} in C of {active} active")
    b_ok = kinds == Counter({"STAY": 1}) and \
        (inc, active) == (7237, 11228)
    census = json.loads((CW / "hw-census.json").read_text())
    tallies = Counter(r["class"] for r in census.values())
    print("(b) census tallies:", dict(tallies),
          "rows:", len(census))
    b_ok = b_ok and len(census) == active
    print("(b) recounts:", "PASS" if b_ok else "FAIL")
    ok = ok and b_ok

    # (c) syntax check of the candidate source of record
    src = DECOMP / payload[a]["probe_source"]
    r2 = subprocess.run(
        ["arm-none-eabi-gcc", "-fsyntax-only",
         "-mcpu=cortex-m4", "-mthumb", str(src)],
        capture_output=True, text=True)
    c2_ok = r2.returncode == 0
    print("(c) syntax check (1 source):",
          "PASS" if c2_ok else r2.stderr[-200:])
    ok = ok and c2_ok

    # (d) name scrub
    pat = "Sam" + "uel"
    files = [CW / "adjudication-hw.json",
             CW / "RESULTS-HW.md",
             CW / "hw-census.json"] + \
        list((CW / "tools").glob("hw_*.py")) + \
        [CW / "tools" / "ft_formed.py",
         CW / "tools" / "gi_formed.py",
         DECOMP / "tools" / "gl" / "ae2run_formed.py",
         DECOMP / "tools" / "ae2run" / "src" / "main.rs"]
    hits = [str(fp) for fp in files
            if fp.exists() and pat in
            fp.read_text(errors="replace")]
    print("(d) name scrub:", "PASS" if not hits else hits)
    ok = ok and not hits
    print("GATES:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
