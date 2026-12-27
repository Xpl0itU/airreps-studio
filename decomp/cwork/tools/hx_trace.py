#!/usr/bin/env python3
"""hx_trace — Task HX: evidence trace for the hx-uf-*
directed cases of 0x081ca76c (the 0x081ca8c8 arm).

The daemon adjudication reports the three cases as
"skip fault: Invalid instruction (UC_ERR_INSN_INVALID)"
— the ORIGINAL side faults. This harness captures the
exact (code, kwargs) the chain builds for the named
case on both sides and re-runs the original through
the REAL ae2._run_vma with a code hook recording every
executed PC, so the fault site and the path into it
are observed, not guessed.

Self-declaring gate harness (AE2RUN_GROUND_TRUTH=1):
Python here captures traces only; it never adjudicates.

Usage: hx_trace.py [case-name]
Output: decomp/cwork/hx-trace-<case>.json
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
from unicorn import Uc, UC_HOOK_CODE  # noqa: E402
from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,  # noqa: E402
                               UC_ARM_REG_R2, UC_ARM_REG_R3,
                               UC_ARM_REG_R4, UC_ARM_REG_R5,
                               UC_ARM_REG_R6, UC_ARM_REG_R12,
                               UC_ARM_REG_SP, UC_ARM_REG_LR,
                               UC_ARM_REG_PC)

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

ADDR = 0x081CA76C
KEY = f"0x{ADDR:08x}"
CASE_WANT = sys.argv[1] if len(sys.argv) > 1 else "hx-uf-min"
POP = {r["address"]: r for r in json.loads(
    (HERE.parent / "population-ht.json").read_text())["functions"]}
IMG = ft.IMAGE.read_bytes()
MD = fwr.MD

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


TARGETS = {
    "hx-uf-min": (0x00000000, 0x00100000, 0x00000000,
                  0x7FE00000),
    "hx-uf-edge": (0x00000000, 0x3FF00000, 0x00000000,
                   0x7FE00000),
    "hx-uf-deep": (0x00000000, 0x01700000, 0x00000000,
                   0x7E700000),
}


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    start = len(VMA_CALLS)
    st, det = _orig_run_case(orig, cand, addr, regs, image,
                             pokes, case, cap=cap,
                             call_model=call_model)
    if tuple(regs[0:4]) == TARGETS[CASE_WANT] and \
            "pair" not in CAP:
        pair = {}
        for call in VMA_CALLS[start:]:
            if call["code"] == orig:
                pair["orig"] = call
            elif call["code"] == cand:
                pair["cand"] = call
        if "orig" in pair:
            CAP.update(pair=pair, detail=det, status=st,
                       case=case)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy

REG_IDS = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
           UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
           UC_ARM_REG_R6, UC_ARM_REG_R12, UC_ARM_REG_SP,
           UC_ARM_REG_LR, UC_ARM_REG_PC]
REGNAMES = ["r0", "r1", "r2", "r3", "r4", "r5", "r6",
            "r12", "sp", "lr", "pc"]
PCS = []

_RealUc = unicorn.Uc


def TracedUc(*a, **kw):
    uc = _RealUc(*a, **kw)
    orig_hook_add = uc.hook_add

    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE:
            def wrapped(u, address, size_, user, _cb=cb):
                PCS.append([address] +
                           [u.reg_read(r) for r in REG_IDS])
                return _cb(u, address, size_, user)
            return orig_hook_add(htype, wrapped, *ha, **hkw)
        return orig_hook_add(htype, cb, *ha, **hkw)

    uc.hook_add = hook_add
    return uc


def main():
    row = POP[KEY]
    prior = row["prior"]
    table, paths, _ex = ha_produce.analyse(ADDR, 464, IMG)
    ft.HA_ENTRY = table
    res = gi_formed.adjudicate_sized(KEY, prior, IMG, MD,
                                     row["size"])
    print("chain result (ground-truth mode): comparable",
          res["comparable"],
          f"blocks {res['blocks_covered']}/{res['blocks_total']}",
          "fail:", res["fail_detail"])
    if "pair" not in CAP:
        print("case not captured:", CASE_WANT)
        return 1
    call = CAP["pair"]["orig"]
    print("captured orig call: addr", hex(call["addr"]),
          "len", len(call["code"]), "kw",
          {k: (hex(v) if isinstance(v, int) else v)
           for k, v in call["kw"].items()})
    PCS.clear()
    unicorn.Uc = TracedUc
    try:
        snap, err, fault = _real_run_vma(
            call["code"], call["addr"], call["regs_in"],
            call["scratch_in"], call["case"], **call["kw"])
    finally:
        unicorn.Uc = _RealUc
    print("re-run: err =", err, "fault =", fault)
    print("steps executed:", len(PCS))
    out = {
        "case": CASE_WANT,
        "chain_status": CAP["status"],
        "chain_detail": CAP["detail"],
        "orig_addr": call["addr"],
        "orig_len": len(call["code"]),
        "orig_kw": {k: v for k, v in call["kw"].items()
                    if isinstance(v, (int, str, bool))},
        "err": str(err), "fault": fault,
        "steps_total": len(PCS),
        "tail_pcs": [hex(s[0]) for s in PCS[-48:]],
        "tail_regs": [
            {n: hex(v) for n, v in zip(REGNAMES, s[1:])}
            for s in PCS[-8:]],
        "visited_a8c8": any(s[0] == 0x081CA8C8 for s in PCS),
        "visited_a8b0": any(s[0] == 0x081CA8B0 for s in PCS),
    }
    p = HERE.parent / f"hx-trace-{CASE_WANT}.json"
    p.write_text(json.dumps(out, indent=1))
    print("visited 0x081ca8b0:", out["visited_a8b0"],
          " 0x081ca8c8:", out["visited_a8c8"])
    print("last PCs:", out["tail_pcs"][-8:])
    print("wrote", p)
    return 0


if __name__ == "__main__":
    sys.exit(main())
