#!/usr/bin/env python3
"""hg_caseflip — Task HG: does the Python reference's
orig for TARGET, run with PRE's case environment (seeded
fills / demand pages), reproduce the daemon's wild exit
state? If yes, the pooled daemon served the previous
case's seeded environment to the orig run.
Gate harness: ground-truth evidence only.
Usage: hg_caseflip.py 0xADDR PRE TARGET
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
PRE, TARGET = int(sys.argv[2], 0), int(sys.argv[3], 0)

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
    if case not in CAPTURED:
        CAPTURED[case] = (orig, cand, addr, list(regs), image,
                          pokes, cap, call_model)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy
gi_formed.adjudicate_sized(ADDR, rec["prior"], IMG, fwr.MD,
                           rec["size"])

(orig, cand, addr, regs, image, pokes, cap, call_model) = \
    CAPTURED[TARGET]
kw = {"cap": cap, "pokes": pokes or None}
if call_model:
    kw["call_model"] = call_model
if ft.ENTRY_APSR is not None:
    kw["entry_apsr"] = ft.ENTRY_APSR
callees = ft._callees_for(orig, addr)
if callees:
    kw["callees"] = callees
for name, code in (("orig", orig), ("cand", cand)):
    for env_case in (TARGET, PRE):
        out, err, _ = ft.ae2._run_vma(code, addr, regs, image,
                                      env_case, **kw)
        if out is None:
            print(f"python {name} env-case {env_case}: ERROR {err}")
        else:
            print(f"python {name} env-case {env_case}: "
                  f"r0={out[0][0]:#010x} r1={out[0][1]:#010x} "
                  f"r2={out[0][2]:#010x}")
