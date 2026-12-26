#!/usr/bin/env python3
"""hb_population — Task HB stage-2 pool derivation
(RESULTS-HA §7): every record whose GU formed-chain
raw (gu-formed-raw-0.json + gu-formed-raw-1.json)
carries at least one joint_diag entry of the
provenance family — "gate value provenance not
steerable (X)" with X in {no-operand, rhs,
unknown-field, arr, *-unmodelled}. Derived count:
1,026 records (1,023 coverage-partial + 3 FAIL),
all present in population-gu.json. Writes
population-hb.json in the population-gu shape."""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent

PROV = re.compile(
    r"provenance not steerable "
    r"\((no-operand|rhs|unknown-field|arr|"
    r"[a-z]+-unmodelled)\)")


def main():
    addrs = {}
    for i in (0, 1):
        d = json.loads(
            (CW / f"gu-formed-raw-{i}.json").read_text())
        rows = d.values() if isinstance(d, dict) else d
        for r in rows:
            jd = r.get("joint_diag") or {}
            if any(PROV.search(str(v))
                   for v in jd.values()):
                addrs[r["address"]] = r.get("verdict")
    pop = json.loads((CW / "population-gu.json")
                     .read_text())
    funcs = [r for r in pop["functions"]
             if r["address"] in addrs]
    missing = set(addrs) - {r["address"] for r in funcs}
    if missing:
        raise SystemExit(
            f"pool records missing from population-gu: "
            f"{sorted(missing)}")
    out = {"task": "HB", "kind": "provenance pool "
           "(RESULTS-HA §7 derivation)",
           "count": len(funcs), "functions": funcs}
    (CW / "population-hb.json").write_text(
        json.dumps(out, indent=1))
    from collections import Counter
    print(f"pool: {len(funcs)} records; GU verdicts: "
          f"{dict(Counter(addrs.values()))}")


if __name__ == "__main__":
    main()
