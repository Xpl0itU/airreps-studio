#!/usr/bin/env python3
"""Task OA Tier-2 probe gate runner: the pilot's run_gates
pattern for the single probe record 0x082a13e4 relocated to
the beyond-segment cave 0x08367000. Writes gate-082a13e4.json,
fndiff-082a13e4.json and verdicts.json next to this script.
Run with AE2RUN_BIN pinned to the in-worktree target-v2
ae2run build."""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
PY = sys.executable

ADDR = "0x082a13e4"
CAVE = "0x8367000"
BASELINE = {"comparable": 30, "failures": 0,
            "blocks_covered": 8, "blocks_total": 8,
            "tier": "C-semantic"}
SOURCE = "src/rust/lookup_with_fallbacks__082a13e4.rs"
CONFIG = "gcc13@-Os"
SYMBOL = "lookup_with_fallbacks__082a13e4"
SPAN = 90


def run(cmd, out_path):
    import os
    r = subprocess.run(cmd, capture_output=True, text=True,
                       env=dict(os.environ))
    out_path.write_text(r.stdout + r.stderr)
    return r


def main():
    g = run([PY, str(DECOMP / "cwork" / "tools" /
                     "oa_gate_driver.py"),
             ADDR, str(SPAN), SOURCE, CONFIG, SYMBOL, CAVE],
            HERE / "gate-082a13e4.log")
    try:
        gj = json.loads(g.stdout.strip().splitlines()[-1]) \
            if g.stdout.strip() else {}
    except Exception:
        gj = {}
    (HERE / "gate-082a13e4.json").write_text(json.dumps(gj, indent=1))
    b = BASELINE
    gate_hold = bool(gj) and \
        gj.get("comparable", -1) >= b["comparable"] and \
        gj.get("failures", 1) == 0 and \
        gj.get("blocks_covered") == gj.get("blocks_total") and \
        gj.get("blocks_total", -1) >= b["blocks_total"] and \
        gj.get("verdict") == b["tier"]
    f = run([PY, str(DECOMP / "cwork" / "tools" / "oa_fn_diff.py"),
             ADDR, CAVE,
             "--harvest", str(DECOMP / "cwork" / "lz" /
                              "harvest-boot.json"),
             "--out", str(HERE / "fndiff-082a13e4.json")],
            HERE / "fndiff-082a13e4.log")
    try:
        fj = json.loads((HERE / "fndiff-082a13e4.json").read_text())
        fres = fj["results"][0]
    except Exception:
        fres = {}
    verdict = {"entry": ADDR, "cave": CAVE, "baseline": b,
               "gate": gj, "gate_exact_hold": gate_hold,
               "fndiff_verdict": fres.get("verdict"),
               "fndiff": {k: fres.get(k) for k in
                          ("corpora", "comparable_total",
                           "divergent_cases", "reason")},
               "rescued": bool(gate_hold and
                               fres.get("verdict") == "IDENTICAL")}
    (HERE / "verdicts.json").write_text(json.dumps([verdict], indent=1))
    print(ADDR, "gate_hold", gate_hold, "fndiff",
          fres.get("verdict"), "RESCUED", verdict["rescued"],
          flush=True)


if __name__ == "__main__":
    main()
