#!/usr/bin/env python3
"""OY-A prototype wrapper over fn_diff_test (no gate fork).

Modes:
  baseline -- run fn_diff_test unmodified (control: wrapper inert).
  proto    -- derived-constraint seeding (route iii): merge the
              call_model entry {0x081E4F7A: [0]} into every
              ft_formed.run_case / gi_formed.run_case call for the
              records under test. 0x081E4F7A is the fatal-handler
              gate callee: it returns 0 iff the RAM-resident status
              getter reached via veneer 0x08309770 (target
              0x040019F9, arg 0) returns exactly 4 -- the formed/
              ready state. Modelling the gate callee's return as 0
              models that state, identically on both legs (the
              standing Task FJ precedent for the handlers
              themselves). Existing per-case models win: the entry
              is only added when the case carries no entry for the
              target (setdefault), and never overrides a solver
              model that already keys it.

Usage: oy_fndiff.py <worktree> <mode> <out.json> <addr> [addr...]
Env: AE2RUN_BIN must point at the production Blood daemon
(md5 3244bc5e4d067de62ddc5fd1552c4347).
"""
import json
import os
import sys
from pathlib import Path

CHECK = 0x081E4F7A

wt = Path(sys.argv[1]).resolve()
mode = sys.argv[2]
outp = Path(sys.argv[3])
addrs = [int(a, 0) for a in sys.argv[4:]]
assert mode in ("baseline", "proto"), mode

TOOLS = wt / "decomp" / "cwork" / "tools"
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(wt / "decomp" / "tools"))
os.chdir(TOOLS)

import fn_diff_test as fdt  # noqa: E402
import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402

if mode == "proto":
    _orig_ft = ft.run_case
    _orig_gi = gi_formed.run_case

    def _merge(call_model):
        m = dict(call_model) if call_model else {}
        m.setdefault(CHECK, [0])
        m.setdefault(f"0x{CHECK:08x}", [0]) if False else None
        return m

    def run_case_ft(orig, cand, addr, regs, image, pokes, case,
                    cap=40000, call_model=None):
        return _orig_ft(orig, cand, addr, regs, image, pokes, case,
                        cap=cap, call_model=_merge(call_model))

    def run_case_gi(orig, cand, addr, regs, image, pokes, case,
                    cap=40000, call_model=None):
        return _orig_gi(orig, cand, addr, regs, image, pokes, case,
                        cap=cap, call_model=_merge(call_model))

    ft.run_case = run_case_ft
    gi_formed.run_case = run_case_gi
    # fn_diff_test imported ft as the same module object; its
    # ft.run_case lookup is dynamic, so the patch reaches it.

reg = fdt.registry()
led = fdt.ledger()
results = []
for a in addrs:
    r = fdt.test_record(a, reg, led, None, {"a", "b"}, 160)
    results.append(r)
    print(json.dumps({k: r.get(k) for k in
                      ("address", "verdict", "comparable_total",
                       "corpora")}, default=str)[:1200], flush=True)
outp.write_text(json.dumps({"tool": f"oy_fndiff[{mode}]",
                            "worktree": str(wt),
                            "results": results}, indent=1))
print("WROTE", outp)
