#!/usr/bin/env python3
"""cp_recovery — Task CP coverage machinery (one function).

Tasks CA/CO left the C-conversion programme coverage-bound: the
asm population is dominated by functions whose candidate passes
every differential case given, but leaves blocks unreached —
blocks gated on conjunctions over fields of objects the harness
only ever pointed at *random* seeded memory (a byte at [arg+0x9c]
== 3 AND a byte at [arg+0x9d] == 0x14, a callee return on top),
or on combinations the per-proposal hill-climb could not assemble
because it mutated one proposal at a time toward the target.

This worker adds the two named pieces of machinery:

  * Valid-object seeds. A field-structured provenance analysis
    (ObjAI) tracks, per register, abstract values of the form
    "pointer to the object reached from root R via field path P"
    and "scalar loaded from field (R, P, off)" — roots are the
    argument registers, fixed global addresses, and callee-returned
    pointers. Every load/store through such a pointer records an
    access (offset, size, kind) against that abstract object, so
    the seed is a plausible object *by the code's own usage*: a
    graph of nodes laid out in the harness scratch window, with
    pointer fields linked (self-similar fields become chains of
    length 1–3), scalar fields filled by pattern, the root bound
    by argument override / global-slot poke / callee-return plan.
    The construction is recorded per function in the result JSON.

  * Combination-aware directed search. For each uncovered block,
    the path conditions on a shortest CFG path are extracted as
    explicit constraints (tested abstract value, condition code,
    comparison kind/immediate) and *solved*: a satisfying value
    set is computed per edge by evaluating the ARM condition over
    a candidate pool through any simple derivation (mask/shift/
    arithmetic) on the tested value. All edges' assignments are
    applied simultaneously — the conjunction is treated as a unit
    — and execution feedback drives backtracking: when a run
    diverges from the path, the diverging edge advances to its
    next satisfying value. Seed-field writes are one of the
    assignment channels, so a constraint on [obj+off] writes into
    the synthesised object. The CA hill-climb remains only as the
    generic-plan fallback.

Task CQ additions (2026-12-14):

  * stk seed family. The ('stk',) root — the function's own
    stack frame — is recorded and seeded like any other root:
    ObjAI tracks SP's displacement from its entry value through
    push/pop and SP arithmetic, so every stack-relative access
    resolves to an entry-SP offset, and SeedLayout materialises
    the frame object in place at the harness's fixed entry SP
    (fields below SP included). Stack slots holding pointers
    become links to synthesised child objects, so locals that
    point at heap-shaped structures are as steerable as argument
    objects. Task CP skipped stk accesses entirely; every
    stk-gated block was unsolvable there.

  * Channel-sharing constraint propagation + conflict-directed
    backjumping. Before the combination search runs on a path,
    arc consistency prunes per-edge options whose demanded
    channel values no other edge sharing that channel can agree
    with (self-contradictory options are dropped too). When
    assemble() rejects a combination it now reports the two
    conflicting edges, and the search backjumps to the later of
    them instead of stepping the odometer chronologically —
    Task CP's records show stays decided by iterations burned
    re-trying combinations that all contained the same
    conflicting pair. Search caps (paths per block, path
    length, iterations per path, per-function run budget) are
    CLI parameters; the defaults reproduce Task CP.

Promotion discipline is unchanged from Task CA: full basic-block
coverage of the original over the union of the prior case sets
(the baseline-uncovered list is what this worker must close) and
the steered differential, plus steered differential agreement on
>= 6 compared cases over the AAPCS-observable state. The
frame-address caveat this runner once recognised (a sole r0
divergence at a constant orig-cand delta counted as agreement)
is CLOSED (Task LF, the JR/LD treatment): in normal mode a
caveat-shaped divergence is a steered differential FAIL, exactly
like any other divergence. It survives only behind the explicit
research flag CP_RECOVERY_CAVEAT_RESEARCH=1, for diagnosis:
each accepted case logs loudly to stderr and a run that used it
is downgraded to an inconclusive verdict that can never be
written as a standing.

Usage: cp_recovery.py <addr-hex> --merged <results.json>
       --baseline-uncovered <json>
Run with the decomp-tools venv python, cwd = decomp/.
"""
import argparse
import importlib.util
import json
import os
import random
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location("steer_recovery",
                                               HERE / "steer_recovery.py")
sr = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(sr)

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM  # noqa: E402

IMAGE = cprobe.IMAGE
FLASH_OF_RAW0 = cprobe.FLASH_OF_RAW0
VMA_STACK = sr.VMA_STACK
VMA_SCRATCH = sr.VMA_SCRATCH

Plan = sr.Plan
IDENTITY = sr.IDENTITY
POOL = sr.POOL
REGN = sr.REGN

SEED_BASE = VMA_SCRATCH + 0xC000
RAM_LO, RAM_HI = 0x14000000, 0x14400000
# Entry stack pointer of every steered run (steer_recovery.
# run_steered sets SP = VMA_STACK + 0x8000); the stk seed family
# materialises the frame object in place there (Task CQ).
STK_BASE = VMA_STACK + 0x8000

# Task LF: the frame-address caveat acceptance is closed. The
# research flag exists for diagnosis only; a run that sets it
# can never produce a "recovered C-semantic" verdict (see the
# Phase D verdict block).
CAVEAT_RESEARCH = os.environ.get(
    "CP_RECOVERY_CAVEAT_RESEARCH") == "1"


def reg_of(i, o):
    return sr.reg_of(i, o)


def cap4(s):
    s = set(s)
    return s if len(s) <= 4 else set(sorted(s, key=repr)[:4])


# ------------------------------------------------------------ ObjAI
# Abstract values:
#   ('ptr', root, path, adj)  pointer into an abstract object;
#       root: ('arg', r) | ('addr', A) | ('call', T, S) | ('stk',)
#       path: tuple of field offsets from the root object
#   ('fld', root, path, off)  scalar loaded from that field
#   ('const', v)
#   ('call', T, S)            scalar callee return value
#   ('arg', r)                scalar argument
#   ('drv', src_av, op, imm)  simple derivation of a scalar
#   ('unk',)

