#!/usr/bin/env python3
"""ht_trace — Task HT: instruction-level first-divergence
trace for 0x081ca518 (the FP-cluster entry-state specimen),
in its HQ configuration (hm_run: GU/HB + HA_EXT with the
ha_produce table; the configuration RESULTS-HQ used).

Self-declaring gate harness (AE2RUN_GROUND_TRUTH=1):
Python here captures traces only; it never adjudicates.

Method = he_trace's: spy on ae2_probe._run_vma while the
record is adjudicated, capture the exact (code, kwargs)
of the first failing case on both sides, re-run through
the REAL _run_vma with a TracedUc recording the register
file before every in-span instruction plus the write
stream. Analysis: HE's write-stream/exit-reg analysis,
plus a targeted section for this record: whether the
original executes the in-span helper at 0x081ca6f4, and
the r4/r5 values around the bl at 0x081ca534.

Usage: ht_trace.py
Output: decomp/cwork/ht-trace-0x081ca518.json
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
import ha_produce  # noqa: E402
import ae2_probe as ae2  # noqa: E402
import unicorn  # noqa: E402
from unicorn import Uc, UC_HOOK_CODE, UC_HOOK_MEM_WRITE  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,  # noqa: E402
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
ft.HA_EXT = True

ADDR = int(sys.argv[1], 16) if len(sys.argv) > 1 \
    else 0x081CA518
KEY = f"0x{ADDR:08x}"
POPF = sys.argv[2] if len(sys.argv) > 2 \
    else "population-hq.json"
POP = {r["address"]: r for r in json.loads(
    (HERE.parent / POPF).read_text())["functions"]}
IMG = ft.IMAGE.read_bytes()

# ---------------- capture spies ----------------
VMA_CALLS = []
_real_run_vma = ft.ae2._run_vma


def vma_spy(code, addr, regs_in, scratch_in, case, **kw):
    VMA_CALLS.append({"code": code, "addr": addr,
                      "regs_in": regs_in, "scratch_in": scratch_in,
                      "case": case, "kw": kw})
    return _real_run_vma(code, addr, regs_in, scratch_in,
                         case, **kw)


ft.ae2._run_vma = vma_spy
ae2._run_vma = vma_spy

CAP = {}
_orig_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    start = len(VMA_CALLS)
    st, det = _orig_run_case(orig, cand, addr, regs, image,
                             pokes, case, cap=cap,
                             call_model=call_model)
    if st in ("fail", "nonreturn") and "case" not in CAP:
        pair = {}
        for call in VMA_CALLS[start:]:
            if call["code"] == orig:
                pair["orig"] = call
            elif call["code"] == cand:
                pair["cand"] = call
        if "orig" in pair and "cand" in pair:
            CAP.update(pair=pair, detail=det, status=st,
                       case=case)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy

# ---------------- traced re-run ----------------
REG_IDS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
           UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
           UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
           UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
           UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR]
REGNAMES = ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
            "r8", "r9", "r10", "r11", "r12", "sp", "lr"]
TRACE = {"on": False, "lo": 0, "hi": 0, "steps": [],
         "writes": []}


def _whoook(uc, access, address, size_, value, _):
    TRACE["writes"].append([len(TRACE["steps"]) - 1, address,
                             size_, value])


_RealUc = unicorn.Uc


def TracedUc(*a, **kw):
    uc = _RealUc(*a, **kw)
    orig_hook_add = uc.hook_add

    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE and TRACE["on"]:
            def wrapped(u, address, size_, user, _cb=cb):
                if TRACE["lo"] <= address < TRACE["hi"]:
                    TRACE["steps"].append(
                        [address] +
                        [u.reg_read(r) for r in REG_IDS] +
                        [u.reg_read(UC_ARM_REG_APSR)])
                return _cb(u, address, size_, user)
            return orig_hook_add(htype, wrapped, *ha, **hkw)
        return orig_hook_add(htype, cb, *ha, **hkw)

    uc.hook_add = hook_add
    orig_emu_start = uc.emu_start

    def emu_start(*ea, **ekw):
        if TRACE["on"]:
            orig_hook_add(UC_HOOK_MEM_WRITE, _whoook)
        return orig_emu_start(*ea, **ekw)

    uc.emu_start = emu_start
    return uc


def run_traced(call):
    TRACE["on"] = True
    TRACE["lo"] = call["addr"]
    TRACE["hi"] = call["addr"] + len(call["code"])
    TRACE["steps"] = []
    TRACE["writes"] = []
    unicorn.Uc = TracedUc
    try:
        snap, err, _fault = _real_run_vma(
            call["code"], call["addr"], call["regs_in"],
            call["scratch_in"], call["case"], **call["kw"])
    finally:
        unicorn.Uc = _RealUc
        TRACE["on"] = False
    if snap is None:
        status = err or "error"
        exit_regs = None
        exit_sp = None
    else:
        status = "returned"
        exit_regs = list(snap[0])
        exit_sp = snap[1]
    return {"status": status, "exit_regs": exit_regs,
            "exit_sp": exit_sp, "steps": TRACE["steps"],
            "writes": TRACE["writes"],
            "mem": snap[2] if snap else None}


# ---------------- analysis ----------------
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

_md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
_md.detail = True


def disasm(code, pc, base):
    off = pc - base
    if off < 0 or off >= len(code):
        return f"<outside code at 0x{pc:08x}>"
    for ins in _md.disasm(code[off:off + 4], pc):
        return f"{ins.mnemonic} {ins.op_str}"
    return f"<undecodable at 0x{pc:08x}>"


def step_info(steps, code, base, i):
    if i is None or i < 0 or i >= len(steps):
        return None
    pc = steps[i][0]
    return {"step": i, "pc": f"0x{pc:08x}",
            "insn": disasm(code, pc, base),
            "regs": {REGNAMES[j]: f"0x{steps[i][1 + j]:08x}"
                     for j in range(15)},
            "apsr": f"0x{steps[i][16]:08x}"}


def main():
    rec = POP[KEY]
    size = rec["size"]
    table, _paths, _ex = ha_produce.analyse(ADDR, size, IMG)
    ft.HA_ENTRY = table
    res = gi_formed.adjudicate_sized(KEY, rec["prior"], IMG,
                                     fwr.MD, size)
    out = {"address": KEY,
           "adjudication_fail_detail": res["fail_detail"],
           "comparable": res["comparable"],
           "blocks": f"{res['blocks_covered']}/"
                     f"{res['blocks_total']}"}
    if "pair" not in CAP:
        out["trace_error"] = "no failing case captured"
        (HERE.parent / f"ht-trace-{KEY}.json").write_text(
            json.dumps(out, indent=1))
        print(json.dumps(out, indent=1), flush=True)
        return
    out["case"] = CAP["case"]
    out["capture_detail"] = CAP["detail"]
    out["capture_status"] = CAP["status"]
    o = run_traced(CAP["pair"]["orig"])
    c = run_traced(CAP["pair"]["cand"])
    out["orig_status"] = o["status"]
    out["cand_status"] = c["status"]
    out["orig_steps"] = len(o["steps"])
    out["cand_steps"] = len(c["steps"])
    if o["exit_regs"] and c["exit_regs"]:
        out["orig_exit_regs"] = [f"0x{v:08x}"
                                 for v in o["exit_regs"]]
        out["cand_exit_regs"] = [f"0x{v:08x}"
                                 for v in c["exit_regs"]]
        out["exit_diff"] = {
            REGNAMES[j]: [f"0x{o['exit_regs'][j]:08x}",
                          f"0x{c['exit_regs'][j]:08x}"]
            for j in range(min(15, len(o["exit_regs"]),
                               len(c["exit_regs"])))
            if o["exit_regs"][j] != c["exit_regs"][j]}
    # Targeted: the original side's excursions outside
    # its blob [addr, addr+len) — for a518 the in-span
    # helper steps; for a76c the below-blob shared tails.
    ocode = CAP["pair"]["orig"]["code"]
    obase = CAP["pair"]["orig"]["addr"]
    ohi = obase + len(ocode)
    below = [i for i, s in enumerate(o["steps"])
             if not (obase <= s[0] < ohi)]
    out["orig_outside_steps"] = len(below)
    out["orig_outside_pcs"] = sorted(
        {f"0x{o['steps'][i][0]:08x}" for i in below})
    around = []
    for i in below[:1]:
        for k in range(max(0, i - 4),
                       min(len(o["steps"]), i + 6)):
            around.append(step_info(o["steps"], ocode, obase, k))
    out["orig_around_first_outside"] = around
    # First non-stack write-stream divergence (HE's method).
    ow = [w for w in o["writes"]
          if not (ae2.VMA_STACK <= w[1]
                  < ae2.VMA_STACK + 0x10000)]
    cw = [w for w in c["writes"]
          if not (ae2.VMA_STACK <= w[1]
                  < ae2.VMA_STACK + 0x10000)]
    out["orig_writes"] = len(ow)
    out["cand_writes"] = len(cw)
    div = None
    for i in range(min(len(ow), len(cw))):
        if ow[i][1:] != cw[i][1:]:
            div = i
            break
    if div is None and len(ow) != len(cw):
        div = min(len(ow), len(cw))
    out["write_divergence_index"] = div
    full = dict(out)
    full["orig_steps_full"] = o["steps"]
    full["cand_steps_full"] = c["steps"]
    full["orig_writes_full"] = o["writes"]
    full["cand_writes_full"] = c["writes"]
    (HERE.parent / f"ht-trace-{KEY}.json").write_text(
        json.dumps(full))
    print(json.dumps(out, indent=1), flush=True)


if __name__ == "__main__":
    main()
