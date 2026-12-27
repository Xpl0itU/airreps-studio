#!/usr/bin/env python3
"""hx_gates — Task HX Ship-It gates.

(a) payload figures vs raw chain output (100% of the
    payload — a single STAY entry; there are no
    promotions, so the staged-header check is
    vacuous), plus the directed-case outcomes the
    verdict cites (8 pass, 3 fault-skip with the
    recorded fault string) re-derived from the raw
    case list.
(b) counts re-derived: payload composition and the
    ledger census fraction (HX changes no form).
(c) the payload entry's candidate source syntax-
    checked (arm-none-eabi-gcc -fsyntax-only).
(d) name-scrub over every HX deliverable.
(e) is run separately (build_segment confinement)
    and recorded in RESULTS-HX.
"""
import json
import subprocess
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
A = "0x081ca76c"


def main():
    ok = True
    payload = json.loads(
        (CW / "adjudication-hx.json").read_text())
    raw = json.loads((CW / "hx-raw.json").read_text())

    # (a) payload entry vs raw
    e, r = payload[A], raw[A]
    f = e["formed"]
    for k in ("comparable", "blocks_total", "blocks_covered",
              "blocks_uncovered", "joint_diag"):
        if f.get(k) != r.get(k):
            print("MISMATCH", A, k, f.get(k), r.get(k))
            ok = False
    # (a2) directed-case outcomes cited in the verdict
    cases = {c["case"]: (c["status"], c["detail"])
             for c in r["cases"]}
    want_pass = ["hx-pow2-b", "hx-div0", "hx-pow2-neg",
                 "hx-pow2-a", "hx-exact-1", "hx-exact-2",
                 "hx-exact-3", "hx-exact-neg"]
    want_skip = ["hx-uf-min", "hx-uf-edge", "hx-uf-deep"]
    a2 = all(cases.get(n) == ("pass", "") for n in want_pass)
    a2 = a2 and all(
        cases.get(n, ("", ""))[0] == "skip" and
        "UC_ERR_INSN_INVALID" in cases.get(n, ("", ""))[1]
        for n in want_skip)
    a2 = a2 and r["comparable"] == sum(
        1 for c in r["cases"] if c["status"] == "pass")
    print("(a) payload figures vs raw (1/1 entries) + "
          "directed outcomes (8 pass / 3 fault-skip):",
          "PASS" if (ok and a2) else "FAIL")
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
          f"| ledger: {inc} in C of {active} active")
    b_ok = kinds == Counter({"STAY": 1}) and \
        (inc, active) == (7237, 11228)
    print("(b) recounts:", "PASS" if b_ok else "FAIL")
    ok = ok and b_ok

    # (c) syntax check of the candidate source of record
    src = DECOMP / payload[A]["probe_source"]
    r2 = subprocess.run(
        ["arm-none-eabi-gcc", "-fsyntax-only",
         "-mcpu=cortex-m4", "-mthumb", str(src)],
        capture_output=True, text=True)
    c_ok = r2.returncode == 0
    print("(c) syntax check (1 source):",
          "PASS" if c_ok else r2.stderr[-200:])
    ok = ok and c_ok

    # (d) name scrub
    pat = "Sam" + "uel"
    files = [CW / "adjudication-hx.json",
             CW / "RESULTS-HX.md",
             CW / "hx-raw.json",
             CW / "hx-trace-hx-uf-min.json",
             CW / "hx-trace-hx-uf-edge.json"] + \
        list((CW / "tools").glob("hx_*.py")) + \
        [CW / "tools" / "ft_formed.py"]
    hits = [str(fp) for fp in files
            if fp.exists() and pat in
            fp.read_text(errors="replace")]
    print("(d) name scrub:", "PASS" if not hits else hits)
    ok = ok and not hits
    print("GATES:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