class ObjAI:
    def __init__(self, fn, img):
        self.fn = fn
        self.img = img
        self.entry = {}       # block -> (avs[16], mem, flag)
        self.flag_at = {}     # block -> flag at block exit
        self.branch_info = {} # block -> branch description (sr shape
                              # plus ObjAI flag under 'oflag')
        self.access = {}      # (root, path) -> {off: [size, kinds]}
        self._run()

    # -- helpers -------------------------------------------------
    def _lit(self, i, o):
        if o.type == ARM_OP_MEM and i.reg_name(o.mem.base) == "pc":
            la = ((i.address + 4) & ~3) + o.mem.disp
            off = la - FLASH_OF_RAW0
            if 0 <= off + 4 <= len(self.img):
                return int.from_bytes(self.img[off:off + 4], "little")
        return None

    def _record(self, root, path, off, size, kind):
        # Task CQ: ('stk',)-rooted accesses are recorded too —
        # the stk seed family materialises the frame object at
        # the entry stack pointer, so stack-relative fields are
        # steerable like any other object's. (Task CP skipped
        # them, which left every stk-gated block unsolvable.)
        ent = self.access.setdefault((root, path), {})
        cur = ent.get(off)
        if cur is None:
            ent[off] = [size, {kind}]
        else:
            cur[0] = max(cur[0], size)
            cur[1].add(kind)

    def _sp_shift(self, avs, delta):
        """Shift the ('stk',) pointer displacement on SP by
        delta (push/pop frame effects, Task CQ)."""
        out = set()
        for av in avs[13]:
            if av[0] == "ptr" and av[1] == ("stk",):
                out.add(("ptr", av[1], av[2], av[3] + delta))
            else:
                out.add(av)
        avs[13] = out

    def _transfer(self, i, avs, mem=None, record=True):
        """Returns flag dict if i sets flags (cmp/cmn/tst/teq, or
        an S-variant arithmetic/logic/shift op — kind 'arith').
        `mem` is the store-forwarding state: (root, path, off) ->
        AV set stored by an earlier store on this path; loads
        union it into their result (Task CP v2 — without it, a
        value the function itself stored from a callee return and
        later reloaded, e.g. 0x081fa540's [G+6], loses its
        provenance at the store)."""
        m = gen_band.base_mnemonic(i)
        cc = self.fn.cc_of(i)
        cond = cc not in (0, 15)
        # base_mnemonic strips the flag-setting S, so S-variant
        # detection must use the raw mnemonic (Task CP v2 defect:
        # with base forms only, no arith flag was ever produced
        # — exposed by 0x0829598c's entry-block lsls gate, and
        # two-operand `ands r6, r0` collapsed to unk at
        # 0x0820cb74)
        sflag = i.mnemonic.endswith("s") and \
            i.mnemonic[:-1] == m and m in (
                "add", "sub", "and", "orr", "eor", "bic", "mov",
                "lsl", "lsr", "asr", "ror")
        ops = i.operands

        def get(r):
            return set(avs[r]) if r is not None and r < 16 else set()

        def set_reg(r, vals):
            if r is None or r >= 16:
                return
            if cond:
                vals = vals | avs[r]
            avs[r] = cap4(vals)

        if m in ("cmp", "cmn", "tst", "teq") and len(ops) >= 2:
            r = reg_of(i, ops[0])
            info = {"kind": m, "avs": get(r), "at": i.address,
                    "imm": None, "avs2": set()}
            if ops[1].type == ARM_OP_IMM:
                info["imm"] = ops[1].imm & 0xFFFFFFFF
            elif ops[1].type == ARM_OP_REG:
                r2 = reg_of(i, ops[1])
                info["avs2"] = get(r2)
                sh = ops[1].shift
                if sh.type in (1, 2, 3, 4):
                    # shifted register operand (e.g. cmp r2, r1,
                    # lsr #4): the comparand is a derivation of
                    # the register's provenance, not the raw value
                    op = {1: "asr", 2: "lsl", 3: "lsr",
                          4: "ror"}[sh.type]
                    info["avs2"] = {("drv", a, op, sh.value)
                                    if a[0] in ("fld", "call",
                                                "arg")
                                    else a
                                    for a in info["avs2"]}
                else:
                    cs = {a[1] for a in info["avs2"]
                          if a[0] == "const"}
                    if len(cs) == 1:
                        info["imm"] = next(iter(cs))
            return info
        if m in ("cbz", "cbnz"):
            return None
        if m in ("bl", "blx"):
            tgt = None
            if ops and ops[-1].type == ARM_OP_IMM:
                tgt = ops[-1].imm & ~1
            if tgt is not None:
                set_reg(0, {("call", tgt, i.address),
                            ("ptr", ("call", tgt, i.address), (), 0)})
            else:
                # indirect call (blx reg): the target is a value
                # (often a function pointer from a seeded object),
                # so the return is steerable only through the
                # plan's default value — target None marks that
                set_reg(0, {("call", None, i.address),
                            ("ptr", ("call", None, i.address),
                             (), 0)})
            for r in (1, 2, 3, 12):
                set_reg(r, {("unk",)})
            set_reg(14, {("const", i.address + i.size)})
            return None
        if m in ("push", "stmdb", "vpush"):
            # The ('stk',) root tracks the stack pointer's
            # displacement from its entry value, so a stack slot
            # always resolves to an entry-SP offset (Task CQ —
            # the stk seed family needs true offsets; Task CP
            # abstracted stack slots away entirely). The push
            # itself writes no register we model. (Tooling defect
            # found by Task CP: the first ObjAI draft let `push`
            # fall into the generic destination write below, which
            # clobbered r0 with ('unk',) before `mov r5, r0` could
            # copy the argument pointer — 0x0828dbe8's object
            # provenance was lost and no seed could be built.)
            n, width, is_sp = 0, 4, False
            if m == "push":
                is_sp, n = True, len(ops)
            elif m == "vpush":
                is_sp, n, width = True, len(ops), 8
            elif ops and reg_of(i, ops[0]) == 13:
                is_sp, n = True, max(0, len(ops) - 1)
            if is_sp and n:
                self._sp_shift(avs, -width * n)
            return None
        if m in ("pop", "ldmia", "ldmdb", "vpop"):
            base, regs, width = None, ops, 4
            if m == "pop":
                base = 13
            elif m == "vpop":
                base, width = 13, 8
            elif ops and ops[0].type == ARM_OP_REG:
                base = reg_of(i, ops[0])
                regs = ops[1:]
            for o in regs:
                r = reg_of(i, o)
                if r is not None and r < 15:
                    set_reg(r, {("unk",)})
            if base == 13 and regs:
                self._sp_shift(avs, width * len(regs))
            return None
        if m in ("nop", "hint", "it", "ite", "itt", "ittt",
                 "itte", "itet", "ittee", "ittet", "wfi", "sev",
                 "wfe", "yield", "dsb", "isb", "dmb", "cpsie",
                 "cpsid", "msr", "svc", "bkpt", "udf"):
            return None
        if not ops:
            return None
        dst = reg_of(i, ops[0])
        loads = ("ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "ldrd")
        stores = ("str", "strb", "strh", "strd", "stm", "stmia")
        if m in stores:
            if m in ("stm", "stmia"):
                return None
            memop = ops[-1] if ops and ops[-1].type == ARM_OP_MEM \
                else None
            src_avs = get(dst)
            if memop is not None:
                base = REGN.get(i.reg_name(memop.mem.base)) \
                    if memop.mem.base else None
                sz = {"str": 4, "strb": 1, "strh": 2,
                      "strd": 4}.get(m, 4)
                for av in get(base):
                    if av[0] == "ptr":
                        key = (av[1], av[2], av[3] + memop.mem.disp)
                        if record:
                            self._record(key[0], key[1], key[2],
                                         sz, "store")
                        if mem is not None:
                            mem[key] = set(src_avs)
                    elif av[0] == "const":
                        key = (("addr", av[1]), (), memop.mem.disp)
                        if record:
                            self._record(key[0], key[1], key[2],
                                         sz, "store")
                        if mem is not None:
                            mem[key] = set(src_avs)
            return None
        if gen_band.is_branch(i) or m in ("tbb", "tbh"):
            return None
        if m in loads:
            if m in ("ldm", "ldmia", "ldmdb"):
                base = REGN.get(i.reg_name(ops[0].mem.base)) \
                    if ops and ops[0].type == ARM_OP_MEM else None
                return None
            if m == "ldrd" and len(ops) >= 2:
                dsts = [reg_of(i, ops[0]), reg_of(i, ops[1])]
                memop = ops[2] if len(ops) > 2 else None
            else:
                dsts = [dst]
                memop = ops[1] if len(ops) > 1 else None
            sz = {"ldr": 4, "ldrb": 1, "ldrh": 2, "ldrsb": 1,
                  "ldrsh": 2, "ldrd": 4}.get(m, 4)
            out = set()
            if memop is not None and memop.type == ARM_OP_MEM:
                lit = self._lit(i, memop) if m == "ldr" else None
                if lit is not None:
                    out.add(("const", lit))
                    out.add(("ptr", ("addr", lit), (), 0))
                else:
                    base = REGN.get(i.reg_name(memop.mem.base)) \
                        if memop.mem.base else None
                    idx = REGN.get(i.reg_name(memop.mem.index)) \
                        if memop.mem.index else None
                    for av in get(base):
                        if av[0] == "ptr":
                            off = av[3] + memop.mem.disp
                            if idx is not None:
                                out.add(("unk",))
                                continue
                            if record:
                                self._record(av[1], av[2], off, sz,
                                             "load")
                            out.add(("fld", av[1], av[2], off))
                            out.add(("ptr", av[1],
                                     av[2] + (off,), 0))
                            if mem is not None:
                                out |= mem.get((av[1], av[2], off),
                                               set())
                        elif av[0] == "const":
                            off = memop.mem.disp
                            if record:
                                self._record(("addr", av[1]), (),
                                             off, sz, "load")
                            out.add(("fld", ("addr", av[1]), (),
                                     off))
                            out.add(("ptr", ("addr", av[1]),
                                     (off,), 0))
                            if mem is not None:
                                out |= mem.get((("addr", av[1]), (),
                                                off), set())
                        else:
                            out.add(("unk",))
            if not out:
                out.add(("unk",))
            for d in dsts:
                set_reg(d, set(out))
            return None
        if dst is None:
            return None
        if m in ("mov", "movs", "movw"):
            if len(ops) > 1 and ops[1].type == ARM_OP_IMM:
                set_reg(dst, {("const", ops[1].imm & 0xFFFFFFFF)})
                src_avs = {("const", ops[1].imm & 0xFFFFFFFF)}
            elif len(ops) > 1:
                s = reg_of(i, ops[1])
                src_avs = get(s)
                set_reg(dst, src_avs)
            else:
                src_avs = set()
            if sflag and m == "mov":
                return {"kind": "arith", "op": "mov",
                        "avs": src_avs, "imm": None,
                        "avs2": set(), "at": i.address}
            return None
        if m == "movt":
            set_reg(dst, {("unk",)})
            return None
        if m in ("add", "adds", "sub", "subs") and len(ops) >= 2:
            base_op = "add" if m.startswith("add") else "sub"
            if len(ops) >= 3:
                s1 = reg_of(i, ops[1])
                a1 = get(s1)
                second = ops[2]
            else:
                # two-operand form: dst = dst OP src
                a1 = get(dst)
                second = ops[1]
            raw = None
            if second.type == ARM_OP_IMM:
                raw = second.imm & 0xFFFFFFFF
            elif second.type == ARM_OP_REG:
                a2 = get(reg_of(i, second))
                cs = {a[1] for a in a2 if a[0] == "const"}
                if len(cs) == 1:
                    raw = next(iter(cs))
            if raw is not None:
                delta = raw if base_op == "add" else -raw
                out = set()
                for av in a1:
                    if av[0] == "ptr":
                        out.add(("ptr", av[1], av[2],
                                 av[3] + delta))
                    elif av[0] == "const":
                        out.add(("const", (av[1] + delta) &
                                 0xFFFFFFFF))
                    elif av[0] in ("fld", "call", "arg"):
                        out.add(("drv", av, "add",
                                 delta & 0xFFFFFFFF))
                    else:
                        out.add(("unk",))
                set_reg(dst, out)
                if sflag:
                    return {"kind": "arith", "op": base_op,
                            "avs": a1, "imm": raw,
                            "avs2": set(), "at": i.address}
                return None
            # pointer + derived-scalar sums keep both parts
            # (Task CP v2): cmp against the same base pointer
            # then reduces to a condition on the scalar part
            a2 = get(reg_of(i, second)) \
                if second.type == ARM_OP_REG else set()
            out = set()
            if base_op == "add":
                for av in a1:
                    for bv in a2:
                        if av[0] == "ptr" and bv[0] in (
                                "fld", "call", "arg", "drv",
                                "drv2"):
                            out.add(("pdrv", av, bv))
                        elif bv[0] == "ptr" and av[0] in (
                                "fld", "call", "arg", "drv",
                                "drv2"):
                            out.add(("pdrv", bv, av))
            if not out:
                out.add(("unk",))
            set_reg(dst, out)
            return None
        if m in ("and", "orr", "eor", "bic") and len(ops) >= 2:
            base_op = m
            if len(ops) == 2:
                # two-operand form: dst = dst OP src
                a1 = get(dst)
                second = ops[1]
                a2 = get(reg_of(i, second)) \
                    if second.type == ARM_OP_REG else None
                imm2 = second.imm & 0xFFFFFFFF \
                    if second.type == ARM_OP_IMM else None
                cs2 = {a[1] for a in a2 if a[0] == "const"} \
                    if a2 else set()
                cs1 = {a[1] for a in a1 if a[0] == "const"}
                imm = None
                src_avs = None
                if imm2 is not None:
                    imm, src_avs = imm2, a1
                elif len(cs2) == 1:
                    imm, src_avs = next(iter(cs2)), a1
                elif len(cs1) == 1 and base_op in ("and", "orr",
                                                   "eor"):
                    imm, src_avs = next(iter(cs1)), a2
                if imm is not None:
                    out = set()
                    for av in src_avs:
                        if av[0] == "const":
                            v = {"and": av[1] & imm,
                                 "orr": av[1] | imm,
                                 "eor": av[1] ^ imm,
                                 "bic": av[1] & ~imm &
                                 0xFFFFFFFF}.get(base_op, av[1])
                            out.add(("const", v))
                        elif av[0] in ("fld", "call", "arg"):
                            out.add(("drv", av, base_op, imm))
                        else:
                            out.add(("unk",))
                    set_reg(dst, out)
                    if sflag:
                        return {"kind": "arith", "op": base_op,
                                "avs": src_avs, "imm": imm,
                                "avs2": set(), "at": i.address}
                    return None
                set_reg(dst, {("unk",)})
                return None
            a1 = get(reg_of(i, ops[1]))
            imm = None
            src_avs = None
            if ops[2].type == ARM_OP_IMM:
                imm = ops[2].imm & 0xFFFFFFFF
                src_avs = a1
            elif ops[2].type == ARM_OP_REG:
                a2 = get(reg_of(i, ops[2]))
                cs2 = {a[1] for a in a2 if a[0] == "const"}
                cs1 = {a[1] for a in a1 if a[0] == "const"}
                if len(cs2) == 1:
                    imm = next(iter(cs2))
                    src_avs = a1
                elif len(cs1) == 1 and base_op in ("and", "orr",
                                                   "eor"):
                    imm = next(iter(cs1))
                    src_avs = a2
            if imm is None and len(ops) >= 3 and \
                    ops[2].type == ARM_OP_REG and \
                    ops[2].shift.type == 2 and base_op == "orr":
                # orr dst, a, b, lsl #n — the classic header-word
                # assembly (Task CP v2, exposed by 0x0829598c's
                # r7 = lo | hi << 8): two scalar sources combine
                # into a drv2; a constant side folds into a drv
                sh = ops[2].shift.value
                a2 = get(reg_of(i, ops[2]))
                out = set()
                for ava in a1:
                    for avb in a2:
                        if ava[0] == "const" and \
                                avb[0] == "const":
                            out.add(("const", ava[1] |
                                     ((avb[1] << sh) &
                                      0xFFFFFFFF)))
                        elif ava[0] == "const" and avb[0] in \
                                ("fld", "call", "arg", "drv"):
                            out.add(("drv",
                                     ("drv", avb, "lsl", sh),
                                     "orr", ava[1]))
                        elif avb[0] == "const" and ava[0] in \
                                ("fld", "call", "arg", "drv"):
                            out.add(("drv", ava, "orr",
                                     (avb[1] << sh) & 0xFFFFFFFF))
                        elif ava[0] in ("fld", "call", "arg",
                                        "drv") and \
                                avb[0] in ("fld", "call", "arg",
                                           "drv"):
                            out.add(("drv2", ava, avb,
                                     "orr-lsl", sh))
                        else:
                            out.add(("unk",))
                set_reg(dst, out)
                return None
            if imm is not None:
                out = set()
                for av in src_avs:
                    if av[0] == "const":
                        v = {"and": av[1] & imm,
                             "orr": av[1] | imm,
                             "eor": av[1] ^ imm,
                             "bic": av[1] & ~imm & 0xFFFFFFFF}.get(
                                 base_op, av[1])
                        out.add(("const", v))
                    elif av[0] in ("fld", "call", "arg"):
                        out.add(("drv", av, base_op, imm))
                    else:
                        out.add(("unk",))
                set_reg(dst, out)
                if sflag:
                    return {"kind": "arith", "op": base_op,
                            "avs": src_avs, "imm": imm,
                            "avs2": set(), "at": i.address}
                return None
            set_reg(dst, {("unk",)})
            return None
        if m in ("lsl", "lsls", "lsr", "lsrs", "asr", "asrs",
                 "uxtb", "uxth", "sxtb", "sxth") and len(ops) >= 2:
            s1 = reg_of(i, ops[1])
            src_avs = get(s1)
            imm = ops[2].imm if len(ops) > 2 and \
                ops[2].type == ARM_OP_IMM else None
            if imm is None and m in ("uxtb", "uxth", "sxtb",
                                    "sxth"):
                imm = 0  # implicit width; apply_drv ignores it
            out = set()
            for av in src_avs:
                if av[0] in ("fld", "call", "arg") and imm is not None:
                    out.add(("drv", av, m.rstrip("s"), imm))
                elif av[0] == "const" and imm is not None:
                    v = av[1]
                    op = m.rstrip("s")
                    if op == "lsl":
                        v = (v << imm) & 0xFFFFFFFF
                    elif op == "lsr":
                        v = (v & 0xFFFFFFFF) >> imm
                    elif op == "asr":
                        sv = v - (1 << 32) if v & 0x80000000 else v
                        v = (sv >> imm) & 0xFFFFFFFF
                    elif op == "uxtb":
                        v &= 0xFF
                    elif op == "uxth":
                        v &= 0xFFFF
                    elif op == "sxtb":
                        v &= 0xFF
                        if v & 0x80:
                            v |= 0xFFFFFF00
                    elif op == "sxth":
                        v &= 0xFFFF
                        if v & 0x8000:
                            v |= 0xFFFF0000
                    out.add(("const", v))
                else:
                    out.add(("unk",))
            set_reg(dst, out)
            if sflag and imm is not None:
                return {"kind": "arith", "op": m.rstrip("s"),
                        "avs": src_avs, "imm": imm,
                        "avs2": set(), "at": i.address}
            return None
        if m in ("ubfx", "sbfx") and len(ops) >= 4 and \
                ops[2].type == ARM_OP_IMM and \
                ops[3].type == ARM_OP_IMM:
            s1 = reg_of(i, ops[1])
            enc = ops[2].imm | (ops[3].imm << 16)
            out = set()
            for av in get(s1):
                if av[0] in ("fld", "call", "arg"):
                    out.add(("drv", av, m, enc))
                elif av[0] == "const":
                    out.add(("const", apply_drv(av[1], m, enc)))
                else:
                    out.add(("unk",))
            set_reg(dst, out)
            return None
        if m in ("rev", "rev16", "rbit", "clz") and len(ops) >= 2:
            s1 = reg_of(i, ops[1])
            out = set()
            for av in get(s1):
                if av[0] in ("fld", "call", "arg"):
                    out.add(("drv", av, m, 0))
                elif av[0] == "const":
                    out.add(("const", apply_drv(av[1], m, 0)))
                else:
                    out.add(("unk",))
            set_reg(dst, out)
            return None
        # generic: destination becomes unknown, but keep scalar
        # provenance when the op is a plain register move chain
        set_reg(dst, {("unk",)})
        return None

    def _init_avs(self):
        avs = [set() for _ in range(16)]
        for r in range(4):
            avs[r] = {("arg", r), ("ptr", ("arg", r), (), 0)}
        for r in range(4, 13):
            avs[r] = {("unk",)}
        avs[13] = {("ptr", ("stk",), (), 0)}
        avs[14] = {("unk",)}
        avs[15] = {("unk",)}
        return avs

    def _run(self):
        fn = self.fn
        work = {fn.addr: (self._init_avs(), {}, None)}
        for _ in range(40):
            changed = False
            for baddr in sorted(fn.blocks):
                if baddr not in work:
                    continue
                avs = [set(a) for a in work[baddr][0]]
                mem = {k: set(v) for k, v in work[baddr][1].items()}
                flag = work[baddr][2]
                for i in fn.blocks[baddr]:
                    f = self._transfer(i, avs, mem)
                    if f is not None:
                        flag = f
                self.flag_at[baddr] = flag
                for s in fn.successors(fn.blocks[baddr]):
                    cur = work.get(s)
                    if cur is None:
                        work[s] = ([set(a) for a in avs],
                                   {k: set(v) for k, v in
                                    mem.items()}, flag)
                        changed = True
                    else:
                        merged = [cur[0][r] | avs[r] for r in range(16)]
                        merged = [cap4(mv) for mv in merged]
                        mmerged = {k: set(v) for k, v in
                                   cur[1].items()}
                        for k, v in mem.items():
                            if k in mmerged:
                                mmerged[k] = cap4(mmerged[k] | v)
                            else:
                                mmerged[k] = set(v)
                        nf = cur[2]
                        if nf is None or (flag is not None and
                                          nf.get("at") !=
                                          flag.get("at")):
                            nf = flag if cur[2] is None else cur[2]
                        if merged != cur[0] or mmerged != cur[1]:
                            work[s] = (merged, mmerged, nf)
                            changed = True
            if not changed:
                break
        self.entry = work
        for baddr, blk in fn.blocks.items():
            last = blk[-1]
            m = gen_band.base_mnemonic(last)
            info = {"block": baddr, "last": last.address,
                    "mnemonic": last.mnemonic}
            if last.mnemonic in ("cbz", "cbnz") and last.operands:
                r = reg_of(last, last.operands[0])
                st = self._state_before(baddr, last.address)
                info["kind"] = last.mnemonic
                info["oavs"] = st[r] if r is not None else set()
                info["target"] = last.operands[-1].imm
                info["fall"] = last.address + last.size
            elif gen_band.is_branch(last):
                cc = fn.cc_of(last)
                info["kind"] = "bcond" if cc not in (0, 15) else "b"
                info["cc"] = cc
                info["oflag"] = self.flag_at.get(baddr)
                info["target"] = last.operands[-1].imm \
                    if last.operands else None
                info["fall"] = last.address + last.size
            self.branch_info[baddr] = info
        # IT-block predicates: a flag consumed only by predicated
        # instructions in the block (never by its branch) still
        # gates values the block produces — e.g. 0x0827cd28's
        # `it eq; movs r6, #1`, whose cmp on a callee-returned
        # object's field decides a later cbz. Record the first
        # such predicate per block as a pseudo-edge condition.
        self.pred_info = {}
        for baddr, blk in fn.blocks.items():
            if baddr not in self.entry:
                continue
            avs = [set(a) for a in self.entry[baddr][0]]
            mem = {k: set(v) for k, v in
                   self.entry[baddr][1].items()}
            flag = self.entry[baddr][2]
            branch_flag = self.branch_info.get(
                baddr, {}).get("oflag")
            for i in blk:
                cc_i = fn.cc_of(i)
                if cc_i not in (0, 15) and flag is not None and \
                        (branch_flag is None or
                         branch_flag.get("at") != flag.get("at")):
                    self.pred_info[baddr] = {"oflag": flag,
                                             "cc": cc_i}
                    break
                f = self._transfer(i, avs, mem, record=False)
                if f is not None:
                    flag = f

    def _state_before(self, baddr, insn_addr):
        avs = [set(a) for a in self.entry[baddr][0]]
        mem = {k: set(v) for k, v in self.entry[baddr][1].items()}
        for i in self.fn.blocks[baddr]:
            if i.address >= insn_addr:
                break
            self._transfer(i, avs, mem, record=False)
        return avs


# ------------------------------------------------------------ seeds

def root_seedable(root):
    if root[0] == "arg":
        return True
    if root[0] == "addr":
        a = root[1]
        return RAM_LO <= a < RAM_HI or \
            VMA_SCRATCH <= a < VMA_SCRATCH + 0x10000
    if root[0] == "call":
        return True
    if root[0] == "stk":
        # the frame object lives at the entry stack pointer,
        # which the harness fixes for every run (Task CQ)
        return True
    return False


class SeedLayout:
    """Materialises ObjAI's abstract object graph in scratch.

    Nodes are keyed (root, path). A pointer field whose child has
    the same access signature as its parent is a self-similar link
    and is expanded into a chain (length = variant); other
    children are single nodes. Scalar fills and solved field
    values are applied when pokes are emitted, so one layout
    serves every variant. field_addr maps (root, path, off) to the
    concrete address of the first instance's field — the solver's
    write target for seed-channel constraints."""

    def __init__(self, objai):
        self.objai = objai
        self.nodes = {}      # (root, path) -> {off: (size, kinds)}
        for (root, path), fields in objai.access.items():
            if root_seedable(root):
                self.nodes[(root, path)] = fields
        self.children = {}   # key -> {off: child_key}
        for (root, path) in list(self.nodes):
            ch = {}
            for off in self.nodes[(root, path)]:
                ck = (root, path + (off,))
                if ck in self.nodes:
                    ch[off] = ck
            self.children[(root, path)] = ch
        self.instances = []  # (key, addr, size)
        self.inst_addr = {}
        self.field_addr = {}
        self._links = {}
        self.chain_map = {}

    def _sig(self, key):
        return frozenset(self.nodes.get(key, {}).keys())

    def _size(self, key):
        mx = 0
        for off, (sz, _k) in self.nodes.get(key, {}).items():
            mx = max(mx, off + sz)
        return max(32, (mx + 15) & ~15)

    def has_objects(self):
        return any(path == () for (root, path) in self.nodes)

    def emit(self, chain_len=2, fill="zero", field_values=None):
        """Lay out the graph and return (overrides, pokes,
        plan_by_target, description)."""
        self.instances = []
        self.inst_addr = {}
        self.field_addr = {}
        self._links = {}
        self.chain_map = {}
        self._fill_lo = {}
        cur = [SEED_BASE]

        def alloc(key):
            sz = self._size(key)
            addr = cur[0]
            cur[0] += sz
            self.instances.append((key, addr, sz))
            for off in self.nodes.get(key, {}):
                self.field_addr.setdefault((key[0], key[1], off),
                                           addr + off)
            return addr

        def instantiate(key, depth):
            addr = alloc(key)
            self.inst_addr.setdefault(key, []).append(addr)
            links = {}
            for off, ck in self.children.get(key, {}).items():
                if self._sig(ck) == self._sig(key) and \
                        ck[0] == key[0] and \
                        len(ck[1]) == len(key[1]) + 1 and \
                        ck[1][:-1] == key[1]:
                    links[off] = ("chain", ck)
                elif depth < 3:
                    links[off] = ("node", instantiate(ck, depth + 1))
                else:
                    links[off] = ("null", None)
            self._links[addr] = links
            return addr

        roots = sorted({root for (root, path) in self.nodes
                        if path == ()}, key=repr)
        heads = {}
        for root in roots:
            if not root_seedable(root):
                continue
            key = (root, ())
            if root[0] in ("addr", "stk"):
                # A global struct lives at its own address, and
                # the frame object lives at the entry stack
                # pointer (Task CQ): the head instance is placed
                # in place (fields poked at head+off, which is
                # also exactly where the solver's poke channel
                # writes), not redirected through a slot.
                # Children/chains still allocate in scratch.
                head = root[1] if root[0] == "addr" else STK_BASE
                sz = self._size(key)
                if root[0] == "stk":
                    # frame fields extend BELOW the head (locals
                    # sit at negative entry-SP offsets): the fill
                    # starts at the lowest field offset, clamped
                    # to the harness stack window
                    min_off = min([0] + list(
                        self.nodes.get(key, {})))
                    self._fill_lo[head] = max(min_off, -0x8000)
                    sz = min(sz, 0x8000)
                self.instances.append((key, head, sz))
                for off in self.nodes.get(key, {}):
                    if root[0] == "stk" and not (
                            VMA_STACK <= head + off <
                            VMA_STACK + 0x10000):
                        continue
                    self.field_addr.setdefault((root, (), off),
                                               head + off)
                self.inst_addr.setdefault(key, []).append(head)
                links = {}
                for off, ck in self.children.get(key, {}).items():
                    if self._sig(ck) == self._sig(key) and \
                            ck[0] == key[0] and \
                            len(ck[1]) == len(key[1]) + 1 and \
                            ck[1][:-1] == key[1]:
                        links[off] = ("chain", ck)
                    else:
                        links[off] = ("node", instantiate(ck, 1))
                self._links[head] = links
                heads[root] = head
                for off, (kind, ck) in list(links.items()):
                    if kind != "chain":
                        continue
                    addrs = [head]
                    for _ in range(chain_len - 1):
                        a2 = alloc(key)
                        self.inst_addr.setdefault(key,
                                                  []).append(a2)
                        self._links[a2] = dict(links)
                        addrs.append(a2)
                    self.chain_map[(key, off)] = addrs
                continue
            head = instantiate(key, 0)
            heads[root] = head
            links = self._links[head]
            for off, (kind, ck) in list(links.items()):
                if kind != "chain":
                    continue
                addrs = [head]
                for _ in range(chain_len - 1):
                    a2 = alloc(key)
                    self.inst_addr.setdefault(key, []).append(a2)
                    self._links[a2] = dict(links)
                    addrs.append(a2)
                self.chain_map[(key, off)] = addrs

        fv = field_values or {}
        byte_map = {}
        for (key, addr, sz) in self.instances:
            for i in range(self._fill_lo.get(addr, 0), sz):
                byte_map[addr + i] = (i * 37 + 11) & 0xFF \
                    if fill == "seq" else 0
        for (key, addr, sz) in self.instances:
            for off, (kind, val) in self._links.get(addr,
                                                    {}).items():
                if kind == "node":
                    v = val
                elif kind == "chain":
                    chain = self.chain_map.get((key, off), [addr])
                    idx = chain.index(addr) if addr in chain else 0
                    v = chain[idx + 1] if idx + 1 < len(chain) else 0
                else:
                    v = 0
                for i in range(4):
                    byte_map[addr + off + i] = (v >> (8 * i)) & 0xFF
        for (root, path, off), v in fv.items():
            fa = self.field_addr.get((root, path, off))
            if fa is None:
                continue
            sz = self.nodes.get((root, path), {}).get(
                off, (4, set()))[0]
            for i in range(sz):
                byte_map[fa + i] = (v >> (8 * i)) & 0xFF
        pokes = []
        if byte_map:
            addrs = sorted(byte_map)
            start = prev = addrs[0]
            buf = [byte_map[start]]
            for a in addrs[1:]:
                if a == prev + 1:
                    buf.append(byte_map[a])
                else:
                    pokes.append((start, bytes(buf)))
                    start = a
                    buf = [byte_map[a]]
                prev = a
            pokes.append((start, bytes(buf)))
        overrides = {}
        plan_bt = {}
        desc_nodes = []
        for root in roots:
            head = heads[root]
            bind = None
            if root[0] == "arg":
                overrides[root[1]] = head
                bind = f"arg r{root[1]} := {head:#x}"
            elif root[0] == "addr":
                bind = f"global object in place at {root[1]:#x}"
            elif root[0] == "stk":
                bind = (f"stack object in place at entry SP "
                        f"{head:#x} (fields at entry-SP offsets)")
            elif root[0] == "call":
                plan_bt[root[1]] = head
                bind = f"callee {root[1]:#x} returns {head:#x}"
            desc_nodes.append(
                {"root": repr(root), "head": f"{head:#x}",
                 "bind": bind,
                 "fields": {f"{o:#x}": s for o, (s, _k) in
                            self.nodes.get((root, ()), {}).items()}})
        desc = {"chain_len": chain_len, "fill": fill,
                "nodes": desc_nodes,
                "instances": len(self.instances),
                "field_values": {f"{r}|{p}|{o:#x}": v
                                 for (r, p, o), v in fv.items()}}
        return overrides, pokes, plan_bt, desc


# ------------------------------------------------------------ solver

CC_TAKEN = {1: "eq", 2: "ne", 3: "cs", 4: "cc", 5: "mi", 6: "pl",
            7: "vs", 8: "vc", 9: "hi", 10: "ls", 11: "ge", 12: "lt",
            13: "gt", 14: "le"}


def _flags(kind, v, k):
    v &= 0xFFFFFFFF
    k &= 0xFFFFFFFF
    if kind == "cmp":
        r = (v - k) & 0xFFFFFFFF
        c = 1 if v >= k else 0
        sv = v - (1 << 32) if v & 0x80000000 else v
        sk = k - (1 << 32) if k & 0x80000000 else k
        sr_ = sv - sk
        ovf = 1 if (sr_ > 0x7FFFFFFF or sr_ < -0x80000000) else 0
    elif kind == "cmn":
        r = (v + k) & 0xFFFFFFFF
        c = 1 if v + k > 0xFFFFFFFF else 0
        ovf = 0
    elif kind == "tst":
        r = v & k
        c = 0
        ovf = 0
    elif kind == "teq":
        r = v ^ k
        c = 0
        ovf = 0
    else:
        r, c, ovf = 0, 0, 0
    n = 1 if r & 0x80000000 else 0
    z = 1 if r == 0 else 0
    return n, z, c, ovf


def _cond_from_flags(cc, n, z, c, o):
    name = CC_TAKEN.get(cc)
    if name is None:
        return None
    return {"eq": z == 1, "ne": z == 0, "cs": c == 1, "cc": c == 0,
            "mi": n == 1, "pl": n == 0, "vs": o == 1, "vc": o == 0,
            "hi": c == 1 and z == 0, "ls": c == 0 or z == 1,
            "ge": n == o, "lt": n != o, "gt": z == 0 and n == o,
            "le": z == 1 or n != o}[name]


def cond_true(cc, kind, v, k):
    n, z, c, o = _flags(kind, v, k)
    return _cond_from_flags(cc, n, z, c, o)


def _arith_flags(op, a, b, r):
    """Flags for an S-variant op with source a, second operand b
    (None for mov), result r."""
    a &= 0xFFFFFFFF
    r &= 0xFFFFFFFF
    n = 1 if r & 0x80000000 else 0
    z = 1 if r == 0 else 0
    c = 0
    o = 0
    if b is not None:
        b &= 0xFFFFFFFF
        sa = a - (1 << 32) if a & 0x80000000 else a
        sb = b - (1 << 32) if b & 0x80000000 else b
        if op == "add":
            c = 1 if a + b > 0xFFFFFFFF else 0
            o = 1 if not (-0x80000000 <= sa + sb <= 0x7FFFFFFF) \
                else 0
        elif op == "sub":
            c = 1 if a >= b else 0
            o = 1 if not (-0x80000000 <= sa - sb <= 0x7FFFFFFF) \
                else 0
        elif op == "lsl":
            if b == 32:
                c = a & 1
            elif 1 <= b <= 31:
                c = (a >> (32 - b)) & 1
        elif op == "lsr":
            if b == 32:
                c = (a >> 31) & 1
            elif 1 <= b <= 31:
                c = (a >> (b - 1)) & 1
        elif op == "asr":
            if 1 <= b <= 31:
                c = (a >> (b - 1)) & 1
            elif b >= 32:
                c = n
    return n, z, c, o


def arith_result(op, a, b):
    if op == "mov":
        return a & 0xFFFFFFFF
    if b is None:
        return a & 0xFFFFFFFF
    return apply_drv(a, op, b) if op in (
        "and", "orr", "eor", "bic", "lsl", "lsr", "asr") else \
        (a + b) & 0xFFFFFFFF if op == "add" else \
        (a - b) & 0xFFFFFFFF if op == "sub" else a & 0xFFFFFFFF


def solve_arith_values(flag, cc, want_taken):
    """Satisfying SOURCE values for an 'arith' flag: forward-
    evaluate the pool through the derivation chain and the op,
    then test the condition on the op's own flags."""
    op = flag["op"]
    b = flag.get("imm")
    out = []
    for v in value_pool(b if b is not None else 0):
        r = arith_result(op, v, b)
        n, z, c, o = _arith_flags(op, v, b, r)
        got = _cond_from_flags(cc, n, z, c, o)
        if got is not None and got == want_taken:
            out.append(v)
    return out


def apply_drv(v, op, imm):
    v &= 0xFFFFFFFF
    if op == "add":
        return (v + imm) & 0xFFFFFFFF
    if op == "and":
        return v & imm
    if op == "orr":
        return v | imm
    if op == "eor":
        return v ^ imm
    if op == "bic":
        return v & ~imm & 0xFFFFFFFF
    if op == "lsl":
        return (v << imm) & 0xFFFFFFFF
    if op == "lsr":
        return v >> imm
    if op == "asr":
        sv = v - (1 << 32) if v & 0x80000000 else v
        return (sv >> imm) & 0xFFFFFFFF
    if op == "uxtb":
        return v & 0xFF
    if op == "uxth":
        return v & 0xFFFF
    if op == "sxtb":
        v &= 0xFF
        return v | 0xFFFFFF00 if v & 0x80 else v
    if op == "sxth":
        v &= 0xFFFF
        return v | 0xFFFF0000 if v & 0x8000 else v
    if op == "ror":
        imm &= 31
        return ((v >> imm) | (v << ((32 - imm) & 31))) & 0xFFFFFFFF \
            if imm else v
    if op == "ubfx":
        lsb, width = imm & 0xFFFF, (imm >> 16) & 0xFFFF
        return (v >> lsb) & ((1 << width) - 1) if width else 0
    if op == "sbfx":
        lsb, width = imm & 0xFFFF, (imm >> 16) & 0xFFFF
        if not width:
            return 0
        x = (v >> lsb) & ((1 << width) - 1)
        if x & (1 << (width - 1)):
            x |= ~((1 << width) - 1) & 0xFFFFFFFF
        return x & 0xFFFFFFFF
    if op == "rev":
        return int.from_bytes(v.to_bytes(4, "little"), "big")
    if op == "rev16":
        lo = (v & 0xFF) << 8 | ((v >> 8) & 0xFF)
        hi = ((v >> 16) & 0xFF) << 8 | ((v >> 24) & 0xFF)
        return lo | (hi << 16)
    if op == "rbit":
        return int(format(v, "032b")[::-1], 2)
    if op == "clz":
        return 32 if v == 0 else 32 - v.bit_length()
    return v


def value_pool(k):
    pool = [0, 1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20, 24, 32, 48, 64,
            100, 127, 128, 200, 255, 256, 512, 1024,
            0x7FFFFFFF, 0x80000000, 0xFFFFFFFE, 0xFFFFFFFF]
    if k is not None:
        for d in (-2, -1, 0, 1, 2, 3):
            pool.append((k + d) & 0xFFFFFFFF)
        # negation family: cmn gates solve against -k (Task CP
        # v2 — 0x0820cb74's (arg & mask) + 0x7f00000 == 0 needs
        # the source 0xf8100000, which is -k and was absent)
        for v in ((-k) & 0xFFFFFFFF, (-k - 1) & 0xFFFFFFFF,
                  (-k + 1) & 0xFFFFFFFF, (~k) & 0xFFFFFFFF,
                  (k >> 1), (k << 1) & 0xFFFFFFFF,
                  k | 0x80000000, k & 0x7FFFFFFF):
            pool.append(v)
    seen = []
    for v in pool:
        if v not in seen:
            seen.append(v)
    return seen


def solve_values(kind, cc, want_taken, k, drv_chain=()):
    """Ordered satisfying values for the *source* of a tested
    operand: forward-evaluate the pool through the derivation
    chain and keep values whose condition outcome matches."""
    if k is None:
        return []
    out = []
    for v in value_pool(k):
        t = v
        for op, imm in drv_chain:
            t = apply_drv(t, op, imm)
        r = cond_true(cc, kind, t, k)
        if r is not None and r == want_taken:
            out.append(v)
    return out


def channels_for(av, objai, layout):
    """Map a tested abstract value to assignment channels.
    Returns list of channel keys:
      ('arg', r) ('poke', addr, size) ('seed', root, path, off,
      size) ('plan', target) ('const', v) ('none', reason)"""
    if av[0] == "fld":
        _f, root, path, off = av
        size = objai.access.get((root, path), {}).get(
            off, (4, set()))[0]
        if root[0] == "addr" and path == ():
            a = root[1]
            if RAM_LO <= a < RAM_HI or \
                    VMA_SCRATCH <= a < VMA_SCRATCH + 0x10000:
                return [("poke", a + off, size)]
            return [("none", f"field of fixed address {a:#x} "
                             f"(read-only range)")]
        if layout is not None and (root, path) in layout.nodes:
            return [("seed", root, path, off, size)]
        if root[0] == "arg":
            return [("none", "field of an object the seed graph "
                             "did not reach")]
        return [("none", f"field of unseedable root {root!r}")]
    if av[0] == "call":
        return [("plan", av[1])]
    if av[0] == "arg":
        return [("arg", av[1])]
    if av[0] == "const":
        return [("const", av[1])]
    if av[0] == "drv":
        return channels_for(av[1], objai, layout)
    return [("none", f"provenance {av[0]} not steerable")]


def drv_chain_of(av):
    chain = []
    while av[0] == "drv":
        chain.append((av[2], av[3]))
        av = av[1]
    return chain, av


# ------------------------------------------------------------ worker

SWAP_CC = {1: 1, 2: 2, 3: 4, 4: 3, 5: 6, 6: 5, 7: 7, 8: 8,
           9: 10, 10: 9, 11: 12, 12: 11, 13: 14, 14: 13}


def eval_with(av, v):
    """Forward-evaluate AV `av` with its base source set to v."""
    chain, _base = drv_chain_of(av)
    t = v & 0xFFFFFFFF
    for op, imm in chain:
        t = apply_drv(t, op, imm)
    return t


def combine2(op, va, vb, sh):
    if op == "orr-lsl":
        return (va | ((vb << sh) & 0xFFFFFFFF)) & 0xFFFFFFFF
    if op == "add-lsl":
        return (va + ((vb << sh) & 0xFFFFFFFF)) & 0xFFFFFFFF
    return va


def av_options(av, kind, cc, want, k, objai, layout, heads,
               notes):
    """Assignment options making the tested AV `av` satisfy
    cond(kind, cc, value(av), k) == want. Handles single-source
    chains, drv2 two-source combinations (joint enumeration),
    and seed-bound roots."""
    opts = []
    chain, base = drv_chain_of(av)
    if base[0] == "drv2":
        _d, aa, ab, op2, sh = base
        small = [0, 1, 2, 3, 4, 5, 8, 16, 0x40, 0xFF, 0x100,
                 0x400]
        for cha in channels_for(drv_chain_of(aa)[1], objai,
                                layout):
            if cha[0] in ("const", "none"):
                continue
            for chb in channels_for(drv_chain_of(ab)[1], objai,
                                    layout):
                if chb[0] in ("const", "none"):
                    continue
                cnt = 0
                for va in small:
                    for vb in small:
                        t = combine2(op2, eval_with(aa, va),
                                     eval_with(ab, vb), sh)
                        for op, imm in chain:
                            t = apply_drv(t, op, imm)
                        r = cond_true(cc, kind, t, k)
                        if r is not None and r == want:
                            opts.append([(cha, va), (chb, vb)])
                            cnt += 1
                            if cnt >= 3:
                                break
                    if cnt >= 3:
                        break
                if opts:
                    return opts
        notes.append("two-source combination not satisfiable "
                     "in the enumerated pool")
        return opts
    for ch in channels_for(base, objai, layout):
        if ch[0] == "const":
            t = ch[1]
            for op, imm in chain:
                t = apply_drv(t, op, imm)
            r = cond_true(cc, kind, t, k)
            if r is not None and r == want:
                opts.append([])
        elif ch[0] == "none":
            notes.append(ch[1])
        else:
            hv = None
            if ch[0] == "arg":
                hv = heads.get(("arg", ch[1]))
            elif ch[0] == "plan" and ch[1] is not None:
                hv = heads.get(("call", ch[1]))
            if hv is not None:
                t = hv
                for op, imm in chain:
                    t = apply_drv(t, op, imm)
                r = cond_true(cc, kind, t, k)
                if r is not None and r == want:
                    opts.append([])
            for v in solve_values(kind, cc, want, k,
                                  chain)[:5]:
                opts.append([(ch, v)])
        if base[0] == "fld" and base[1][0] == "call":
            sz = objai.access.get((base[1], base[2]), {}).get(
                base[3], (4, set()))[0]
            pch = ("poke", base[3], sz)
            for v in solve_values(kind, cc, want, k,
                                  chain)[:3]:
                opts.append([(pch, v)])
    return opts


def flash_const(av, objai, layout):
    """If `av` is a field at a fixed flash address, its value is
    known from the image: return it, else None. (Task CP v2 —
    ROM-resident tables, e.g. the key table 0x08296754 walks,
    cannot be poked; the OTHER side of the comparison must be
    solved against the table's actual contents.)"""
    chain, base = drv_chain_of(av)
    if chain or base[0] != "fld":
        return None
    _f, root, path, off = base
    if root[0] != "addr":
        return None
    addr = root[1]
    for p in path:
        addr += p
    addr += off
    import ae2_probe as _ae2
    for wb, ws in _ae2.RAM_WINDOWS:
        if wb <= addr < wb + ws:
            return None
    sz = objai.access.get((root, path), {}).get(off, (4, set()))[0]
    o = addr - FLASH_OF_RAW0
    if o < 0 or o + sz > len(objai.img):
        return None
    return int.from_bytes(objai.img[o:o + sz], "little")


def edge_options(edge, objai, layout):
    """Solved assignment options for one path edge. Each option is
    a list of (channel, value) pairs (usually one pair; the empty
    option means the condition already holds — for a constant, or
    for a seed-bound root whose head value satisfies it)."""
    info = edge["info"]
    want = edge["taken"]
    opts = []
    notes = []
    heads = getattr(layout, "head_values", {}) if layout else {}

    def seed_option(ch, cc, kind, k, chain, expect=None):
        """If ch is a seed-bound root (arg/call) whose head value
        already satisfies the condition, the empty option.
        `expect` is the cond_true result required; for cbz/cbnz
        the caller passes a synthetic condition code that already
        folds the wanted outcome in, so expect=True there."""
        hv = None
        if ch[0] == "arg":
            hv = heads.get(("arg", ch[1]))
        elif ch[0] == "plan" and ch[1] is not None:
            hv = heads.get(("call", ch[1]))
        if hv is None:
            return False
        t = hv
        for op, imm in chain:
            t = apply_drv(t, op, imm)
        r = cond_true(cc, kind, t, k) if kind != "arith" else None
        return r is not None and r == (expect if expect is not None
                                      else want)

    if edge["kind"] in ("cbz", "cbnz"):
        cc = 1 if (edge["kind"] == "cbz") == want else 2
        for av in (info.get("oavs") or set()):
            chain, base = drv_chain_of(av)
            for ch in channels_for(base, objai, layout):
                if ch[0] == "const":
                    t = ch[1]
                    for op, imm in chain:
                        t = apply_drv(t, op, imm)
                    if cond_true(cc, "cmp", t, 0):
                        opts.append([])
                elif ch[0] == "none":
                    notes.append(ch[1])
                else:
                    if seed_option(ch, cc, "cmp", 0, chain,
                                   expect=True):
                        opts.append([])
                    for v in solve_values("cmp", cc, True, 0,
                                          chain)[:5]:
                        opts.append([(ch, v)])
        return opts, notes
    if edge["kind"] not in ("bcond", "pred"):
        return opts, notes
    flag = info.get("oflag")
    if flag is None:
        return opts, ["flags set outside analysed span"]
    cc = info.get("cc")
    kind = flag.get("kind")
    if kind == "arith":
        for av in (flag.get("avs") or set()):
            chain, base = drv_chain_of(av)
            for ch in channels_for(base, objai, layout):
                if ch[0] == "const":
                    t = ch[1]
                    for op, imm in chain:
                        t = apply_drv(t, op, imm)
                    r = arith_result(flag["op"], t, flag.get("imm"))
                    got = _cond_from_flags(
                        cc, *_arith_flags(flag["op"], t,
                                          flag.get("imm"), r))
                    if got is not None and got == want:
                        opts.append([])
                elif ch[0] == "none":
                    notes.append(ch[1])
                else:
                    vals = []
                    for v in value_pool(flag.get("imm") or 0):
                        t = v
                        for op, imm in chain:
                            t = apply_drv(t, op, imm)
                        r = arith_result(flag["op"], t,
                                         flag.get("imm"))
                        got = _cond_from_flags(
                            cc, *_arith_flags(flag["op"], t,
                                              flag.get("imm"), r))
                        if got is not None and got == want:
                            vals.append(v)
                    for v in vals[:5]:
                        opts.append([(ch, v)])
        return opts, notes
    k = flag.get("imm")

    def as_const(avs_in):
        out = set()
        for av in avs_in:
            v = flash_const(av, objai, layout)
            out.add(("const", v) if v is not None else av)
        return out

    flag_avs = as_const(flag.get("avs") or set())
    sides = [(flag_avs, cc, k)]
    avs2 = as_const(flag.get("avs2") or set())
    consts1 = [a[1] for a in flag_avs if a[0] == "const"]
    if k is None and len(consts1) == 1 and avs2:
        sides = [(avs2, SWAP_CC.get(cc), consts1[0])]
    reg_reg = k is None and len(sides) == 1 and avs2 and \
        not consts1
    for avs, use_cc, use_k in sides:
        if use_k is not None:
            for av in avs:
                opts += av_options(av, kind, use_cc, want,
                                   use_k, objai, layout, heads,
                                   notes)
        elif consts1 or [a for a in avs2 if a[0] == "const"]:
            # one side is a known constant (possibly one of
            # several merged values — e.g. successive entries of
            # a ROM table on a loop path): solve the other side
            # against each candidate constant
            done_any = [False]
            for C in consts1[:4]:
                for av2 in avs2:
                    o2 = av_options(av2, kind, SWAP_CC.get(cc),
                                    want, C, objai, layout,
                                    heads, notes)
                    if o2:
                        opts += o2
                        done_any[0] = True
            for av2 in avs2:
                if av2[0] != "const":
                    continue
                for av1 in avs:
                    o2 = av_options(av1, kind, cc, want,
                                    av2[1], objai, layout,
                                    heads, notes)
                    if o2:
                        opts += o2
                        done_any[0] = True
            if not done_any[0]:
                notes.append("known-constant side but the other "
                             "side is not steerable")
        elif reg_reg:
            # pointer-base reduction: cmp (P + X) vs (P + d)
            # over the same base pointer is a condition on the
            # derived scalar X alone (Task CP v2; 0x0829598c's
            # header-length equality is this shape)
            reduced = [False]

            def ptr_form(av):
                chain, base = drv_chain_of(av)
                extra = 0
                for op, imm in chain:
                    if op != "add":
                        return None
                    extra = (extra + imm) & 0xFFFFFFFF
                if base[0] == "pdrv":
                    pp = base[1]
                    pp = ("ptr", pp[1], pp[2],
                          (pp[3] + extra) & 0xFFFFFFFF)
                    return (pp, base[2], chain)
                if base[0] == "ptr":
                    pp = ("ptr", base[1], base[2],
                          (base[3] + extra) & 0xFFFFFFFF)
                    return (pp, None, chain)
                return None

            for av1 in avs:
                if reduced[0]:
                    break
                f1 = ptr_form(av1)
                if f1 is None:
                    continue
                for av2 in avs2:
                    f2 = ptr_form(av2)
                    if f2 is None:
                        continue
                    (p1, x1, _c1), (p2, x2, _c2) = f1, f2
                    if p1[1] != p2[1] or p1[2] != p2[2]:
                        continue
                    if x1 is not None and x2 is None:
                        o2 = av_options(x1, "cmp", cc, want,
                                        (p2[3] - p1[3]) &
                                        0xFFFFFFFF,
                                        objai, layout, heads,
                                        notes)
                        if o2:
                            opts += o2
                            reduced[0] = True
                            break
                    if x2 is not None and x1 is None:
                        o2 = av_options(x2, "cmp",
                                        SWAP_CC.get(cc), want,
                                        (p1[3] - p2[3]) &
                                        0xFFFFFFFF,
                                        objai, layout, heads,
                                        notes)
                        if o2:
                            opts += o2
                            reduced[0] = True
                            break
            if reduced[0]:
                return opts, notes
            # both operands dynamic: fix one side through its
            # channel, solve the other against the fixed value
            notes.append("reg-reg comparison solved by fixing "
                         "one side")
            done = [False]
            for av2 in avs2:
                if done[0]:
                    break
                chain2, base2 = drv_chain_of(av2)
                for ch2 in channels_for(base2, objai, layout):
                    if ch2[0] in ("const", "none"):
                        continue
                    for av1 in avs:
                        chain1, base1 = drv_chain_of(av1)
                        for ch1 in channels_for(base1, objai,
                                                layout):
                            if ch1[0] in ("const", "none"):
                                continue
                            cnt = 0
                            for fixed in (0, 1, 2, 4, 0x14,
                                          0x100):
                                for v1 in solve_values(
                                        kind, cc, want, fixed,
                                        chain1)[:2]:
                                    opts.append([(ch2, fixed),
                                                 (ch1, v1)])
                                    cnt += 1
                                if cnt >= 6:
                                    break
                            if opts:
                                done[0] = True
                                break
                        if done[0]:
                            break
                    if done[0]:
                        break
        else:
            notes.append("comparison against a non-constant "
                         "register (reg-reg) — not directly "
                         "solvable")
    return opts, notes


def assemble(edges, chosen, seed_ctx):
    """Combine the chosen per-edge options into one
    (plan, overrides, pokes) — or (None, conflict) when two
    edges demand conflicting values on the same channel (the
    combination is invalid, not merely failing). conflict is
    (earlier_edge_idx, later_edge_idx, channel description) and
    drives conflict-directed backjumping in the search (Task
    CQ). Seed-channel assignments are collected first and the
    seed re-emitted with them; solver steering of a seed-bound
    callee goes to occurrence keys so the seed binding survives
    for other occurrences."""
    field_values = {}
    fv_edge = {}
    per_edge = []
    for edge, oi in zip(edges, chosen):
        opts = edge["options"]
        per_edge.append(opts[oi] if oi < len(opts) else [])
    for ei, assigns in enumerate(per_edge):
        for ch, v in assigns:
            if ch[0] == "seed":
                key = (ch[1], ch[2], ch[3])
                if key in field_values and \
                        field_values[key] != v:
                    return None, (fv_edge[key], ei,
                                  f"seed {key}")
                field_values[key] = v
                fv_edge[key] = ei
    ov, pokes, plan_bt = {}, [], {}
    seed_targets = set()
    if seed_ctx is not None:
        ov, pokes, plan_bt, _d = seed_ctx.emit(
            chain_len=2, fill="zero", field_values=field_values)
        plan_bt = dict(plan_bt)
        seed_targets = set(plan_bt)
    byte_map = {}
    for a, data in pokes:
        for i, b in enumerate(data):
            byte_map[a + i] = b
    plan_bk = {}
    plan_counts = {}
    plan_default = [None]
    plan_default_edge = [None]
    arg_seen = {}
    arg_edge = {}
    solver_bytes = {}
    byte_edge = {}
    for ei, assigns in enumerate(per_edge):
        for ch, v in assigns:
            if ch[0] == "arg":
                if ch[1] in arg_seen and arg_seen[ch[1]] != v:
                    return None, (arg_edge[ch[1]], ei,
                                  f"arg r{ch[1]}")
                arg_seen[ch[1]] = v
                arg_edge[ch[1]] = ei
                ov[ch[1]] = v
            elif ch[0] == "poke":
                _p, addr, size = ch
                for i in range(size):
                    nb = (v >> (8 * i)) & 0xFF
                    # solver pokes refine seed-emitted bytes
                    # freely, but two solver pokes disagreeing
                    # on a byte invalidate the combination
                    if addr + i in solver_bytes and \
                            solver_bytes[addr + i] != nb:
                        return None, (byte_edge[addr + i], ei,
                                      f"poke {addr + i:#x}")
                    solver_bytes[addr + i] = nb
                    byte_edge[addr + i] = ei
                    byte_map[addr + i] = nb
            elif ch[0] == "plan":
                t = ch[1]
                if t is None:
                    if plan_default[0] is not None and \
                            plan_default[0] != v:
                        return None, (plan_default_edge[0], ei,
                                      "plan default")
                    plan_default[0] = v
                    plan_default_edge[0] = ei
                    continue
                n = plan_counts.get(t, 0)
                plan_counts[t] = n + 1
                if t in seed_targets:
                    if plan_bt.get(t) != v:
                        plan_bk[(t, n)] = v
                elif n == 0:
                    if t in plan_bt and plan_bt[t] != v:
                        plan_bk[(t, 0)] = v
                    else:
                        plan_bt[t] = v
                else:
                    if plan_bt.get(t) != v:
                        plan_bk[(t, n)] = v
    pokes_out = []
    if byte_map:
        addrs = sorted(byte_map)
        start = prev = addrs[0]
        buf = [byte_map[start]]
        for a in addrs[1:]:
            if a == prev + 1:
                buf.append(byte_map[a])
            else:
                pokes_out.append((start, bytes(buf)))
                start = a
                buf = [byte_map[a]]
            prev = a
        pokes_out.append((start, bytes(buf)))
    plan = Plan(by_target=plan_bt, by_key=plan_bk,
                default=plan_default[0], label="cp-solved")
    return (plan, ov, tuple(pokes_out)), None


def _hard_assigns(opt):
    """channel-key -> value for the channels whose agreement
    assemble() enforces: argument registers, solver pokes
    (exact address+size key; byte-overlap refinement stays
    with assemble) and seed fields. `bad` marks an option that
    contradicts itself on one channel."""
    out = {}
    bad = False
    for ch, v in opt:
        if ch[0] == "arg":
            key = ("arg", ch[1])
        elif ch[0] == "poke":
            key = ("poke", ch[1], ch[2])
        elif ch[0] == "seed":
            key = ("seed", ch[1], ch[2], ch[3])
        else:
            continue
        if key in out and out[key] != v:
            bad = True
        out[key] = v
    return out, bad


def propagate(cond_edges, stats):
    """Arc consistency over the per-edge options (Task CQ):
    an option is dead when some channel value it demands is
    one no option of another edge sharing that channel can
    agree with (an edge that never assigns the channel agrees
    with everything). Dead options are removed in place;
    returns False when some edge loses all its options.
    Soundness is unaffected: assemble() still validates every
    combination the search actually tries — propagation only
    prunes combinations assemble() would have rejected, and
    conflict-directed backjumping (in attempt_path) skips the
    rest of the rejected combinations instead of re-trying
    them one odometer step at a time."""
    changed = True
    while changed:
        changed = False
        for ei, e in enumerate(cond_edges):
            keep = []
            for opt in e["options"]:
                ha, bad = _hard_assigns(opt)
                if bad:
                    stats["self_conflict"] += 1
                    changed = True
                    continue
                dead = False
                for key, v in ha.items():
                    for ej, e2 in enumerate(cond_edges):
                        if ej == ei:
                            continue
                        vals = set()
                        abstains = False
                        for opt2 in e2["options"]:
                            ha2, _b = _hard_assigns(opt2)
                            if key in ha2:
                                vals.add(ha2[key])
                            else:
                                abstains = True
                        if not abstains and vals and \
                                v not in vals:
                            dead = True
                            break
                    if dead:
                        break
                if dead:
                    stats["pruned"] += 1
                    changed = True
                else:
                    keep.append(opt)
            e["options"] = keep
            if not keep:
                return False
    return True


def enum_paths(fn, target, max_paths=4, max_len=18):
    """Distinct CFG paths entry -> target: simple paths first
    (shortest first), then paths with exactly one block repeated
    once — one loop unroll. List walks reach their exit-gated
    blocks only after an iteration has run (Task CP v2: the
    shortest path to 0x0827cd28's tail block skips the loop body
    that sets the flag the tail tests, and 0x0829598c has two
    simple routes whose conditions are jointly satisfiable on
    only one of them)."""
    results = []
    budget = [20000]

    def dfs(b, path, counts, repeats_used):
        if len(results) >= max_paths * 2 or len(path) > max_len \
                or budget[0] <= 0:
            return
        budget[0] -= 1
        if b == target:
            results.append((1 if repeats_used else 0, list(path)))
            return
        for s in fn.successors(fn.blocks[b]):
            c = counts.get(s, 0)
            if c == 0:
                counts[s] = 1
                path.append(s)
                dfs(s, path, counts, repeats_used)
                path.pop()
                counts[s] = 0
            elif c == 1 and not repeats_used:
                counts[s] = 2
                path.append(s)
                dfs(s, path, counts, True)
                path.pop()
                counts[s] = 1

    dfs(fn.addr, [fn.addr], {fn.addr: 1}, False)
    results.sort(key=lambda t: (t[0], len(t[1])))
    out = []
    seen = set()
    for _r, pth in results:
        key = tuple(pth)
        if key not in seen:
            seen.add(key)
            out.append(pth)
        if len(out) >= max_paths:
            break
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("addr")
    ap.add_argument("--merged", default="cwork/results-band2.json")
    ap.add_argument("--baseline-uncovered", required=True)
    # Task CQ search caps (defaults reproduce Task CP exactly,
    # except that propagation/backjumping are new machinery and
    # run unless disabled)
    ap.add_argument("--paths", type=int, default=4)
    ap.add_argument("--pathlen", type=int, default=18)
    ap.add_argument("--max-iter", type=int, default=90)
    ap.add_argument("--budget", type=int, default=850)
    ap.add_argument("--no-propagate", dest="propagate",
                    action="store_false", default=True)
    # Task EQ: emit the contributing (coverage-adding) case
    # specs in replayable form. CQ consumed them in-process
    # only, which is why the later builder chain could not
    # replay this corpus; the dump is the corpus.
    ap.add_argument("--dump-cases", default=None)
    args = ap.parse_args()
    addr_s = args.addr
    addr = int(addr_s, 16)
    merged = json.loads((DECOMP / args.merged).read_text())
    rec = merged["functions"][addr_s]
    size = rec["size"]
    img = IMAGE.read_bytes()
    orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
    cand = sr.build_candidate(rec)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, size, md)
    all_blocks = set(fn.blocks)
    bu = json.loads(Path(args.baseline_uncovered).read_text())
    baseline_unc = {int(b, 16) for b in bu.get(addr_s, [])}
    covered = set(all_blocks) - set(baseline_unc)

    analysis = sr.Analysis(fn, img)
    _specs, gating = sr.directed_specs(fn, analysis, baseline_unc)
    objai = ObjAI(fn, img)
    layout = SeedLayout(objai) if objai.access else None
    if layout is not None and not layout.has_objects():
        layout = None
    if layout is not None:
        _ov, _pk, _pbt, _desc = layout.emit(chain_len=2,
                                            fill="zero")
        layout.head_values = {("arg", r): v for r, v in
                              _ov.items()}
        layout.head_values.update({("call", t): v for t, v in
                                   _pbt.items()})

    cases = sr.full_cases(addr)
    base_idx = [0, 1, 2, 3, 5, 8, 13, 21, 34, 55, 96, 100,
                140, 200, 260, 320]
    bases = [(bi, cases[bi][0], cases[bi][1]) for bi in base_idx]

    contributing = []
    runs_cov = [0]
    budget_cov = [args.budget]
    run_errors = []

    def cov_run(bi, regs, zr, plan, ov, pokes):
        if runs_cov[0] >= budget_cov[0]:
            return set()
        r2 = list(regs)
        for r, v in ov.items():
            r2[r] = v
        hit = set()
        scratch = sr.scratch_for(bi, zr)
        try:
            sr.run_steered(orig, addr, r2, scratch, bi, zr, plan,
                           pokes, hit, callees=fn.ext_calls)
        except Exception as e:
            # A poke/seed write to an address the harness does
            # not map (e.g. a fixed-address peripheral field
            # channelled as a poke) raises out of Unicorn; that
            # run simply yields no coverage — it must not kill
            # the worker (Task CQ: 0x0830603e died this way).
            run_errors.append(f"cov case {bi}: {e!r}")
            runs_cov[0] += 1
            return set()
        runs_cov[0] += 1
        got = set()
        for b, blk in fn.blocks.items():
            bend = blk[-1].address + blk[-1].size
            if any(b <= h < bend for h in hit):
                got.add(b)
        new = got - covered
        if new:
            contributing.append((bi, plan, ov, tuple(pokes)))
        covered.update(got)
        return got

    seed_descs = []
    # Phase S: valid-object seeds, identity plan
    if layout is not None:
        for chain_len in (2, 3, 1):
            if covered >= all_blocks:
                break
            for fill in ("zero", "seq"):
                if covered >= all_blocks:
                    break
                ov, pk, pbt, desc = layout.emit(chain_len, fill)
                seed_descs.append(desc)
                plan = Plan(by_target=pbt,
                            label=f"seed cl{chain_len} {fill}")
                for bi, regs, zr in bases[:4]:
                    cov_run(bi, regs, zr, plan, ov, tuple(pk))

    # Phase X: combination-aware directed search
    solver_notes = {}
    cq_stats = {"pruned": 0, "self_conflict": 0, "conflicts": 0,
                "backjumps": 0}

    def solve_block(u, use_seed):
        paths = enum_paths(fn, u, args.paths, args.pathlen)
        if not paths:
            solver_notes[u] = "no CFG path from entry"
            return False
        for path in paths:
            if runs_cov[0] >= budget_cov[0]:
                break
            if attempt_path(path, use_seed):
                return True
        return False

    def attempt_path(path, use_seed):
        u = path[-1]
        edges = []
        for bi2 in range(len(path) - 1):
            b, s = path[bi2], path[bi2 + 1]
            info = objai.branch_info.get(b, {})
            kind = info.get("kind")
            if kind in ("cbz", "cbnz"):
                edges.append({"block": b, "kind": kind,
                              "info": info,
                              "taken": s == info["target"]})
            elif kind == "bcond":
                edges.append({"block": b, "kind": "bcond",
                              "info": info,
                              "taken": s == info["target"]})
            else:
                edges.append({"block": b, "kind": "other",
                              "info": info, "taken": True})
            pred = objai.pred_info.get(b)
            if pred is not None:
                edges.append({"block": b, "kind": "pred",
                              "info": {"oflag": pred["oflag"],
                                       "cc": pred["cc"]},
                              "taken": True})
        for e in edges:
            if e["kind"] == "other":
                e["options"] = [[]]
        cond_edges = [e for e in edges if e["kind"] != "other"]
        if not cond_edges:
            solver_notes[u] = "unconditional path (entry " \
                              "conditions only)"
            return False
        for e in cond_edges:
            opts, notes = edge_options(e, objai, layout)
            # dedupe identical options (several abstract values
            # can yield the same concrete assignment)
            seen_o = set()
            ded = []
            for opt in opts:
                k = repr(sorted((repr(c), v) for c, v in opt))
                if k not in seen_o:
                    seen_o.add(k)
                    ded.append(opt)
            e["options"] = ded
            e["notes"] = notes
        if any(not e["options"] for e in cond_edges):
            bad = [e for e in cond_edges if not e["options"]]
            solver_notes[u] = "; ".join(
                f"edge {e['block']:#x}: " +
                ("; ".join(e["notes"]) or "no satisfying assignment")
                for e in bad)
            return False
        if args.propagate and not propagate(cond_edges, cq_stats):
            bad = [e for e in cond_edges if not e["options"]]
            solver_notes[u] = (
                "channel-sharing propagation emptied edge(s) " +
                ", ".join(f"{e['block']:#x}" for e in bad) +
                ": no jointly consistent option set")
            return False
        seed_ctx = layout if use_seed else None
        chosen = [0] * len(edges)
        max_iter = args.max_iter
        last_diverge = None
        for it_no in range(max_iter):
            if runs_cov[0] >= budget_cov[0]:
                break
            assembled, conflict = assemble(edges, chosen, seed_ctx)
            if assembled is None:
                # Conflicting channel assignments: the
                # combination is invalid. Conflict-directed
                # backjumping (Task CQ): advance the odometer at
                # the LATER of the two conflicting edges and
                # reset deeper choices — every combination that
                # keeps both conflicting options is invalid, so
                # chronological backtracking burns iterations
                # (and, through fake divergences, base-case
                # rotations) re-trying them one at a time.
                cq_stats["conflicts"] += 1
                if conflict is not None:
                    last_diverge = edges[conflict[1]]["block"]
                j = conflict[1] if conflict is not None \
                    else len(edges) - 1
                advanced = False
                while j >= 0:
                    if edges[j]["kind"] == "other":
                        j -= 1
                        continue
                    if chosen[j] + 1 < len(edges[j]["options"]):
                        chosen[j] += 1
                        for k2 in range(j + 1, len(edges)):
                            chosen[k2] = 0
                        advanced = True
                        break
                    chosen[j] = 0
                    j -= 1
                if not advanced:
                    solver_notes[u] = (
                        f"combination space exhausted "
                        f"({max_iter} cap not reached); last "
                        f"conflict on "
                        f"{conflict[2] if conflict else '?'}")
                    return False
                cq_stats["backjumps"] += 1
                continue
            plan, ov, pk = assembled
            # rotate the base case: the combination is the
            # search variable, but uncontrolled environment
            # (base-case registers/memory) can also gate a
            # path, so successive combinations are tried
            # under successive base cases
            bi, regs, zr = bases[it_no % 3]
            got = cov_run(bi, regs, zr, plan, ov, pk)
            if u in got:
                for cx in (1, 2):
                    bi, regs, zr = bases[cx]
                    cov_run(bi, regs, zr, plan, ov, pk)
                solver_notes[u] = (
                    f"solved as a unit: " +
                    "; ".join(
                        f"{e['block']:#x} opt{chosen[i]}"
                        for i, e in enumerate(edges)
                        if e["kind"] != "other"))
                return True
            # divergence: longest path prefix this run traversed
            pref = 0
            for b in path:
                if b in got:
                    pref += 1
                else:
                    break
            d = min(pref, len(edges) - 1) if edges else 0
            last_diverge = path[d] if d < len(path) else u
            # odometer advance from the diverging edge backwards
            j = d
            while j >= 0:
                if edges[j]["kind"] == "other":
                    j -= 1
                    continue
                if chosen[j] + 1 < len(edges[j]["options"]):
                    chosen[j] += 1
                    break
                chosen[j] = 0
                j -= 1
            if j < 0:
                solver_notes[u] = (
                    f"combination space exhausted "
                    f"({max_iter} cap not reached); diverging edge "
                    f"at {last_diverge:#x}")
                return False
        solver_notes[u] = (f"combination search hit the run "
                           f"budget; last divergence at "
                           f"{last_diverge:#x}" if last_diverge
                           else "budget exhausted")
        return False

    if covered < all_blocks:
        for u in sorted(all_blocks - covered):
            if covered >= all_blocks or \
                    runs_cov[0] >= budget_cov[0]:
                break
            if layout is not None:
                solve_block(u, True)
            if u not in covered:
                solve_block(u, False)

    # Phase G: generic plans (CA fallback, reduced)
    if covered < all_blocks:
        generic = []
        for v in POOL:
            generic.append(Plan(by_target={}, default=v,
                                label=f"const {v:#x}"))
        rng = random.Random(addr ^ 0xCA)
        targets = sorted(fn.ext_calls)
        for kk in range(12):
            bt = {t: rng.choice(POOL) for t in targets}
            generic.append(Plan(by_target=bt,
                                label=f"rand targets {kk}"))
        for plan in generic:
            if covered >= all_blocks or \
                    runs_cov[0] >= budget_cov[0]:
                break
            for bi, regs, zr in bases[:3]:
                cov_run(bi, regs, zr, plan, {}, ())
                if covered >= all_blocks:
                    break

    uncovered = sorted(all_blocks - covered)
    result = {"address": addr_s, "symbol": rec["symbol"],
              "machinery": ["valid-object seeds",
                            "combination-aware directed search",
                            "stk valid-object seeds",
                            "channel-sharing constraint "
                            "propagation",
                            "conflict-directed backjumping"],
              "cq_stats": dict(cq_stats),
              "cq_caps": {"paths": args.paths,
                          "pathlen": args.pathlen,
                          "max_iter": args.max_iter,
                          "budget": args.budget},
              "blocks_total": len(all_blocks),
              "baseline_uncovered": [f"{b:#x}" for b in
                                     sorted(baseline_unc)],
              "uncovered_after": [f"{b:#x}" for b in uncovered],
              "gating": {f"{b:#x}": gating.get(b, "")
                         for b in sorted(baseline_unc)},
              "solver": {f"{b:#x}": solver_notes.get(b, "")
                         for b in sorted(baseline_unc)},
              "seeds": seed_descs,
              "coverage_runs": runs_cov[0],
              "run_errors": run_errors[:8],
              "contributing": len(contributing)}

    # Phase D: steered differential (Task CA discipline)
    rv = rec.get("returns_value", True)
    diff_runs = [0]
    diff_compared = [0]
    diff_fail = [None]
    diff_specs = list(contributing[:24])
    for bi, regs, zr in bases[:6]:
        diff_specs.append((bi, IDENTITY, {}, ()))
    if layout is not None:
        # Task CQ: the seed plans themselves are primary
        # differential cases, not top-up filler. A Task CQ
        # re-test of 0x08274a30 exposed why: one worker run
        # promoted it on contributing/identity cases alone
        # while another run's top-up reached a seed case
        # (cl2, seq fill) on which orig and candidate diverged
        # — case selection must not decide the verdict, so
        # every seed shape Phase S uses is always compared.
        for chain_len in (2, 3, 1):
            for fill in ("zero", "seq"):
                ov, pk, pbt, _d = layout.emit(chain_len, fill)
                plan = Plan(by_target=pbt,
                            label=f"seed cl{chain_len} {fill}")
                for bi, regs, zr in bases[:4]:
                    diff_specs.append((bi, plan, ov, tuple(pk)))
    rng = random.Random(addr ^ 0xD1FF)
    targets = sorted(fn.ext_calls)
    for kk in range(8):
        bt = {t: rng.choice(POOL) for t in targets}
        bi, regs, zr = bases[kk % len(bases)]
        diff_specs.append((bi, Plan(by_target=bt,
                                    label=f"diff rand {kk}"),
                           {}, ()))
    seen = set()
    caveat_deltas = set()
    caveat_cases = [0]

    def diff_one(bi, plan, ov, pokes):
        key = (bi, plan.label, tuple(sorted(ov.items())),
               tuple(pokes))
        if key in seen:
            return True
        seen.add(key)
        regs, zr = cases[bi]
        r2 = list(regs)
        for r, v in ov.items():
            r2[r] = v
        scratch = sr.scratch_for(bi, zr)
        try:
            o, oerr, _i = sr.run_steered(orig, addr, r2, scratch,
                                         bi, zr, plan, pokes,
                                         callees=fn.ext_calls)
        except Exception as e:
            # unmapped poke/seed write (see cov_run): the case
            # is unusable, not a divergence
            run_errors.append(f"diff case {bi}: {e!r}")
            diff_runs[0] += 1
            return True
        diff_runs[0] += 1
        if o is None:
            return True
        try:
            c, cerr, _i = sr.run_steered(cand, addr, r2, scratch,
                                         bi, zr, plan, pokes,
                                         callees=fn.ext_calls)
        except Exception as e:
            run_errors.append(f"diff case {bi} (cand): {e!r}")
            return True
        if c is None:
            diff_fail[0] = (f"candidate {cerr} where original "
                            f"completed (case {bi}, plan "
                            f"{plan.label})")
            return False
        kind, detail = sr.classify(o, c, rv)
        if kind == "pass":
            diff_compared[0] += 1
            return True
        if kind == "caveat":
            # Task LF: the frame-address caveat acceptance is
            # closed (JR/LD treatment). Normal mode: a
            # caveat-shaped divergence FAILs like any other
            # divergence and is NOT counted as agreement.
            # Research mode (CP_RECOVERY_CAVEAT_RESEARCH=1):
            # the case is recorded as a diagnosis only, logged
            # loudly, and the run's verdict is forced
            # inconclusive below, so it can never stand.
            delta = o[0][0] - c[0][0]
            caveat_deltas.add(delta)
            caveat_cases[0] += 1
            if CAVEAT_RESEARCH:
                print(f"[LF] CAVEAT RESEARCH MODE: {addr_s} "
                      f"case {bi} plan {plan.label}: "
                      f"frame-address divergence (delta "
                      f"{delta:#x}) accepted for diagnosis "
                      f"only; NOT a standing; the normal-mode "
                      f"verdict is FAIL", file=sys.stderr)
                return True
            diff_fail[0] = (
                f"case {bi} plan {plan.label}: frame-address "
                f"divergence (r0 is a stack-window address on "
                f"both sides, constant-delta class, delta "
                f"{delta:#x}); the frame-address caveat "
                f"acceptance is closed (Task LF) "
                f"(orig r0=0x{o[0][0]:08X} "
                f"cand r0=0x{c[0][0]:08X})")
            return False
        diff_fail[0] = (f"case {bi} plan {plan.label}: {detail} "
                        f"(orig r0=0x{o[0][0]:08X} "
                        f"cand r0=0x{c[0][0]:08X})")
        return False

    for bi, plan, ov, pokes in diff_specs:
        if not diff_one(bi, plan, ov, pokes):
            break
    if diff_fail[0] is None and diff_compared[0] < 6:
        extra = []
        for bi, regs, zr in bases[6:16]:
            extra.append((bi, IDENTITY, {}, ()))
        if layout is not None:
            ov, pk, pbt, _d = layout.emit(2, "zero")
            plan = Plan(by_target=pbt, label="seed diff")
            for bi, regs, zr in bases[:4]:
                extra.append((bi, plan, ov, tuple(pk)))
        for v in (0, 1, 0xFFFFFFFF):
            for bi, regs, zr in bases[:4]:
                extra.append((bi, Plan(by_target={}, default=v,
                                       label=f"diff const {v:#x}"),
                              {}, ()))
        rng2 = random.Random(addr ^ 0xD1FF2)
        for kk in range(12):
            bt = {t: rng2.choice(POOL) for t in targets}
            bi, regs, zr = bases[kk % len(bases)]
            extra.append((bi, Plan(by_target=bt,
                                   label=f"diff rand x{kk}"),
                          {}, ()))
        for bi, plan, ov, pokes in extra:
            if diff_compared[0] >= 10:
                break
            if not diff_one(bi, plan, ov, pokes):
                break
    frame_delta = None
    if caveat_cases[0] and len(caveat_deltas) == 1:
        frame_delta = caveat_deltas.pop()
    elif caveat_cases[0]:
        diff_fail[0] = (diff_fail[0] or
                        "frame-address divergences with "
                        "non-constant deltas: "
                        f"{sorted(caveat_deltas)}")
    if args.dump_cases:
        specs = []
        seen_spec = set()
        for bi, plan, ov, pokes in contributing:
            spec = {"bi": bi, "plan": plan.describe(),
                    "ov": {str(r): v for r, v in ov.items()},
                    "pokes": [[a, bytes(b).hex()]
                              for a, b in pokes]}
            k = json.dumps(spec, sort_keys=True)
            if k not in seen_spec:
                seen_spec.add(k)
                specs.append(spec)
        Path(args.dump_cases).write_text(json.dumps(
            {"address": addr_s, "caps": result["cq_caps"],
             "specs": specs}, indent=1) + "\n")
    result["diff_runs"] = diff_runs[0]
    result["diff_compared"] = diff_compared[0]
    result["diff_caveat_cases"] = caveat_cases[0]
    result["frame_delta"] = frame_delta
    result["diff_fail"] = diff_fail[0]
    if not uncovered and diff_fail[0] is None and \
            diff_compared[0] >= 6:
        result["verdict"] = "recovered C-semantic"
    elif diff_fail[0] is not None:
        result["verdict"] = "stays asm: steered differential FAIL"
    else:
        result["verdict"] = "stays asm: coverage incomplete"
    if CAVEAT_RESEARCH and caveat_cases[0]:
        # Task LF: a research-mode run that accepted any
        # caveat case is a diagnosis, never a standing.
        result["verdict"] = ("inconclusive: caveat research "
                              "(not a standing)")
        result["caveat_research"] = True
    print(json.dumps(result))


if __name__ == "__main__":
    main()
