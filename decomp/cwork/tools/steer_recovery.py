#!/usr/bin/env python3
"""steer_recovery — Task CA coverage-recovery worker (one function).

Task AR left 45 tranche-2 functions as coverage downgrades: the C
candidate passed the differential everywhere the harness exercised
it, but >=1 basic block of the original never ran under the case
set, and a pass without coverage is not a proof. AR's named route:
most unexercised blocks sit behind branches on a callee's return
value, which the callee-stub model pins to whatever r0 held at the
call. This worker steers callee returns deliberately:

  * a steered runner (ae2._run_vma twin) whose code hook, on any
    exit from the function span, writes a planned value into r0
    before resuming at LR. Plans key on (callee target, occurrence)
    — candidates call the same absolute ext_<addr> targets as the
    original, so one plan drives both sides of the differential
    symmetrically. The runner also carries the top-page guard
    diagnosed in Task CA (demand-mapping the page at 0xFFFFF000 —
    reached via NULL-derived stores — corrupts Unicorn 2.1.4 and
    segfaults the process; the guard makes the access fault like
    any other unmapped access, ending the run as a non-completing
    case; on hardware that range is system space, never RAM).
  * a static provenance analysis (register tags: call-site / arg /
    memory-load / const) that walks a CFG path to each uncovered
    block and proposes steering values, argument overrides, or
    initial-memory pokes for the branches on that path;
  * generic plans (constant / cycling / seeded-random returns) and
    a hill-climbing combination pass as fallback.

Re-adjudication discipline (AE2, unchanged): promotion requires
(1) full basic-block coverage of the ORIGINAL over the union of
the AR 328-case set (recorded) and this worker's steered runs, and
(2) differential agreement under steering: every steered case that
contributed coverage, plus identity-plan and random-plan sets,
run on both original and candidate with identical plans/pokes and
compared on the AAPCS-observable state (r0 when the function
returns a value, r4-r11, SP, non-stack memory).

The frame-address caveat this worker once recognised in its
Phase D differential (a sole r0 divergence at a constant
orig-cand delta counted as agreement — the same acceptance
cp_recovery.py carried) is CLOSED (Task LF, the JR/LD
treatment): in normal mode a caveat-shaped divergence is a
steered differential FAIL. It survives only behind the explicit
research flag STEER_RECOVERY_CAVEAT_RESEARCH=1, for diagnosis:
each accepted case logs loudly to stderr and a run that used it
is downgraded to an inconclusive verdict that can never be
written as a standing. classify() still labels the shape; the
acceptance is what is gone.

Usage: steer_recovery.py <addr-hex> [--out <json>]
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

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402
from capstone.arm import ARM_OP_REG, ARM_OP_IMM, ARM_OP_MEM  # noqa: E402

IMAGE = cprobe.IMAGE
FLASH_OF_RAW0 = cprobe.FLASH_OF_RAW0

# Task LF: the frame-address caveat acceptance is closed. The
# research flag exists for diagnosis only; a run that sets it
# can never produce a "recovered C-semantic" verdict (see the
# Phase D verdict block).
CAVEAT_RESEARCH = os.environ.get(
    "STEER_RECOVERY_CAVEAT_RESEARCH") == "1"

VMA_STACK = ae2.VMA_STACK
VMA_SCRATCH = ae2.VMA_SCRATCH
VMA_SENTINEL = ae2.VMA_SENTINEL
PAGE = ae2.PAGE

POOL = [0, 1, 2, 3, 4, 5, 8, 16, 0x20, 0x40, 0x100, 0x400,
        0xFFFFFFFF, 0xFFFFFFFE, 0x80000000, 0x7FFFFFFF,
        0x03FFFFFA, 0x03FFFFFB]


# ---------------------------------------------------------------- cases

def full_cases(addr):
    """coverage_recovery.full_cases, verbatim (the AR 328-case set)."""
    rng_master = random.Random(addr ^ 0xC0FFEE)
    cases = []
    for case in range(96):
        rng = random.Random(rng_master.randrange(1 << 30) + case)
        zero_ram = (case % 4 == 3)
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = VMA_SCRATCH + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x1000))
        cases.append((regs, zero_ram))
    sweep = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 16, 20, 24, 32,
             48, 64, 100, 127, 128, 200, 255, 256, 512, 1024,
             0x7FFFFFFF, 0x80000000, 0xFFFFFFFF]
    for r in range(4):
        for v in sweep:
            regs = [VMA_SCRATCH + 0x100 + 4 * k for k in range(4)] + \
                [0] * 9
            regs[r] = v
            cases.append((regs, False))
            regs2 = [0, 0, 0, 0] + [0] * 9
            regs2[r] = v
            cases.append((regs2, True))
    return cases


def scratch_for(case_idx, zero_ram):
    rng = random.Random(case_idx * 7919)
    # NOTE: block_coverage seeds scratch with Random(idx*7919 + addr);
    # the seed only varies initial scratch bytes, so the worker uses
    # its own per-case seed — the input space is the same family.
    if zero_ram:
        return b"\x00" * 0x10000
    return bytes(rng.randrange(256) for _ in range(4096)) + \
        b"\x00" * (0x10000 - 4096)


# ---------------------------------------------------------------- runner

class Plan:
    """A callee-return steering plan. A plan is a model of callee
    behaviour, so it may only depend on the callee's identity and
    its own call count — never on the global exit index (original
    and candidate may legitimately differ in exit sequence, e.g. a
    tail branch the original makes and the candidate's epilogue
    doesn't; index-keyed plans misalign there and manufacture
    divergences — observed on 0x08295ff8 during Task CA).

    by_key: {(target, occurrence): value}; by_target: {target:
    value}; default: value or None (= identity, unsteered)."""

    def __init__(self, by_key=None, by_target=None, default=None,
                 label=""):
        self.by_key = by_key or {}
        self.by_target = by_target or {}
        self.default = default
        self.label = label

    def resolve(self, target, occ):
        if (target, occ) in self.by_key:
            return self.by_key[(target, occ)]
        if target in self.by_target:
            return self.by_target[target]
        return self.default

    def describe(self):
        return {"label": self.label,
                "by_key": {f"{t:#x}@{o}": v for (t, o), v in
                           self.by_key.items()},
                "by_target": {f"{t:#x}": v for t, v in
                              self.by_target.items()},
                "default": self.default}


IDENTITY = Plan(label="identity")


def run_steered(code, addr, regs_in, scratch_in, case_idx, zero_ram,
                plan, pokes=(), hit=None, callees=frozenset()):
    """ae2._run_vma twin with callee-return steering, initial-memory
    pokes and the top-page guard. Returns (state, err, info) where
    state is (regs_out, sp, mem) like _run_vma, or (None, err, info)
    when the run does not complete."""
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                         UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                         UC_MEM_FETCH_UNMAPPED, UC_MEM_READ_UNMAPPED,
                         UC_MEM_WRITE_UNMAPPED, UcError)
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3,
                                   UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7,
                                   UC_ARM_REG_R8, UC_ARM_REG_R9,
                                   UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12, UC_ARM_REG_SP,
                                   UC_ARM_REG_LR, UC_ARM_REG_PC)
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    img = IMAGE.read_bytes()
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(FLASH_OF_RAW0, img)
    uc.mem_write(addr, code)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_map(wbase, wsize)
        uc.mem_write(wbase, b"\x00" * wsize if zero_ram
                     else ae2._seeded_window(wbase, wsize, case_idx))
    uc.mem_map(VMA_STACK, 0x10000)
    uc.mem_map(VMA_SCRATCH, 0x10000)
    uc.mem_write(VMA_SCRATCH, scratch_in)
    uc.mem_map(VMA_SENTINEL, PAGE)
    uc.mem_write(VMA_SENTINEL, b"\x70\x47" * (PAGE // 2))
    for paddr, pdata in pokes:
        uc.mem_write(paddr, pdata)
    demand = {}
    info = {"exits": 0, "guard_fires": 0}

    def hook(uc, access, address, size, value, _):
        page = address & ~(PAGE - 1)
        if page >= 0xFFFFF000:
            # Task CA guard: the top page's range wraps the 32-bit
            # space; demand-mapping it corrupts Unicorn 2.1.4 (the
            # coverage-runner segfault). Fault the access instead —
            # the run ends as a non-completing case, exactly like
            # any other access the hook declines.
            info["guard_fires"] += 1
            return False
        if access == UC_MEM_FETCH_UNMAPPED:
            try:
                uc.mem_map(page, PAGE)
            except UcError:
                return False
            uc.mem_write(page, b"\x70\x47" * (PAGE // 2))
            demand[page] = "stub"
            return True
        if access in (UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED):
            try:
                uc.mem_map(page, PAGE)
            except UcError:
                return False
            uc.mem_write(page, ae2._seeded_page(page, case_idx))
            demand[page] = "data"
            return True
        return False

    uc.hook_add(UC_HOOK_MEM_INVALID, hook)
    span_lo, span_hi = addr, addr + len(code)
    occ = {}
    md_hook = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md_hook.detail = True

    def is_call_exit(lr, target):
        """True when the exit was caused by a call: the instruction
        ending at the return address (LR) decodes as bl/blx. Tail
        branches and returns keep LR pointing elsewhere (sentinel,
        or a stale return address whose preceding instruction is
        not the branch that brought us here — the imm-target check
        filters those for immediate calls)."""
        ret = lr & ~1
        off = ret - addr
        if off < 2 or off > len(code):
            return False
        for start in (off - 4, off - 2):
            if start < 0:
                continue
            got = list(md_hook.disasm(code[start:off], addr + start,
                                      count=1))
            if not got:
                continue
            i = got[0]
            if i.address + i.size != ret:
                continue
            if gen_band.base_mnemonic(i) not in ("bl", "blx"):
                continue
            if i.operands and i.operands[-1].type == ARM_OP_IMM:
                return (i.operands[-1].imm & ~1) == target
            return True
        return False

    def chook(uc, address, size, _):
        if span_lo <= address < span_hi:
            if hit is not None:
                hit.add(address)
            return
        if VMA_SENTINEL <= address < VMA_SENTINEL + PAGE:
            return
        target = address & ~1
        lr = uc.reg_read(UC_ARM_REG_LR)
        o = occ.get(target, 0)
        occ[target] = o + 1
        info["exits"] += 1
        # Steering applies at call exits: a bl/blx exit, or any
        # transfer to a target in the function's callee set (the
        # original's bl/blx targets). The callee-set clause covers
        # the sibling-call form: GCC -Os compiles a candidate's
        # final `return ext_T(...)` to a tail branch, while the
        # original makes the same call with bl — both are the same
        # semantic call and must receive the same return value
        # (Task CA forensics on 0x0826bbec / 0x082954dc). A tail
        # transfer to a target outside the callee set is a shared
        # continuation, not a call: its r0 is the function's own
        # value in flight and is never steered.
        if plan is not None and (target in callees or
                                 is_call_exit(lr, target)):
            v = plan.resolve(target, o)
            if v is not None:
                uc.reg_write(UC_ARM_REG_R0, v & 0xFFFFFFFF)
        uc.reg_write(UC_ARM_REG_PC, lr)

    uc.hook_add(UC_HOOK_CODE, chook)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
               UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
               UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs_in):
        uc.reg_write(rid, val)
    sp0 = VMA_STACK + 0x8000
    uc.reg_write(UC_ARM_REG_SP, sp0)
    uc.reg_write(UC_ARM_REG_LR, VMA_SENTINEL | 1)
    try:
        uc.emu_start(addr | 1, VMA_SENTINEL, count=40000)
    except UcError as e:
        if uc.reg_read(UC_ARM_REG_PC) != VMA_SENTINEL:
            return None, f"fault: {e}", info
    if uc.reg_read(UC_ARM_REG_PC) != VMA_SENTINEL:
        return None, "did not return (instruction cap or wild branch)", info
    regs_out = [uc.reg_read(r) for r in reg_ids]
    sp = uc.reg_read(UC_ARM_REG_SP)
    mem = {}
    mem["scratch"] = bytes(uc.mem_read(VMA_SCRATCH, 0x10000))
    mem["stack"] = bytes(uc.mem_read(VMA_STACK + 0x4000, 0x4000))
    for wbase, wsize in ae2.RAM_WINDOWS:
        mem[f"win_{wbase:08x}"] = bytes(uc.mem_read(wbase, wsize))
    for page, kind in demand.items():
        if kind == "data":
            content = bytes(uc.mem_read(page, PAGE))
            # See ae2_probe._run_vma (Task CO): read-only demand
            # pages (content still the seeded bytes) are not
            # observable state and are omitted.
            if content != ae2._seeded_page(page, case_idx):
                mem[f"page_{page:08x}"] = content
    return (regs_out, sp, mem), None, info


def compare(o, c, returns_value):
    """ae2 comparison rules: r0 (if returns a value), r4-r11, SP,
    non-stack memory. Returns None on agreement, else a reason."""
    cmp_regs = ([0] if returns_value else []) + list(range(4, 12))
    diffs = [i for i in cmp_regs if o[0][i] != c[0][i]]
    if diffs:
        return f"r{diffs[0]} differs (orig 0x{o[0][diffs[0]]:08X} " \
               f"cand 0x{c[0][diffs[0]]:08X})"
    if o[1] != c[1]:
        return "sp differs"
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    if o_mem != c_mem:
        keys = [k for k in o_mem if o_mem.get(k) != c_mem.get(k)]
        return f"memory writes differ ({keys[:2]})"
    return None


def classify(o, c, returns_value):
    """('pass'|'caveat'|'fail', detail). 'caveat' is verify_band's
    frame-address case: the ONLY divergence is r0 holding a
    stack-window address on both sides (the function's own frame
    address echoed through the callee abstraction); the caller
    checks the orig-cand delta is constant across cases."""
    why = compare(o, c, returns_value)
    if why is None:
        return "pass", ""
    if returns_value and o[0][0] != c[0][0] and \
            all(o[0][i] == c[0][i] for i in range(4, 12)) and \
            o[1] == c[1] and \
            {k: v for k, v in o[2].items() if k != "stack"} == \
            {k: v for k, v in c[2].items() if k != "stack"} and \
            VMA_STACK <= o[0][0] < VMA_STACK + 0x10000 and \
            VMA_STACK <= c[0][0] < VMA_STACK + 0x10000:
        return "caveat", f"frame delta {o[0][0] - c[0][0]:#x}"
    return "fail", why


# ---------------------------------------------------------------- statics

REGN = {f"r{i}": i for i in range(13)}
REGN.update({"sp": 13, "lr": 14, "pc": 15})


def reg_of(i, o):
    if o.type != ARM_OP_REG:
        return None
    return REGN.get(i.reg_name(o.reg))


class Analysis:
    """Register-provenance abstract interpretation over the CFG."""

    def __init__(self, fn, img):
        self.fn = fn
        self.img = img
        # per-block entry state: (tags[16], consts[16], flag_src)
        self.entry = {}
        self.flag_at = {}      # block -> flag_src at block exit
        self.branch_info = {}  # block -> dict describing its branch
        self._run()

    def _lit(self, i, o):
        """Value of a pc-relative literal load source, if any."""
        if o.type == ARM_OP_MEM and i.reg_name(o.mem.base) == "pc":
            la = ((i.address + 4) & ~3) + o.mem.disp
            off = la - FLASH_OF_RAW0
            if 0 <= off + 4 <= len(self.img):
                return int.from_bytes(self.img[off:off + 4], "little")
        return None

    def _transfer(self, i, tags, consts):
        """One instruction's effect on (tags, consts); returns the
        flag_src if this instruction sets flags via cmp/cmn/tst."""
        m = gen_band.base_mnemonic(i)
        cc = self.fn.cc_of(i)
        cond = cc not in (0, 15)  # conditional: merge old and new
        ops = i.operands

        def get_tags(r):
            return set(tags[r]) if r is not None and r < 16 else set()

        def get_consts(r):
            return set(consts[r]) if r is not None and r < 16 else set()

        def set_reg(r, tg, cs):
            if r is None or r >= 16:
                return
            if cond:
                tg = tg | tags[r]
                cs = cs | consts[r]
            tags[r] = tg
            consts[r] = set(list(cs)[:4]) if len(cs) <= 4 else set()

        flag = None
        if m in ("cmp", "cmn", "tst", "teq") and len(ops) >= 2:
            r = reg_of(i, ops[0])
            info = {"kind": m, "tags": get_tags(r),
                    "consts": get_consts(r), "at": i.address}
            if ops[1].type == ARM_OP_IMM:
                info["imm"] = ops[1].imm & 0xFFFFFFFF
            elif ops[1].type == ARM_OP_REG:
                r2 = reg_of(i, ops[1])
                info["imm"] = None
                info["tags2"] = get_tags(r2)
                info["consts2"] = get_consts(r2)
            flag = info
            return flag
        if m in ("cbz", "cbnz"):
            return flag
        if m in ("bl", "blx"):
            tgt = None
            if ops and ops[-1].type == ARM_OP_IMM:
                tgt = ops[-1].imm & ~1
            if tgt is not None:
                set_reg(0, {("call", tgt, i.address)}, set())
            else:
                set_reg(0, {("any",)}, set())
            for r in (1, 2, 3, 12):
                set_reg(r, {("any",)}, set())
            set_reg(14, {("const",)}, {i.address + i.size})
            return flag
        # generic write handling
        if not ops:
            return flag
        dst = reg_of(i, ops[0])
        loads = ("ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "ldrd",
                 "ldm", "ldmia", "ldmdb")
        stores = ("str", "strb", "strh", "strd", "stm", "stmia",
                  "stmdb")
        if m in stores or gen_band.is_branch(i) or \
                m in ("tbb", "tbh"):
            return flag
        if m in loads:
            if m == "ldrd" and len(ops) >= 2:
                dsts = [reg_of(i, ops[0]), reg_of(i, ops[1])]
                memop = ops[2] if len(ops) > 2 else None
            else:
                dsts = [dst]
                memop = ops[1] if len(ops) > 1 else None
            addr_known = None
            if memop is not None and memop.type == ARM_OP_MEM:
                base = REGN.get(i.reg_name(memop.mem.base)) \
                    if memop.mem.base else None
                lit = self._lit(i, memop) if m == "ldr" else None
                if lit is not None:
                    for d in dsts:
                        set_reg(d, {("const",)}, {lit})
                    return flag
                bc = get_consts(base) if base is not None else set()
                if len(bc) == 1 and memop.mem.index == 0:
                    addr_known = (next(iter(bc)) + memop.mem.disp) \
                        & 0xFFFFFFFF
            for d in dsts:
                set_reg(d, {("mem", addr_known)}, set())
            return flag
        if dst is None:
            return flag
        if m in ("mov", "movs", "movw"):
            if len(ops) > 1 and ops[1].type == ARM_OP_IMM:
                set_reg(dst, {("const",)}, {ops[1].imm & 0xFFFFFFFF})
            elif len(ops) > 1:
                s = reg_of(i, ops[1])
                set_reg(dst, get_tags(s), get_consts(s))
            return flag
        if m == "movt":
            set_reg(dst, {("any",)}, set())
            return flag
        # arithmetic / logic: union of register sources
        tg, cs = set(), set()
        all_const = True
        for o in ops[1:]:
            if o.type == ARM_OP_REG:
                r = reg_of(i, o)
                tg |= get_tags(r)
                if get_consts(r):
                    cs |= get_consts(r)
                else:
                    all_const = False
            elif o.type == ARM_OP_MEM:
                tg.add(("mem", None))
                all_const = False
        if not tg:
            tg = {("const",)}
        set_reg(dst, tg, cs if all_const else set())
        return flag

    def _run(self):
        fn = self.fn
        blocks = fn.blocks
        entry_state = ({0: {("arg", 0)}, 1: {("arg", 1)},
                        2: {("arg", 2)}, 3: {("arg", 3)}},
                       {}, None)
        init_tags = [set() for _ in range(16)]
        for r, t in entry_state[0].items():
            init_tags[r] = set(t)
        for r in range(4, 16):
            init_tags[r] = {("any",)}
        init_consts = [set() for _ in range(16)]
        work = {fn.addr: (init_tags, init_consts, None)}
        for _ in range(40):
            changed = False
            for baddr in sorted(blocks):
                if baddr not in work:
                    continue
                tags = [set(t) for t in work[baddr][0]]
                consts = [set(c) for c in work[baddr][1]]
                flag = work[baddr][2]
                for i in blocks[baddr]:
                    f = self._transfer(i, tags, consts)
                    if f is not None:
                        flag = f
                self.flag_at[baddr] = flag
                for s in fn.successors(blocks[baddr]):
                    cur = work.get(s)
                    nt = [set(t) for t in tags]
                    nc = [set(c) for c in consts]
                    if cur is None:
                        work[s] = (nt, nc, flag)
                        changed = True
                    else:
                        merged_t = [cur[0][r] | nt[r] for r in range(16)]
                        merged_c = []
                        for r in range(16):
                            u = cur[1][r] | nc[r]
                            merged_c.append(u if len(u) <= 4 else set())
                        nf = cur[2] if cur[2] == flag else \
                            (cur[2] if cur[2] is not None and
                             flag is not None and
                             cur[2].get("at") == flag.get("at")
                             else cur[2])
                        if merged_t != cur[0] or merged_c != cur[1]:
                            work[s] = (merged_t, merged_c, nf)
                            changed = True
            if not changed:
                break
        self.entry = work
        # branch info per block
        for baddr, blk in blocks.items():
            last = blk[-1]
            m = gen_band.base_mnemonic(last)
            info = {"block": baddr, "last": last.address,
                    "mnemonic": last.mnemonic}
            if last.mnemonic in ("cbz", "cbnz") and last.operands:
                r = reg_of(last, last.operands[0])
                st = self._state_before(baddr, last.address)
                info["kind"] = last.mnemonic
                info["tags"] = st[0][r] if r is not None else set()
                info["consts"] = st[1][r] if r is not None else set()
                info["target"] = last.operands[-1].imm
                info["fall"] = last.address + last.size
            elif gen_band.is_branch(last):
                cc = fn.cc_of(last)
                info["kind"] = "bcond" if cc not in (0, 15) else "b"
                info["cc"] = cc
                info["flag"] = self.flag_at.get(baddr)
                info["target"] = last.operands[-1].imm \
                    if last.operands else None
                info["fall"] = last.address + last.size
            self.branch_info[baddr] = info

    def _state_before(self, baddr, insn_addr):
        """Replay the block from its entry state up to insn_addr."""
        tags = [set(t) for t in self.entry[baddr][0]]
        consts = [set(c) for c in self.entry[baddr][1]]
        for i in self.fn.blocks[baddr]:
            if i.address >= insn_addr:
                break
            self._transfer(i, tags, consts)
        return tags, consts


CC_NAMES = {1: "eq", 2: "ne", 3: "cs", 4: "cc", 5: "mi", 6: "pl",
            7: "vs", 8: "vc", 9: "hi", 10: "ls", 11: "ge", 12: "lt",
            13: "gt", 14: "le"}


def value_candidates(flag, taken):
    """Ordered candidate values for the tested operand such that the
    branch goes the wanted way (empirically filtered later)."""
    if flag is None:
        return []
    imm = flag.get("imm")
    kind = flag.get("kind")
    if kind == "tst" and imm is not None:
        return [imm, imm | 1, 0, 0xFFFFFFFF]
    if imm is None:
        c2 = flag.get("consts2") or set()
        if len(c2) == 1:
            imm = next(iter(c2))
        else:
            return [0, 1, 2, 0xFFFFFFFF]
    return [imm, (imm + 1) & 0xFFFFFFFF, (imm - 1) & 0xFFFFFFFF,
            0, 1, 0xFFFFFFFF, 0x80000000]


def path_to(fn, target):
    """Shortest block path entry -> target (list of block addrs)."""
    from collections import deque
    prev = {fn.addr: None}
    dq = deque([fn.addr])
    while dq:
        b = dq.popleft()
        if b == target:
            break
        for s in fn.successors(fn.blocks[b]):
            if s not in prev:
                prev[s] = b
                dq.append(s)
    if target not in prev:
        return None
    path = []
    b = target
    while b is not None:
        path.append(b)
        b = prev[b]
    return list(reversed(path))


def directed_specs(fn, analysis, uncovered):
    """For each uncovered block: steering/arg/poke proposals from
    the branches on a shortest path to it. Returns (specs, gating)
    where a spec is (plan, reg_overrides, pokes, label) and gating
    maps block -> classification string."""
    specs = []
    gating = {}
    succ_cache = {}
    for u in sorted(uncovered):
        path = path_to(fn, u)
        classes = []
        if path is None:
            gating[u] = "no CFG path from entry (dead in CFG model)"
            continue
        # walk edges; for each conditional edge collect a proposal
        proposals = []  # (kind, data, flag, taken)
        for bi in range(len(path) - 1):
            b, s = path[bi], path[bi + 1]
            info = analysis.branch_info.get(b, {})
            kind = info.get("kind")
            if kind == "cbz":
                taken = (s == info["target"])
                proposals.append(("cbz", info, taken))
            elif kind == "cbnz":
                taken = (s == info["target"])
                proposals.append(("cbnz", info, taken))
            elif kind == "bcond":
                taken = (s == info["target"])
                proposals.append(("bcond", info, taken))
        plan_by_target = {}
        plan_by_key = {}
        overrides = {}
        pokes = []
        used = []
        for kind, info, taken in proposals:
            if kind in ("cbz", "cbnz"):
                tags = info.get("tags") or set()
                cands = [0] if (kind == "cbz") == taken else \
                    [1, 0xFFFFFFFF]
                src = classify_tags(tags, cands, plan_by_target,
                                    plan_by_key, overrides, pokes,
                                    info)
                classes.append(src)
                used.append((kind, info, taken))
            else:
                flag = info.get("flag")
                if flag is None:
                    classes.append("flags set outside analysed span")
                    continue
                cands = value_candidates(flag, taken)
                src = classify_tags(flag.get("tags") or set(), cands,
                                    plan_by_target, plan_by_key,
                                    overrides, pokes, info, flag)
                classes.append(src)
                used.append((kind, info, taken))
        gating[u] = "; ".join(dict.fromkeys(classes)) or \
            "unconditional path (entry conditions only)"
        # one spec per candidate index (rotate through candidates)
        for ci in range(3):
            bt = {}
            bk = {}
            ov = {}
            pk = []
            for kind, info, taken in used:
                if kind in ("cbz", "cbnz"):
                    tags = info.get("tags") or set()
                    cands = [0] if (kind == "cbz") == taken else \
                        [1, 0xFFFFFFFF, 2]
                    apply_choice(tags, cands, ci, bt, bk, ov, pk, info)
                else:
                    flag = info.get("flag")
                    if flag is None:
                        continue
                    cands = value_candidates(flag, taken)
                    apply_choice(flag.get("tags") or set(), cands, ci,
                                 bt, bk, ov, pk, info, flag)
            plan = Plan(by_target=bt, by_key=bk,
                        label=f"directed->{u:#x}[{ci}]")
            specs.append((plan, ov, pk, plan.label))
    return specs, gating


def classify_tags(tags, cands, bt, bk, ov, pk, info, flag=None):
    for t in tags:
        if t[0] == "call":
            return f"callee return (target {t[1]:#x}, site {t[2]:#x})"
    for t in tags:
        if t[0] == "arg":
            return f"argument r{t[1]}"
    for t in tags:
        if t[0] == "mem":
            if t[1] is not None:
                return f"memory content at {t[1]:#x} (pokeable)"
            return "memory content (seeded, address not constant)"
    if any(t[0] == "const" for t in tags):
        return "constant-folded condition"
    return "unknown provenance"


def apply_choice(tags, cands, ci, bt, bk, ov, pk, info, flag=None):
    if not cands:
        return
    v = cands[ci % len(cands)]
    for t in tags:
        if t[0] == "call":
            if t[1] in bt and bt[t[1]] != v:
                bk[(t[1], 0)] = v  # occurrence fallback
            else:
                bt.setdefault(t[1], v)
            return
    for t in tags:
        if t[0] == "arg":
            ov[t[1]] = v
            return
    for t in tags:
        if t[0] == "mem" and t[1] is not None:
            addr = t[1]
            if not (0x08000000 <= addr < 0x09000000):
                pk.append((addr, (v & 0xFFFFFFFF).to_bytes(4, "little")))
            return


# ---------------------------------------------------------------- worker

def build_candidate(rec):
    src = Path(rec["source"])
    if not src.is_absolute():
        src = DECOMP / src
    cname, opt = rec["semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    symbol = rec["symbol"]
    obj = cprobe.compile_obj(cfg, src, opt, f"ca_{symbol}_{cname}")
    if rec["leaf"]:
        return cprobe.section_bytes(cfg, obj, symbol,
                                    f"ca_{symbol}_{cname}_x")
    return cprobe.vma_bytes(cfg, obj, symbol,
                            int(rec["address"], 16), rec["size"],
                            f"ca_{symbol}_{cname}_x")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("addr")
    ap.add_argument("--merged", default="cwork/results-band2.json",
                    help="merged probe results to take the "
                         "candidate record from")
    ap.add_argument("--baseline-uncovered", default=None,
                    help="JSON {addr: [blocks]} from AR recovery")
    args = ap.parse_args()
    addr_s = args.addr
    addr = int(addr_s, 16)
    merged = json.loads((DECOMP / args.merged).read_text())
    rec = merged["functions"][addr_s]
    size = rec["size"]
    img = IMAGE.read_bytes()
    orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
    cand = build_candidate(rec)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, size, md)
    all_blocks = set(fn.blocks)
    baseline_unc = None
    if args.baseline_uncovered:
        bu = json.loads(Path(args.baseline_uncovered).read_text())
        if addr_s in bu:
            baseline_unc = {int(b, 16) for b in bu[addr_s]}
    if baseline_unc is None:
        baseline_unc = set(all_blocks)
    analysis = Analysis(fn, img)
    specs, gating = directed_specs(fn, analysis, baseline_unc)

    cases = full_cases(addr)
    # diverse base subset: family representatives + sweep corners
    base_idx = [0, 1, 2, 3, 5, 8, 13, 21, 34, 55, 96, 100,
                140, 200, 260, 320]
    bases = []
    for bi in base_idx:
        regs, zr = cases[bi]
        bases.append((bi, regs, zr))

    covered = set(all_blocks) - set(baseline_unc)
    contributing = []   # (base_idx, plan, overrides, pokes)
    runs_cov = 0
    budget_cov = 260

    def cov_run(bi, regs, zr, plan, ov, pokes):
        nonlocal runs_cov
        if runs_cov >= budget_cov:
            return set()
        r2 = list(regs)
        for r, v in ov.items():
            r2[r] = v
        hit = set()
        scratch = scratch_for(bi, zr)
        st, err, info = run_steered(orig, addr, r2, scratch, bi, zr,
                                    plan, pokes, hit,
                                    callees=fn.ext_calls)
        runs_cov += 1
        got = set()
        for b, blk in fn.blocks.items():
            bend = blk[-1].address + blk[-1].size
            if any(b <= h < bend for h in hit):
                got.add(b)
        new = got - covered
        if new:
            contributing.append((bi, plan, ov, pokes))
        covered.update(got)
        return got

    result_extra = {}
    # Phase A (only when the AR baseline is unknown — the two
    # Unicorn-segfault functions): measure the 328-case coverage
    # with the guarded runner first.
    if baseline_unc >= all_blocks:
        phase_a_runs = 0
        for bi in range(len(cases)):
            regs, zr = cases[bi]
            hit = set()
            scratch = scratch_for(bi, zr)
            run_steered(orig, addr, regs, scratch, bi, zr,
                        IDENTITY, (), hit, callees=fn.ext_calls)
            phase_a_runs += 1
            for b, blk in fn.blocks.items():
                bend = blk[-1].address + blk[-1].size
                if any(b <= h < bend for h in hit):
                    covered.add(b)
        baseline_unc = set(all_blocks) - covered
        result_extra = {"phaseA_runs": phase_a_runs,
                        "phaseA_uncovered": [f"{b:#x}" for b in
                                             sorted(baseline_unc)]}
        specs, gating = directed_specs(fn, analysis, baseline_unc)

    # Phase B: directed specs
    for plan, ov, pk, label in specs:
        if covered >= all_blocks or runs_cov >= budget_cov:
            break
        pk_t = tuple(pk)
        for bi, regs, zr in bases[:8]:
            cov_run(bi, regs, zr, plan, ov, pk_t)
            if covered >= all_blocks:
                break
    # Phase C: generic plans
    generic = []
    for v in POOL:
        generic.append(Plan(by_target={}, default=v,
                            label=f"const {v:#x}"))
    rng = random.Random(addr ^ 0xCA)
    targets = sorted(fn.ext_calls)
    for k in range(24):
        bt = {t: rng.choice(POOL) for t in targets}
        generic.append(Plan(by_target=bt, label=f"rand targets {k}"))
    for k in range(8):
        bk = {}
        for t in targets:
            bk[(t, 0)] = rng.choice(POOL)
            bk[(t, 1)] = rng.choice(POOL)
        generic.append(Plan(by_key=bk, label=f"rand occ {k}"))
    for plan in generic:
        if covered >= all_blocks or runs_cov >= budget_cov:
            break
        for bi, regs, zr in bases[:4]:
            cov_run(bi, regs, zr, plan, {}, ())
            if covered >= all_blocks:
                break
    # Phase C2: identity over the full base subset + extra bases
    if covered < all_blocks:
        for bi in range(0, 96, 3):
            if runs_cov >= budget_cov:
                break
            regs, zr = cases[bi]
            cov_run(bi, regs, zr, IDENTITY, {}, ())
            if covered >= all_blocks:
                break

    # Phase C3: hill-climbing over per-proposal candidate choices.
    # Phases B/C rotate one candidate index across ALL proposals on
    # a path together; a block gated by a combination (e.g. byte A
    # == x AND callee B returns y) needs the choices combined
    # independently. Greedy per-proposal search, scored by progress
    # along the CFG path to the target block.
    def cand_list(kind, info, taken):
        if kind in ("cbz", "cbnz"):
            zero_taken = (kind == "cbz")
            if zero_taken == taken:
                return [0]
            return [1, 0xFFFFFFFF, 2]
        flag = info.get("flag")
        cands = value_candidates(flag, taken)
        for v in POOL:
            if v not in cands:
                cands.append(v)
        return cands

    def build_from_choices(props, choices):
        bt, bk, ov, pk = {}, {}, {}, []
        for (kind, info, taken), ci in zip(props, choices):
            cands = cand_list(kind, info, taken)
            if kind in ("cbz", "cbnz"):
                apply_choice(info.get("tags") or set(), cands, ci,
                             bt, bk, ov, pk, info)
            else:
                flag = info.get("flag")
                if flag is None:
                    continue
                apply_choice(flag.get("tags") or set(), cands, ci,
                             bt, bk, ov, pk, info, flag)
        return Plan(by_target=bt, by_key=bk,
                    label="hillclimb"), ov, tuple(pk)

    budget_cov += 240
    for u in sorted(all_blocks - covered):
        if covered >= all_blocks or runs_cov >= budget_cov:
            break
        path = path_to(fn, u)
        if path is None:
            continue
        props = []
        for bi2 in range(len(path) - 1):
            b, s = path[bi2], path[bi2 + 1]
            info = analysis.branch_info.get(b, {})
            kind = info.get("kind")
            if kind in ("cbz", "cbnz"):
                props.append((kind, info, s == info["target"]))
            elif kind == "bcond":
                props.append((kind, info, s == info["target"]))
        if not props:
            continue
        path_set = set(path)

        def score(got, u=u, path_set=path_set):
            return (1 if u in got else 0,
                    len(path_set & got), len(got))

        choices = [0] * len(props)
        plan0, ov0, pk0 = build_from_choices(props, choices)
        regs0, zr0 = cases[bases[0][0]]
        best_got = cov_run(bases[0][0], regs0, zr0, plan0, ov0, pk0)
        best_score = score(best_got)
        for _pass in range(2):
            if u in covered:
                break
            improved = False
            for pi in range(len(props)):
                if u in covered or runs_cov >= budget_cov:
                    break
                n_c = len(cand_list(*props[pi]))
                for ci in range(n_c):
                    if ci == choices[pi]:
                        continue
                    trial = list(choices)
                    trial[pi] = ci
                    plan_t, ov_t, pk_t = build_from_choices(props,
                                                            trial)
                    regs0, zr0 = cases[bases[0][0]]
                    got = cov_run(bases[0][0], regs0, zr0, plan_t,
                                  ov_t, pk_t)
                    sc = score(got)
                    if sc > best_score:
                        choices, best_score = trial, sc
                        improved = True
                    if u in covered:
                        break
            if not improved:
                break
        if u not in covered:
            plan_b, ov_b, pk_b = build_from_choices(props, choices)
            for bi, regs, zr in bases[1:6]:
                cov_run(bi, regs, zr, plan_b, ov_b, pk_b)
                if u in covered:
                    break

    uncovered = sorted(all_blocks - covered)
    result = {"address": addr_s, "symbol": rec["symbol"],
              **result_extra,
              "blocks_total": len(all_blocks),
              "baseline_uncovered": [f"{b:#x}" for b in
                                     sorted(baseline_unc)],
              "uncovered_after": [f"{b:#x}" for b in uncovered],
              "gating": {f"{b:#x}": gating.get(b, "")
                         for b in sorted(baseline_unc)},
              "coverage_runs": runs_cov,
              "contributing": len(contributing)}

    # Phase D: steered differential
    rv = rec.get("returns_value", True)
    diff_runs = 0
    diff_compared = 0
    diff_fail = None
    diff_specs = list(contributing[:24])
    for bi, regs, zr in bases[:6]:
        diff_specs.append((bi, IDENTITY, {}, ()))
    rng = random.Random(addr ^ 0xD1FF)
    targets = sorted(fn.ext_calls)
    for k in range(8):
        bt = {t: rng.choice(POOL) for t in targets}
        bi, regs, zr = bases[k % len(bases)]
        diff_specs.append((bi, Plan(by_target=bt,
                                    label=f"diff rand {k}"), {}, ()))
    seen = set()
    caveat_deltas = set()
    caveat_cases = [0]

    def diff_one(bi, plan, ov, pokes):
        nonlocal diff_runs, diff_compared, diff_fail
        key = (bi, plan.label, tuple(sorted(ov.items())),
               tuple(pokes))
        if key in seen:
            return True
        seen.add(key)
        regs, zr = cases[bi]
        r2 = list(regs)
        for r, v in ov.items():
            r2[r] = v
        scratch = scratch_for(bi, zr)
        o, oerr, _ = run_steered(orig, addr, r2, scratch, bi, zr,
                                 plan, pokes, callees=fn.ext_calls)
        diff_runs += 1
        if o is None:
            return True
        c, cerr, _ = run_steered(cand, addr, r2, scratch, bi, zr,
                                 plan, pokes, callees=fn.ext_calls)
        if c is None:
            diff_fail = (f"candidate {cerr} where original completed "
                         f"(case {bi}, plan {plan.label})")
            return False
        kind, detail = classify(o, c, rv)
        if kind == "pass":
            diff_compared += 1
            return True
        if kind == "caveat":
            # Task LF: the frame-address caveat acceptance is
            # closed (JR/LD treatment). Normal mode: a
            # caveat-shaped divergence FAILs like any other
            # divergence and is NOT counted as agreement.
            # Research mode (STEER_RECOVERY_CAVEAT_RESEARCH=1):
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
            diff_fail = (
                f"case {bi} plan {plan.label}: frame-address "
                f"divergence (r0 is a stack-window address on "
                f"both sides, constant-delta class, delta "
                f"{delta:#x}); the frame-address caveat "
                f"acceptance is closed (Task LF) "
                f"(orig r0=0x{o[0][0]:08X} "
                f"cand r0=0x{c[0][0]:08X})")
            return False
        diff_fail = (f"case {bi} plan {plan.label}: {detail} "
                     f"(orig r0=0x{o[0][0]:08X} "
                     f"cand r0=0x{c[0][0]:08X})")
        return False

    for bi, plan, ov, pokes in diff_specs:
        if not diff_one(bi, plan, ov, pokes):
            break
    # extension: functions whose steered cases mostly do not
    # complete (list/queue walkers) need more attempts to reach
    # the compared-case floor
    if diff_fail is None and diff_compared < 6:
        extra = []
        for bi, regs, zr in bases[6:16]:
            extra.append((bi, IDENTITY, {}, ()))
        for v in (0, 1, 0xFFFFFFFF):
            for bi, regs, zr in bases[:4]:
                extra.append((bi, Plan(by_target={}, default=v,
                                       label=f"diff const {v:#x}"),
                              {}, ()))
        rng2 = random.Random(addr ^ 0xD1FF2)
        for k in range(12):
            bt = {t: rng2.choice(POOL) for t in targets}
            bi, regs, zr = bases[k % len(bases)]
            extra.append((bi, Plan(by_target=bt,
                                   label=f"diff rand x{k}"), {}, ()))
        for bi, plan, ov, pokes in extra:
            if diff_compared >= 10:
                break
            if not diff_one(bi, plan, ov, pokes):
                break
    frame_delta = None
    if caveat_cases[0] and len(caveat_deltas) == 1:
        frame_delta = caveat_deltas.pop()
    elif caveat_cases[0]:
        diff_fail = (diff_fail or
                     "frame-address divergences with non-constant "
                     f"deltas: {sorted(caveat_deltas)}")
    result["diff_runs"] = diff_runs
    result["diff_compared"] = diff_compared
    result["diff_caveat_cases"] = caveat_cases[0]
    result["frame_delta"] = frame_delta
    result["diff_fail"] = diff_fail
    if not uncovered and diff_fail is None and diff_compared >= 6:
        result["verdict"] = "recovered C-semantic"
    elif diff_fail is not None:
        result["verdict"] = "stays asm: steered differential FAIL"
    else:
        result["verdict"] = "stays asm: coverage incomplete"
    if CAVEAT_RESEARCH and caveat_cases[0]:
        # Task LF: a research-mode run that accepted any
        # caveat case is a diagnosis, never a standing.
        result["verdict"] = ("inconclusive: caveat research "
                              "(not a standing)")
        result["caveat_research"] = True
    result["directed_plans"] = [p.describe() for p, _, _, _ in specs]
    result["generic_plans_tried"] = [g.label for g in generic]
    print(json.dumps(result))


if __name__ == "__main__":
    main()
