#!/usr/bin/env python3
"""Task OA pilot runner: relocated gate + relocated fn_diff
per pilot record, exact-hold vs the ledger baseline.

Writes gate-<addr>.json, fndiff-<addr>.json and
verdicts.json under decomp/cwork/oa/pilot/. Run with the
decomp-tools venv python and AE2RUN_BIN pinned to the OA
daemon build (target-v2 in this worktree)."""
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
    manifest = json.loads((HERE / "pilot-manifest.json").read_text())
    verdicts = []
    for rec in manifest:
        addr = rec["entry"]
        tag = addr[2:]
        grow = {"entry": addr, "class": rec["class"],
                "subclass": rec["subclass"], "cave": rec["cave"],
                "baseline": rec["baseline"]}
        # relocated full gate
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
        # relocated fn_diff (LZ corpora a,b,c; LZ harvest)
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
        verdicts.append(grow)
        print(addr, "gate_hold", grow["gate_exact_hold"],
              "fndiff", grow["fndiff_verdict"], "RESCUED",
              grow["rescued"], flush=True)
        (HERE / "verdicts.json").write_text(
            json.dumps(verdicts, indent=1))
    print("done", sum(1 for v in verdicts if v["rescued"]),
          "/", len(verdicts), "rescued")


if __name__ == "__main__":
    main()
