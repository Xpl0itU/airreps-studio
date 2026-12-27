#!/usr/bin/env python3
"""hl_exp1 — Task HL experiment 1: standalone helper
differential for 0x081ca76c's second case.

Self-declaring gate harness (AE2RUN_GROUND_TRUTH=1):
Python captures traces only; adjudication verdicts, if
any, come from the daemon chain.

Re-captures the record's failing formed pair in the GU
configuration (as he_trace did), selects the pair whose
original exit r0 is 0xff4bf712 (the packing divergence),
then re-runs BOTH sides standalone with instruction
tracing and aligns the bit-serial division loop
iteration by iteration: working set (r0..r6, ip) at
every visit to each side's loop head, then the first
iteration whose working set differs, with the
per-instruction register-write alignment inside the
block that produced it.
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
import unicorn  # noqa: E402
from unicorn import Uc, UC_HOOK_CODE  # noqa: E402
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

ADDR = 0x081CA76C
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

rec = POP["0x081ca76c"]
res = gi_formed.adjudicate_sized("0x081ca76c", rec["prior"],
                                 IMG, fwr.MD, rec["size"])
print("adjudication fail_detail:", res["fail_detail"],
      "comparable:", res["comparable"], flush=True)

# pair up orig/cand calls by order; find the pair whose
# orig exit r0 == 0xff4bf712
pairs = []
cur = {}
for call in VMA_CALLS:
    side = None
    if call["snap"] is not None:
        pass
    pairs.append(call)
target = None
for i in range(len(VMA_CALLS) - 1):
    a, b = VMA_CALLS[i], VMA_CALLS[i + 1]
    if a["snap"] and b["snap"] and len(a["code"]) == 348 \
            and len(b["code"]) != 348:
        if a["snap"][0][0] == 0xFF4BF712:
            target = (a, b)
            break
if target is None:
    # fall back: any orig call with that exit
    for i, c in enumerate(VMA_CALLS):
        if c["snap"] and len(c["code"]) == 348 and \
                c["snap"][0][0] == 0xFF4BF712:
            target = (c, VMA_CALLS[i + 1])
            break
assert target, "target pair not found"
orig_call, cand_call = target
print("orig entry regs:", [hex(x) for x in orig_call["regs_in"]])
print("cand entry regs:", [hex(x) for x in cand_call["regs_in"]])
print("orig exit:", [hex(x) for x in orig_call["snap"][0]])
print("cand exit:", [hex(x) for x in cand_call["snap"][0]])
print("case:", orig_call["case"], "kw:", orig_call["kw"])

REG_IDS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
           UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
           UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
           UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR]
TRACE = {"steps": []}
_RealUc = unicorn.Uc


def TracedUc(*a, **kw):
    uc = _RealUc(*a, **kw)
    orig_hook_add = uc.hook_add

    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE:
            def wrapped(u, address, size_, user, _cb=cb):
                TRACE["steps"].append(
                    [address] +
                    [u.reg_read(r) for r in REG_IDS] +
                    [u.reg_read(UC_ARM_REG_APSR)])
                return _cb(u, address, size_, user)
            return orig_hook_add(htype, wrapped, *ha, **hkw)
        return orig_hook_add(htype, cb, *ha, **hkw)

    uc.hook_add = hook_add
    return uc


def run_traced(call):
    TRACE["steps"] = []
    unicorn.Uc = TracedUc
    try:
        snap, err, _f = _real_run_vma(
            call["code"], call["addr"], call["regs_in"],
            call["scratch_in"], call["case"], **call["kw"])
    finally:
        unicorn.Uc = _RealUc
    return snap, err, TRACE["steps"]


o_snap, o_err, o_steps = run_traced(orig_call)
c_snap, c_err, c_steps = run_traced(cand_call)
print("traced orig exit:", [hex(x) for x in o_snap[0]],
      "steps", len(o_steps))
print("traced cand exit:", [hex(x) for x in c_snap[0]],
      "steps", len(c_steps))

out = {"entry_regs": [hex(x) for x in orig_call["regs_in"]],
       "case": orig_call["case"],
       "orig_exit": [hex(x) for x in o_snap[0]],
       "cand_exit": [hex(x) for x in c_snap[0]],
       "orig_steps": o_steps, "cand_steps": c_steps,
       "cand_code": cand_call["code"].hex(),
       "orig_code": orig_call["code"].hex()}
(HERE.parent / "hl-exp1-trace.json").write_text(json.dumps(out))
print("wrote hl-exp1-trace.json")
