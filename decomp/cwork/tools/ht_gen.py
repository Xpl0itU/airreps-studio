#!/usr/bin/env python3
"""ht_gen — Task HT folded-candidate generation.

Generates sim-backend candidates for the FP-cluster
internal-helper records with gen_band's fold mechanism
(declared per record below; the generator default is
no fold, so nothing else changes).

Fold soundness gates (checked here, per record; a
refusal is recorded, never worked around):
  A. the fold target's entry block is a fold block
     (the target was not already in the caller's own
     descent — no shared-entry ambiguity);
  B. the folded region contains no call instruction
     of any form (a nested call would overwrite the
     hardware lr the region's bx lr returns on, which
     the _fold_ret token does not model);
  C. the folded region pushes nothing (its pop exits
     must read the caller's frame at the caller's
     delta — a push of its own would shift the level);
  D. the folded region reads lr only as a bx target
     (the fold call render records the return in
     _fold_ret, not in the modelled lr_);
  E. no fold block's successors escape into a caller
     block from which a bx lr is reachable (a shared
     tail entered from the fold must not return via
     the plain `return r0` render — escape into pure
     exit blocks, pop {pc} and all, is sound);
  F. the folded Func's sp-delta fixed point succeeds
     (Sim construction raises on a mismatch) and the
     folded region's blocks all receive a delta.

Output: ht-gen/sim/*.c + population-ht.json.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS, CS_OP_REG  # noqa: E402
import gen_band  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

# addr: (unit_size, lo, fold targets, census span)
RECORDS = {
    "0x081ca518": (596, None, {0x081CA6F4}, 586),
    "0x081ca76c": (464, 0x081CA6B4, {0x081CA8DA}, 348),
}

HELPERS_HDR = None  # filled from a plain render if needed


def bx_lr_blocks(fn):
    out = set()
    for st, blk in fn.blocks.items():
        for i in blk:
            if i.mnemonic == "bx" and i.operands and \
                    i.operands[-1].type == CS_OP_REG and \
                    gen_band.reg_idx(i, i.operands[-1]) == 14:
                out.add(st)
    return out


def check_gates(fn, plain):
    """Returns a refusal string or None."""
    # A: fold targets decoded by the fold descent only.
    for t in sorted(fn.fold):
        if t not in fn.fold_insns:
            return (f"gate A: fold target 0x{t:08x} was "
                    f"already in the caller's own descent")
    fold_blks = [fn.blocks[st] for st in
                 sorted(fn.fold_blocks)]
    for blk in fold_blks:
        for i in blk:
            m = gen_band.base_mnemonic(i)
            # B: no calls inside the folded region.
            if m in ("bl", "blx"):
                return (f"gate B: call {i.mnemonic} at "
                        f"0x{i.address:08x} inside the "
                        f"folded region")
            # C: no pushes inside the folded region.
            if m == "push":
                return (f"gate C: push at 0x{i.address:08x} "
                        f"inside the folded region")
            # D: lr read only as a bx target.
            for o in i.operands:
                if o.type == CS_OP_REG and \
                        gen_band.reg_idx(i, o) == 14 and \
                        not (m == "bx" and o is i.operands[-1]):
                    if o.access == 1 or o.access == 3:
                        return (f"gate D: lr read at "
                                f"0x{i.address:08x} inside "
                                f"the folded region")
    # E: escapes from the fold region must not reach a
    # bx lr through caller blocks.
    danger = bx_lr_blocks(fn) - fn.fold_blocks
    if danger:
        # caller-region reachability from each escape
        # successor, over caller blocks only.
        succ = {st: fn.successors(blk)
                for st, blk in fn.blocks.items()}
        for st in sorted(fn.fold_blocks):
            for s in succ.get(st, []):
                if s in fn.fold_blocks:
                    continue
                seen = set()
                work = [s]
                while work:
                    b = work.pop()
                    if b in seen or b in fn.fold_blocks:
                        continue
                    seen.add(b)
                    if b in danger:
                        return (f"gate E: fold block "
                                f"0x{st:08x} escapes to "
                                f"caller block 0x{s:08x}, "
                                f"from which bx-lr block "
                                f"0x{b:08x} is reachable")
                    work.extend(succ.get(b, []))
    return None


def main():
    out_dir = CW / "ht-gen" / "sim"
    out_dir.mkdir(parents=True, exist_ok=True)
    pop = {"functions": []}
    report = {}
    for addr_s, (unit_size, lo, fold, census_span) in \
            RECORDS.items():
        addr = int(addr_s, 16)
        entry = {"address": addr_s, "size": census_span,
                 "unit_size": unit_size, "fold":
                 [f"0x{t:08x}" for t in sorted(fold)]}
        try:
            plain = gen_band.Func(addr, unit_size, MD,
                                  lo=lo)
            fn = gen_band.Func(addr, unit_size, MD, lo=lo,
                               fold=fold)
        except Exception as e:
            entry["refusal"] = f"descent: {type(e).__name__}: {e}"
            report[addr_s] = entry
            continue
        refusal = check_gates(fn, plain)
        if refusal:
            entry["refusal"] = refusal
            report[addr_s] = entry
            continue
        try:
            sim = gen_band.Sim(fn)
        except Exception as e:
            entry["refusal"] = (f"gate F (delta): "
                                f"{type(e).__name__}: {e}")
            report[addr_s] = entry
            continue
        missing = [f"0x{b:08x}" for b in sorted(fn.blocks)
                   if b not in sim.delta_in]
        if missing:
            entry["refusal"] = (f"gate F: blocks without a "
                                f"delta: {missing}")
            report[addr_s] = entry
            continue
        name = f"fn_{addr:08x}"
        body, helpers = sim.render(name)
        extdecls = "".join(
            f"uint32_t ext_{t:08x}(uint32_t, uint32_t, "
            f"uint32_t, uint32_t);\n"
            for t in sorted(fn.ext_calls))
        dis = "\n".join(
            f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
            for _, i in sorted(fn.insns.items()))
        src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {unit_size} bytes
 * (unit extent; census span {census_span}).
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) with the Task HT fold of the
 * internal helper(s) {', '.join(f'0x{t:08x}' for t in sorted(fold))}
 * rendered as internal blocks — the helper's contract
 * (results in callee-saved registers, exits through the
 * caller's frame) is not AAPCS and cannot be met by the
 * harness's callee abstraction. From the original:
{dis}
 * Proof decides: this file converts nothing until ae2_probe
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{gen_band.HELPERS if helpers else ''}{body}"""
        fname = f"{name}__{addr:08x}.c"
        (out_dir / fname).write_text(src)
        entry["generated"] = f"cwork/ht-gen/sim/{fname}"
        entry["fold_blocks"] = len(fn.fold_blocks)
        entry["blocks"] = len(fn.blocks)
        pop["functions"].append({
            "address": addr_s, "size": census_span,
            "prior": {
                "probe_source": f"cwork/ht-gen/sim/{fname}",
                "probe_semantic_build": "gcc13@-Os",
                "size_correction": {
                    "census_span": census_span,
                    "adjudicated_span": unit_size}}})
        report[addr_s] = entry
    (CW / "population-ht.json").write_text(
        json.dumps(pop, indent=1))
    (CW / "ht-gen-report.json").write_text(
        json.dumps(report, indent=1))
    print(json.dumps(report, indent=1))


if __name__ == "__main__":
    main()
