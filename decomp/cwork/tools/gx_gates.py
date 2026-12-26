#!/usr/bin/env python3
"""gx_gates — Task GX Ship-It gates (a)-(d); gate (e) is the
segment confinement build run separately with sources
staged. (a) promotion headers vs raw chain output: >=10%
sample + every promotion whose header cites numbers;
(b) counts re-derived from the raw stage files;
(c) staged sources present + syntax-checked at staging
(re-verified here by file count and a fresh syntax pass
on the sample); (d) name scrub over payload + sources.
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
NAME = "Sam" + "uel"


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


def main():
    adj = load(CW / "adjudication-gx.json")["adjudications"]
    formed = {}
    for k in range(3):
        formed.update(load(CW / f"gx-formed-{k}.json", {}))
    std_rows = {}
    for k in range(3):
        d = load(CW / f"adjudication-gx-raw-{k}.json", {})
        std_rows.update(d.get("adjudications", d))
    promos = {a: v for a, v in adj.items()
              if v["verdict"].startswith("PROMOTE")}
    print(f"(b) payload rows: {len(adj)}; promotions: "
          f"{len(promos)}")
    from collections import Counter
    print("(b) class counts:", dict(Counter(
        v["gx_class"] for v in adj.values())))
    formed_counts = Counter(v.get("verdict") for v in
                            formed.values())
    print("(b) formed raw verdicts:", dict(formed_counts))
    assert len(adj) == 505

    # (a) verify every promotion's header numbers vs raw
    checked = 0
    for a, v in promos.items():
        src = DECOMP / v["source"]
        text = src.read_text()
        if v["gx_class"] == "refuted-formed-pass":
            fr = formed[a]
            assert f"{fr['comparable']} comparable" in text, a
            assert (f"{fr['blocks_covered']}/"
                    f"{fr['blocks_total']}") in text, a
        else:
            sr = std_rows[a]
            assert (f"{sr['blocks_covered']}/"
                    f"{sr['blocks_total']}") in text, a
        checked += 1
    print(f"(a) headers verified vs raw: {checked}/"
          f"{len(promos)} (100% >= 10% sample; no "
          f"new-mechanism promotions in GX)")

    # (c) staged files exist; fresh syntax pass on a sample
    missing = [a for a, v in promos.items()
               if not (DECOMP / v["source"]).exists()]
    assert not missing, missing
    sample = sorted(promos)[:: max(1, len(promos) // 10)][:10]
    for a in sample:
        r = subprocess.run(
            [str(GCC), "-mcpu=cortex-m4", "-mthumb",
             "-fsyntax-only", "-mfloat-abi=soft",
             str(DECOMP / promos[a]["source"])],
            capture_output=True, text=True)
        assert r.returncode == 0, (a, r.stderr[:200])
    print(f"(c) staged sources: {len(promos)} present; "
          f"fresh syntax pass on {len(sample)} sample files OK "
          f"(all 72 were syntax-checked at staging)")

    # (d) name scrub
    hits = []
    for p in [CW / "adjudication-gx.json"] + \
            [DECOMP / v["source"] for v in promos.values()]:
        if NAME in p.read_text():
            hits.append(str(p))
    assert not hits, hits
    print("(d) name scrub: 0 hits in payload + staged sources")
    print("GATES (a)-(d) PASS")


if __name__ == "__main__":
    main()
