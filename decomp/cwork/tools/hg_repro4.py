#!/usr/bin/env python3
"""hg_repro4 — Task HG: head-to-head for a prior-mode
record (HE-regenerated candidate). Captures run_case
inputs during a Python-backend adjudication, replays
them on the daemon, diffs per-case, and dumps per-side
Python outcomes for the first daemon-failing case.
Gate harness: ground-truth evidence only.

Usage: hg_repro4.py 0xADDR SOURCE BUILD SIZE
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
PRIOR = {"probe_source": sys.argv[2],
         "probe_semantic_build": sys.argv[3]}
SIZE = int(sys.argv[4], 0)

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
res = gi_formed.adjudicate_sized(ADDR, PRIOR, IMG, fwr.MD, SIZE)
print(f"python adjudication: comparable={res['comparable']} "
      f"fail={res['fail_detail']} blocks="
      f"{res['blocks_covered']}/{res['blocks_total']}")
print(f"captured {len(CAPTURED)} run_case calls")

os.environ["AE2RUN_CHAIN"] = "1"
first_fail = None
ndiff = 0
for case in sorted(CAPTURED, key=lambda c: str(c)):
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[case]
    dst, ddet = _real_run_case(orig, cand, addr, regs, image, pokes,
                               case, cap=cap, call_model=call_model)
    if (dst, ddet) != (pst, pdet):
        ndiff += 1
        if first_fail is None:
            first_fail = case
        print(f"case {case}: python=({pst},{pdet!r}) "
              f"daemon=({dst},{ddet!r})")
print(f"{ndiff} disagreeing cases")

if first_fail is not None:
    (orig, cand, addr, regs, image, pokes, cap, call_model,
     pst, pdet) = CAPTURED[first_fail]
    print(f"--- first failing case {first_fail} "
          f"regs_in={[hex(r) for r in regs]}")
    kw = {"cap": cap, "pokes": pokes or None}
    if call_model:
        kw["call_model"] = call_model
    if ft.ENTRY_APSR is not None:
        kw["entry_apsr"] = ft.ENTRY_APSR
    callees = ft._callees_for(orig, addr)
    if callees:
        kw["callees"] = callees
    import gen_band
    if addr in ft.ENTRY_LR_RECORDS:
        kw["entry_regs_addr"] = gen_band.ENTRY_REGS_ADDR
        print(f"entry_regs_addr={gen_band.ENTRY_REGS_ADDR:#x}")
    for name, code in (("orig", orig), ("cand", cand)):
        out, err, _ = ft.ae2._run_vma(code, addr, regs, image,
                                      first_fail
                                      if isinstance(first_fail, int)
                                      else 0, **kw)
        if out is None:
            print(f"  python {name}: ERROR {err}")
        else:
            sw = out[2].get("scratch", b"")
            nz = sum(1 for b in sw if b)
            print(f"  python {name}: r0={out[0][0]:#010x} "
                  f"regs={[hex(v) for v in out[0]]} "
                  f"scratch_nonzero={nz}")
