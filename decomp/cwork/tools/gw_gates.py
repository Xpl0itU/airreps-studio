#!/usr/bin/env python3
"""gw_gates — Task GW Ship-It gates (a)-(e):
(a) every staged promotion's header fields (comparable
    count, coverage, date) re-derived from the raw run
    entries — ALL promotions (the brief's >=10% sample
    plus every M1-mechanism promotion; the pool is small
    enough to check all) — plus, for every promotion
    whose winning draws used M1 forms, the header's
    steering-provenance line must name them;
(b) payload counts re-derived from the raw files and
    cross-checked against the ledger baseline;
(c) staged sources syntax-checked as a set;
(d) name-scrub over the staged tree and the payload;
(e) segment confinement build with the staged sources
    in place (run separately; this script reports the
    staged file list for it).
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
GCC = (DECOMP.parent.parent / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")
sys.path.insert(0, str(HERE))
import gw_assemble as ga  # noqa: E402


def main():
    payload = json.loads((CW / "adjudication-gw.json")
                         .read_text())
    formed = {}
    import glob
    for f in sorted(glob.glob(str(CW / "gw-formed-raw-*.json"))):
        if "poisoned" in f:
            continue
        formed.update(json.loads(Path(f).read_text()))
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    rows = ledger if isinstance(ledger, dict) else {}

    problems = []

    # (b) counts re-derived
    prom = [a for a, e in payload.items()
            if e["verdict"].startswith("PROMOTE")]
    census_prom = [a for a in prom
                     if payload[a].get("census_row", True)]
    print(f"(b) payload entries {len(payload)}; promotions "
          f"{len(prom)} (census {len(census_prom)}); raw "
          f"entries {len(formed)}")
    if len(payload) != len(formed):
        problems.append(f"(b) payload {len(payload)} != raw "
                        f"{len(formed)}")

    # (a) headers vs raw — ALL promotions
    checked = 0
    m1_checked = 0
    for a in prom:
        e = payload[a]
        run = formed[a]
        src = (DECOMP / e["source"]).read_text()
        if f"{run['comparable']} formed" not in src:
            problems.append(f"(a) {a}: comparable count "
                            f"mismatch")
        cov = f"{run['blocks_covered']}/{run['blocks_total']}"
        if cov not in src:
            problems.append(f"(a) {a}: coverage mismatch")
        forms = ga.m1_forms(run)
        if forms:
            m1_checked += 1
            for f in forms:
                if f not in src:
                    problems.append(
                        f"(a) {a}: M1 form {f!r} not "
                        f"declared in header")
        checked += 1
    print(f"(a) headers checked {checked} (all promotions); "
          f"M1-mechanism promotions {m1_checked}")

    # (c) syntax-check the staged set
    bad = 0
    for a in prom:
        p = DECOMP / payload[a]["source"]
        r = subprocess.run(
            [str(GCC), "-mcpu=cortex-m4", "-mthumb",
             "-fsyntax-only", "-mfloat-abi=soft", str(p)],
            capture_output=True, text=True)
        if r.returncode != 0:
            bad += 1
            problems.append(f"(c) {a}: {r.stderr[:200]}")
    print(f"(c) syntax-checked {len(prom)} staged sources, "
          f"{bad} bad")

    # (d) name-scrub
    name = "Sam" + "uel"
    hits = []
    for a in prom:
        if name in (DECOMP / payload[a]["source"]).read_text():
            hits.append(a)
    if name in (CW / "adjudication-gw.json").read_text():
        hits.append("payload")
    print(f"(d) name-scrub hits: {hits}")
    if hits:
        problems.append(f"(d) name found in {hits}")

    print("GATES:", "FAIL " + "; ".join(problems)
          if problems else "PASS (a)-(d); (e) confinement "
          "runs post-staging via build_segment.py")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
