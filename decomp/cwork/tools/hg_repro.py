#!/usr/bin/env python3
"""hg_repro — Task HG item 1 reproduction: head-to-head
(daemon pair job vs Python reference) on one record's
formed cases, GU configuration. Self-declaring gate
harness: AE2RUN_GROUND_TRUTH=1 — the Python runs are
ground-truth evidence only, never adjudications.

Usage: hg_repro.py 0xADDR [case ...]
Captures every run_case call's inputs during a Python-
backend adjudication, then replays the same inputs
through the daemon backend in-process and diffs the
per-case (status, detail). With explicit case ids, also
dumps the per-side Python _run_vma outcome (fault text /
exit r0) for those cases.
"""
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"

import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402

ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False

IMG = ft.IMAGE.read_bytes()
ADDR = sys.argv[1]
WANT = [int(x, 0) for x in sys.argv[2:]]

pop = {}
for r in json.loads((HERE.parent / "population-gx-formed.json")
                    .read_text())["functions"]:
    pop[r["address"]] = r
rec = pop[ADDR]

CAPTURED = {}
_real_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    st, det = _real_run_case(orig, cand, addr, regs, image, pokes,
                             case, cap=cap, call_model=call_model)
    CAPTURED.setdefault(case, (orig, cand, addr, list(regs), image,
                               pokes, cap, call_model, st, det))
    return st, det


ft.run_case = spy
gi_formed.run_case = spy

res = gi_formed.adjudicate_sized(ADDR, rec["prior"], IMG, fwr.MD,
                                 rec["size"])
print(f"python adjudication: comparable={res['comparable']} "
      f"fail={res['fail_detail']} blocks="
      f"{res['blocks_covered']}/{res['blocks_total']}")
print(f"captured {len(CAPTURED)} run_case calls")

os.environ["AE2RUN_CHAIN"] = "1"
diffs = []
for case in sorted(CAPTURED):
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[case]
    dst, ddet = _real_run_case(orig, cand, addr, regs, image, pokes,
                               case, cap=cap, call_model=call_model)
    if (dst, ddet) != (pst, pdet):
        diffs.append((case, pst, pdet, dst, ddet))
        print(f"case {case}: python=({pst},{pdet!r}) "
              f"daemon=({dst},{ddet!r})")
print(f"{len(diffs)} disagreeing cases")

for case in WANT:
    if case not in CAPTURED:
        print(f"case {case}: not captured")
        continue
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[case]
    print(f"--- case {case} regs_in={[hex(r) for r in regs]}")
    kw = {"cap": cap, "pokes": pokes or None}
    if call_model:
        kw["call_model"] = call_model
    if ft.ENTRY_APSR is not None:
        kw["entry_apsr"] = ft.ENTRY_APSR
    callees = ft._callees_for(orig, addr)
    if callees:
        kw["callees"] = callees
    for name, code in (("orig", orig), ("cand", cand)):
        out, err, _ = ft.ae2._run_vma(code, addr, regs, image, case,
                                      **kw)
        if out is None:
            print(f"  python {name}: ERROR {err}")
        else:
            print(f"  python {name}: r0={out[0][0]:#010x} "
                  f"sp={out[1]:#010x} regs="
                  f"{[hex(v) for v in out[0]]}")
