#!/usr/bin/env python3
"""hq_gates — Task HQ Ship-It gates.

(a) payload figures vs raw chain output: the payload
    has exactly one entry (0 promotions — the census
    population contains no promoted record); its
    formed figures and the isolation-control figures
    are checked against hq-raw.json + hq-raw-buggy.json
    (100% of the payload, >= the 10% rule).
(b) counts re-derived: census populations recounted
    from hq-census.json / hq-census2.json and the
    regression verdicts compared against the HM raws
    (0x08223954's HM figures come from hm-item2-raw).
(c) candidate sources syntax-checked as a set
    (arm-none-eabi-gcc -fsyntax-only with the harness
    types header): the regenerated fixed candidate +
    the buggy control candidate. No sources are staged
    into decomp/src (no promotions).
(d) name-scrub over every HQ deliverable.
(e) is run separately (build_segment confinement) and
    recorded in RESULTS-HQ.
"""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

import cprobe  # noqa: E402


def main():
    ok = True
    payload = json.loads(
        (CW / "adjudication-hq.json").read_text())
    raw = json.loads((CW / "hq-raw.json").read_text())
    buggy = json.loads(
        (CW / "hq-raw-buggy.json").read_text())
    # (a)
    a = "0x081ca518"
    e, r, b = payload[a], raw[a], buggy[a]
    f = e["formed"]
    checks = [
        f["comparable"] == r["comparable"],
        f["blocks_total"] == r["blocks_total"],
        f["blocks_covered"] == r["blocks_covered"],
        f["blocks_uncovered"] == r["blocks_uncovered"],
        e["hq_isolation_control"]["buggy_comparable"]
        == b["comparable"],
        e["hq_isolation_control"]["buggy_coverage"]
        == f"{b['blocks_covered']}/{b['blocks_total']}",
        set(e["hq_isolation_control"]
            ["cases_fail_buggy_pass_fixed"]) ==
        {str(c["case"]) for c in r["cases"]
         if c["status"] == "pass"} &
        {str(c["case"]) for c in b["cases"]
         if c["status"] == "fail"},
        not any(v.startswith("PROMOTE")
                for v in (x["verdict"]
                          for x in payload.values())),
    ]
    print("(a) payload vs raw (1 entry, 0 promotions):",
          "PASS" if all(checks) else f"FAIL {checks}")
    ok = ok and all(checks)
    # (b)
    c1 = json.loads((CW / "hq-census.json").read_text())
    c2 = json.loads((CW / "hq-census2.json").read_text())
    diffs = json.loads(
        (CW / "hq-regen-diff.json").read_text())
    reg = json.loads((CW / "hq-reg-raw.json").read_text())
    reg1 = json.loads((CW / "hq-reg-raw1.json").read_text())
    hm2 = json.loads((CW / "hm-item2-raw.json").read_text())
    hm_all = {}
    for fn_ in ("hm-item1-raw.json", "hm-item2-raw.json",
                "hm-item3v-raw.json", "hm-item4-raw.json",
                "hm-item4b-raw.json"):
        hm_all.update(json.loads((CW / fn_).read_text()))

    def hm_verdict(x):
        if x["fail_detail"]:
            return "FAIL"
        if x["comparable"] == 0:
            return "no-comparable"
        if x["blocks_covered"] >= x["blocks_total"]:
            return "C-semantic"
        return "coverage-partial"
    reg_expect = {
        "0x082174a8": hm_verdict(hm_all["0x082174a8"]),
        "0x081e412c": hm_verdict(hm_all["0x081e412c"]),
        "0x082b9adc": hm_verdict(hm_all["0x082b9adc"]),
        "0x081ca76c": hm_verdict(hm_all["0x081ca76c"]),
        "0x0824cec0": hm_verdict(hm_all["0x0824cec0"]),
    }
    reg_ok = all(reg[k]["verdict"] == v
                 for k, v in reg_expect.items())
    reg1_ok = (
        reg1["0x08223954"]["verdict"] == "C-semantic"
        and reg1["0x08223954"]["comparable"]
        == hm2["0x08223954"]["comparable"]
        and reg1["0x08223954"]["blocks_covered"]
        == hm2["0x08223954"]["blocks_covered"])
    counts_ok = [
        c1["checked_sources"] == 9827,
        len(c1["population"]) == 0,
        len(c2["population"]) == 1,
        list(c2["population"]) == [a],
        all(v["byte_identical"] for v in diffs.values())
        and len(diffs) == 8,
        reg_ok, reg1_ok,
    ]
    print("(b) counts re-derived (censuses 0 + 1; "
          "regen diff 8/8 identical; regression "
          "verdicts 6/6 reproduced):",
          "PASS" if all(counts_ok) else
          f"FAIL {counts_ok} reg_ok={reg_ok} "
          f"reg1_ok={reg1_ok}")
    ok = ok and all(counts_ok)
    # (c)
    cfg = cprobe.COMPILERS["gcc13"]
    bad = []
    for s in ("cwork/hq-gen/sim/fn_081ca518__081ca518.c",
              "cwork/hq-gen-buggy/sim/"
              "fn_081ca518__081ca518.c"):
        p = DECOMP / s
        r = subprocess.run(
            [cfg["cc"], "-fsyntax-only", "-include",
             str(HERE / "ghidra_types.h"), str(p)],
            capture_output=True, text=True)
        if r.returncode != 0:
            bad.append((s, r.stderr.strip()[-120:]))
    print("(c) syntax check 2 candidate sources:",
          "PASS" if not bad else bad)
    ok = ok and not bad
    # (d)
    pat = "Sam" + "uel"
    hits = []
    files = [CW / "adjudication-hq.json",
             CW / "RESULTS-HQ.md",
             CW / "hq-census.json",
             CW / "hq-census2.json"] + \
        list((CW / "tools").glob("hq_*.py")) + \
        [DECOMP / "cwork/hq-gen/sim/"
         "fn_081ca518__081ca518.c"]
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
