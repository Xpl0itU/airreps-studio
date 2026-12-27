#!/usr/bin/env python3
"""hl_exp3 — Task HL experiment 3: loop-bound provenance
for 0x08301ef8.

Self-declaring gate harness (AE2RUN_GROUND_TRUTH=1):
Python captures traces only; verdicts come from the
daemon chain (hl_readjudicate).

Re-captures the all-zero case pair in the GU
configuration, then re-runs the candidate at the
adjudication cap (300000) with a PC histogram to find
the loop it never exits, and the original at the same
inputs for its step count. At the candidate's loop
head, records the bound/counter registers per
iteration; then traces where the bound value was
loaded from (last writer slice in the candidate) and
what the original read at the corresponding point.
"""
import json
import os
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"

import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402
import unicorn  # noqa: E402
from unicorn import UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                               UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_R4, UC_ARM_REG_R5,
                               UC_ARM_REG_R6, UC_ARM_REG_R7,
                               UC_ARM_REG_R8, UC_ARM_REG_R9,
                               UC_ARM_REG_R10, UC_ARM_REG_R11,
                               UC_ARM_REG_R12, UC_ARM_REG_SP,
                               UC_ARM_REG_LR, UC_ARM_REG_APSR)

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

POP = {r["address"]: r for r in json.loads(
    (HERE.parent / "population-gx-formed.json")
    .read_text())["functions"]}
IMG = ft.IMAGE.read_bytes()

VMA_CALLS = []
_real_run_vma = ft.ae2._run_vma


def vma_spy(code, addr, regs_in, scratch_in, case, **kw):
    out = _real_run_vma(code, addr, regs_in, scratch_in,
                        case, **kw)
    VMA_CALLS.append({"code": code, "addr": addr,
                      "regs_in": list(regs_in),
                      "scratch_in": scratch_in, "case": case,
                      "kw": kw, "snap": out[0], "err": out[1]})
    return out


ft.ae2._run_vma = vma_spy

rec = POP["0x08301ef8"]
res = gi_formed.adjudicate_sized("0x08301ef8", rec["prior"],
                                 IMG, fwr.MD, rec["size"])
print("adjudication fail_detail:", res["fail_detail"],
      flush=True)

# first pair = all-zero case (case index 1000 in HE)
orig_call = cand_call = None
for i, c in enumerate(VMA_CALLS):
    if len(c["code"]) == 2250 and c["case"] == 1000:
        orig_call = c
        cand_call = VMA_CALLS[i + 1]
        break
assert orig_call is not None
print("orig entry regs:", [hex(x) for x in orig_call["regs_in"]])
print("orig snap:", None if not orig_call["snap"] else
      [hex(x) for x in orig_call["snap"][0]])
print("cand err:", cand_call["err"], "kw:", cand_call["kw"])

REG_IDS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
           UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
           UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
           UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR]
STEPS = []
_RealUc = unicorn.Uc


def TracedUc(*a, **kw):
    uc = _RealUc(*a, **kw)
    orig_hook_add = uc.hook_add

    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE:
            def wrapped(u, address, size_, user, _cb=cb):
                STEPS.append(
                    [address] +
                    [u.reg_read(r) for r in REG_IDS] +
                    [u.reg_read(UC_ARM_REG_APSR)])
                return _cb(u, address, size_, user)
            return orig_hook_add(htype, wrapped, *ha, **hkw)
        return orig_hook_add(htype, cb, *ha, **hkw)

    uc.hook_add = hook_add
    return uc


def run_traced(call, cap):
    STEPS.clear()
    kw = dict(call["kw"])
    kw["cap"] = cap
    unicorn.Uc = TracedUc
    try:
        snap, err, _f = _real_run_vma(
            call["code"], call["addr"], call["regs_in"],
            call["scratch_in"], call["case"], **kw)
    finally:
        unicorn.Uc = _RealUc
    return snap, err, list(STEPS)


o_snap, o_err, o_steps = run_traced(orig_call, 300000)
print("orig traced: err", o_err, "steps", len(o_steps),
      flush=True)
c_snap, c_err, c_steps = run_traced(cand_call, 300000)
print("cand traced: err", c_err, "snap", c_snap is not None,
      "steps", len(c_steps), flush=True)

hist = Counter(s[0] for s in c_steps)
print("cand top PCs:", [(hex(k), v) for k, v in
                         hist.most_common(12)])
tail = Counter(s[0] for s in c_steps[-20000:])
print("cand tail-20k PCs:", [(hex(k), v) for k, v in
                             tail.most_common(12)])
out = {"entry_regs": [hex(x) for x in orig_call["regs_in"]],
       "orig_steps": len(o_steps), "cand_steps": len(c_steps),
       "cand_err": c_err,
       "cand_hist": {hex(k): v for k, v in hist.most_common(40)},
       "cand_tail_hist": {hex(k): v for k, v in
                          tail.most_common(40)},
       "cand_steps_full": c_steps,
       "orig_steps_full": o_steps,
       "cand_code": cand_call["code"].hex()}
(HERE.parent / "hl-exp3-trace.json").write_text(json.dumps(out))
print("wrote hl-exp3-trace.json")
