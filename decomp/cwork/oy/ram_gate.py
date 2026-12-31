#!/usr/bin/env python3
"""ram_gate — Task OY-B gate wrapper over fn_diff_test (no gate fork).

Modes:
  baseline -- fn_diff_test unmodified (standing seeded RAM).
  model    -- merge ram_model.build_overlay() (the boot scatter-load
              RAM image) into every ft_formed/gi_formed run_case
              call's pokes, identically for both legs; per-case
              pokes win on overlap. RAM the scatter-load does not
              cover keeps the standing seeded behaviour.

Usage: ram_gate.py <worktree> <mode> <out.json> <addr> [addr...]
Env: AE2RUN_BIN must point at the production Blood daemon
(md5 3244bc5e4d067de62ddc5fd1552c4347); TMPDIR must be a
workspace-disk dir (daemon sockets; /tmp is a 512 MB tmpfs).
Runs fn_diff_test.test_record (corpora a+b) with cwd set to
the worktree's tools dir, exactly as the chain's own wrappers
drive it; adjudication is the daemon's, this wrapper only
merges pokes in model mode.
"""
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

wt = Path(sys.argv[1]).resolve()
mode = sys.argv[2]
outp = Path(sys.argv[3])
addrs = [int(a, 0) for a in sys.argv[4:]]
assert mode in ("baseline", "model"), mode

TOOLS = wt / "decomp" / "cwork" / "tools"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(wt / "decomp" / "tools"))
os.chdir(TOOLS)

import fn_diff_test as fdt  # noqa: E402
import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402

if mode == "model":
    import ram_model
    OVERLAY = ram_model.build_overlay()
    _orig_ft = ft.run_case
    _orig_gi = gi_formed.run_case

    def _merge(pokes):
        p = dict(OVERLAY)
        if pokes:
            p.update(pokes)
        return p

    def run_case_ft(orig, cand, addr, regs, image, pokes, case,
                    cap=40000, call_model=None):
        return _orig_ft(orig, cand, addr, regs, image, _merge(pokes),
                        case, cap=cap, call_model=call_model)

    def run_case_gi(orig, cand, addr, regs, image, pokes, case,
                    cap=40000, call_model=None):
        return _orig_gi(orig, cand, addr, regs, image, _merge(pokes),
                        case, cap=cap, call_model=call_model)

    ft.run_case = run_case_ft
    gi_formed.run_case = run_case_gi

reg = fdt.registry()
led = fdt.ledger()
results = []
for a in addrs:
    r = fdt.test_record(a, reg, led, None, {"a", "b"}, 160)
    results.append(r)
    print(json.dumps({k: r.get(k) for k in
                      ("address", "verdict", "comparable_total",
                       "corpora")}, default=str)[:2000], flush=True)
outp.write_text(json.dumps(results, indent=1, default=str))
print("WROTE", outp, flush=True)
