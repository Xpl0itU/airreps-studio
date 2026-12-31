#!/usr/bin/env python3
"""OZ P2-A: oa_gate_driver (relocated exact-hold gate) under the
OY RAM model — no gate fork. Imports oa_gate_driver, rebinds the
run_case attributes of the exact gi_formed/ft_formed module
objects it uses to wrappers that merge ram_model.build_overlay()
into every case's pokes (per-case pokes win), exactly as
oy/ram_gate.py does for fn_diff_test. Then calls its main().

Usage: ram_oa_gate.py <addr> <size> <src-rel> <build> <sym> <cave>
Env: AE2RUN_BIN = production Blood daemon pin; NY recipe env
passed through by the caller (same env as p1g/run_gates.py).
"""
import sys
from pathlib import Path

OY = Path.home() / "workspace/airreps/oy-wt/decomp/cwork/oy"
TOOLS = Path.home() / "workspace/airreps/oz-wt/decomp/cwork/tools"
sys.path.insert(0, str(OY))
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(Path.home() / "workspace/airreps/oz-wt/decomp/tools"))

import ram_model  # noqa: E402
import oa_gate_driver as og  # noqa: E402

OVERLAY = ram_model.build_overlay()


def _merge(pokes):
    p = dict(OVERLAY)
    if pokes:
        p.update(pokes)
    return p


for mod in (og.gi_formed, og.ft):
    _orig = mod.run_case

    def _wrap(orig, cand, addr, regs, image, pokes, case, cap=40000,
              call_model=None, _o=_orig):
        return _o(orig, cand, addr, regs, image, _merge(pokes), case,
                  cap=cap, call_model=call_model)

    mod.run_case = _wrap

if __name__ == "__main__":
    og.main()
