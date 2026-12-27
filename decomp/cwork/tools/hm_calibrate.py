#!/usr/bin/env python3
"""hm_calibrate — Task HM item 2 frame-base calibration.

Static, per candidate blob (no execution): the
render's incoming-stack slots sit in the compiled
candidate at sp_final + K + FRAME_PAD + eoff, where
sp_final = entry_sp - P (P = the prologue's total sp
drop: push bytes + sub sp immediates before the
first call) and K = the _frame base's offset from
sp_final (the render opens by zeroing _frame; the
zero loop's / memset's base computation from sp
gives K). The ('S',…) pokes are addressed from the
entry sp, so the alignment shift is

    D = P - K - FRAME_PAD

(the pair job raises the candidate's entry sp by D;
specimen check, 0x0824f230: push 20 + subw 0x804 ->
P = 0x818, K = 0 -> D = 1048, and its [entry-0x20]
slot at sp_final + 0x3e0 then coincides with the
poke at entry-0x20 exactly).

Candidates whose prologue shape is not recognised
return 0 (unshifted — the pre-HM behaviour).

Usage: hm_calibrate.py <population.json> <out.json>
Output: {addr: D}, checkpointed.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG, ARM_OP_IMM, \
    ARM_OP_MEM  # noqa: E402
import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402
import gen_band  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True


def build_cand(addr, size, prior):
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    return ft.compile_candidate(cfg, src, opt, symbol,
                                addr, size,
                                f"hm_{symbol}_{cname}")


def calibrate(cand, addr):
    insns = list(MD.disasm(cand, addr))
    if not insns:
        return 0
    P = 0
    zero_regs = set()
    K = None
    for ins in insns:
        mn = gen_band.base_mnemonic(ins)
        ops = ins.operands
        if mn == "push":
            P += 4 * len([o for o in ops
                          if o.type == ARM_OP_REG])
            continue
        if mn in ("sub", "subs", "subw") and ops and \
                ops[0].type == ARM_OP_REG and \
                ins.reg_name(ops[0].reg) == "sp":
            imm = None
            if len(ops) >= 3 and \
                    ops[2].type == ARM_OP_IMM:
                imm = ops[2].imm
            elif len(ops) >= 2 and \
                    ops[1].type == ARM_OP_IMM:
                imm = ops[1].imm
            if imm is not None:
                P += imm
                continue
        if mn in ("mov", "movs", "movw") and ops and \
                ops[0].type == ARM_OP_REG and \
                len(ops) >= 2 and \
                ops[1].type == ARM_OP_IMM and \
                ops[1].imm == 0:
            zero_regs.add(ins.reg_name(ops[0].reg))
            continue
        if mn in ("bl", "blx"):
            break
        if mn in ("add", "adds", "addw") and ops and \
                len(ops) >= 3 and \
                ops[0].type == ARM_OP_REG and \
                ops[1].type == ARM_OP_REG and \
                ins.reg_name(ops[1].reg) == "sp":
            # first sp-based address computation after
            # the frame allocation: the _frame base
            if ops[2].type == ARM_OP_IMM:
                K = ops[2].imm
            elif ops[2].type == ARM_OP_REG and \
                    ins.reg_name(ops[2].reg) in zero_regs:
                K = 0
            break
        if mn == "mov" and ops and len(ops) >= 2 and \
                ops[0].type == ARM_OP_REG and \
                ops[1].type == ARM_OP_REG and \
                ins.reg_name(ops[1].reg) == "sp":
            K = 0
            break
    if K is None or P == 0:
        return 0
    d = P - K - gen_band.FRAME_PAD
    return d if 0 < d < 4096 else 0


def main():
    pop = json.loads(Path(sys.argv[1]).read_text())
    rows = pop.get("functions") if isinstance(pop, dict) \
        else pop
    if rows is None:
        rows = list(pop.values())
    out = {}
    if Path(sys.argv[2]).exists():
        out = json.loads(Path(sys.argv[2]).read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    for row in rows:
        addr_s = row["address"]
        if addr_s in out:
            continue
        addr = int(addr_s, 16)
        prior = row.get("prior") or row
        size = led[addr_s]["size"]
        sc = prior.get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        try:
            cand = build_cand(addr, size, prior)
            out[addr_s] = calibrate(cand, addr)
        except Exception as e:
            print(addr_s, "ERROR", type(e).__name__, e,
                  flush=True)
            out[addr_s] = 0
        print(addr_s, "D =", out[addr_s], flush=True)
        Path(sys.argv[2]).write_text(
            json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
