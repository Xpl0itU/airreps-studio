#!/usr/bin/env python3
"""Task OA Tier-1 runner: the pilot's run_gates.py, widened
to the 61-record packing set (oa-packing-sf.json).

Per record: relocated full gate (oa_gate_driver.py) +
relocated fn_diff (oa_fn_diff.py), exact-hold vs the ledger
baseline parsed into tier1-manifest.json. Records whose
pilot verdict was earned at the SAME cave (packing file
governs; all 8 in-pack pilot records match) are carried,
not re-run, and marked carried_from_pilot.

Usage: run_gates.py [entry ...]   (default: all unprocessed)
Each record writes gate-<tag>.json / fndiff-<tag>.json /
row-<tag>.json here; merge_rows.py assembles verdicts.json.
Run with the decomp-tools venv python and AE2RUN_BIN pinned
to the OA daemon build (target-v2 in this worktree)."""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
PY = sys.executable
ENV = None


def run(cmd, out_path):
    r = subprocess.run(cmd, capture_output=True, text=True,
                       env=ENV)
    out_path.write_text(r.stdout + r.stderr)
    return r


def main():
    import os
    global ENV
    ENV = dict(os.environ)
    assert ENV.get("AE2RUN_BIN", "").endswith(
        "target-v2/release/ae2run"), ENV.get("AE2RUN_BIN")
    manifest = {r["entry"]: r for r in json.loads(
        (HERE / "tier1-manifest.json").read_text())}
    pilot = {r["entry"]: r for r in json.loads(
        (HERE.parent / "pilot" / "verdicts.json").read_text())}
    want = sys.argv[1:] or list(manifest)
    for addr in want:
        rec = manifest[addr]
        tag = addr[2:]
        row_path = HERE / f"row-{tag}.json"
        if row_path.exists():
            print(addr, "already done, skip", flush=True)
            continue
        grow = {"entry": addr, "class": rec["class"],
                "subclass": rec["subclass"], "cave": rec["cave"],
                "cave_len": rec["cave_len"],
                "baseline": rec["baseline"]}
        pv = pilot.get(addr)
        if pv and pv["cave"] == rec["cave"] and pv["rescued"]:
            grow.update({"gate": pv["gate"],
                         "gate_exact_hold": pv["gate_exact_hold"],
                         "fndiff_verdict": pv["fndiff_verdict"],
                         "fndiff": pv["fndiff"],
                         "rescued": True,
                         "carried_from_pilot": True})
            row_path.write_text(json.dumps(grow, indent=1))
            print(addr, "CARRIED from pilot", flush=True)
            continue
        g = run([PY, str(DECOMP / "cwork" / "tools" /
                         "oa_gate_driver.py"),
                 addr, str(rec["census_span"]), rec["source"],
                 rec["config"], rec["entry_symbol"], rec["cave"]],
                HERE / f"gate-{tag}.log")
        try:
            gj = json.loads(g.stdout.strip().splitlines()[-1]) \
                if g.stdout.strip() else {}
        except Exception:
            gj = {}
        (HERE / f"gate-{tag}.json").write_text(
            json.dumps(gj, indent=1))
        grow["gate"] = gj
        b = rec["baseline"]
        grow["gate_exact_hold"] = bool(gj) and \
            gj.get("comparable", -1) >= b["comparable"] and \
            gj.get("failures", 1) == 0 and \
            gj.get("blocks_covered") == gj.get("blocks_total") and \
            gj.get("blocks_total", -1) >= b["blocks_total"] and \
            gj.get("verdict") == b["tier"]
        f = run([PY, str(DECOMP / "cwork" / "tools" /
                         "oa_fn_diff.py"),
                 addr, rec["cave"],
                 "--harvest", str(DECOMP / "cwork" / "lz" /
                                  "harvest-boot.json"),
                 "--out", str(HERE / f"fndiff-{tag}.json")],
                HERE / f"fndiff-{tag}.log")
        try:
            fj = json.loads((HERE / f"fndiff-{tag}.json")
                            .read_text())
            fres = fj["results"][0]
        except Exception:
            fres = {}
        grow["fndiff_verdict"] = fres.get("verdict")
        grow["fndiff"] = {k: fres.get(k) for k in
                          ("corpora", "comparable_total",
                           "divergent_cases", "reason")}
        grow["rescued"] = bool(grow["gate_exact_hold"]
                               and grow["fndiff_verdict"]
                               == "IDENTICAL")
        row_path.write_text(json.dumps(grow, indent=1))
        print(addr, "gate_hold", grow["gate_exact_hold"],
              "fndiff", grow["fndiff_verdict"], "RESCUED",
              grow["rescued"], flush=True)
    print("shard done")


if __name__ == "__main__":
    main()
