#!/usr/bin/env python3
"""verify_dn — Task DN adjudication: 0x082779e0 hand translation,
the 0x08281ef2 directed case, and the 128-255 B asm band.

Ladder (same as DM): gcc13@-Os build, 128-case VMA differential
(ae2.semantic_check_vma) + basic-block coverage; directed corpora
(pokes / callee-return models / valid objects) where a block
stays uncovered. dn_run is an ae2._run_vma twin extended with:
  pokes      — {addr: bytes} written after window seeding
               (fixed-address gating values);
  call_model — {target_pc: [specs...]}: execution arriving at
               target_pc (outside the span) applies the next spec
               and resumes at LR; the last spec repeats. A spec is
               an int (modelled r0 return) or a dict
               {"ret": int, "writes": [(regidx, off, bytes)...]}
               where writes land at (entry value of reg regidx +
               off) — modelling callee-filled out-slots and
               callee-filled arrays in the caller's own frame.
               Key 'indirect' models a register-indirect stub
               address.
  hit        — set collecting executed PCs inside the span.

Output: adjudication-dn.json (incremental, resumable).
Run with the decomp-tools venv python from decomp/.
"""
import importlib.util
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import frame_poke  # noqa: E402
import gen_band  # noqa: E402
import itstate_fix  # noqa: E402

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)
_spec2 = importlib.util.spec_from_file_location("verify_band",
                                                HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec2)
_spec2.loader.exec_module(vb)

OUT = DECOMP / "cwork/adjudication-dn.json"

ENTRIES = {
    # addr: (symbol, src, ledger_size, leaf, span) — span is the
    # conversion extent (candidate extent; == ledger size except
    # the TBH functions whose case bodies live past the ledger
    # extent, extended per the Task CO rule in gen_band).
    "0x082779e0": ("fn_082779e0", "cwork/dn/fn_082779e0__082779e0.c", 122, False, 122),
    "0x08281ef2": ("func_08281ef2", "cwork/band-sim/func_08281ef2__08281ef2.c", 32, True, 32),
    "0x08216b64": ("func_08216b64", "cwork/band3/band-sim/func_08216b64__08216b64.c", 130, False, 130),
    "0x08291f68": ("func_08291f68", "cwork/band3/band-sim/func_08291f68__08291f68.c", 134, False, 666),
    "0x082966b8": ("func_082966b8", "cwork/band3/band-sim/func_082966b8__082966b8.c", 136, False, 136),
    "0x08296290": ("func_08296290", "cwork/band3/band-sim/func_08296290__08296290.c", 144, False, 144),
    "0x082115cc": ("func_082115cc", "cwork/dn/func_082115cc__082115cc.c", 160, False, 2368),
    "0x081fa67c": ("func_081fa67c", "cwork/band3/band-sim/func_081fa67c__081fa67c.c", 170, False, 170),
    "0x082db53c": ("func_082db53c", "cwork/band3/band-sim/func_082db53c__082db53c.c", 184, False, 968),
    "0x08219828": ("func_08219828", "cwork/band3/band-sim/func_08219828__08219828.c", 186, False, 186),
    "0x08272404": ("func_08272404", "cwork/band3/band-sim/func_08272404__08272404.c", 206, False, 206),
    "0x0827801c": ("func_0827801c", "cwork/band3/band-sim/func_0827801c__0827801c.c", 226, False, 226),
    "0x082512ac": ("func_082512ac", "cwork/band3/band-sim/func_082512ac__082512ac.c", 228, False, 432),
}


def _check_fp_hard(cfg, obj, data, addr):
    """Task FI mechanism check for the FP_HARD build: the
    option is void unless the compiled candidate (a) pulls
    in no __aeabi FP libcall and (b) actually contains VFP
    arithmetic instructions. A void option raises — it is
    a tooling error, never a verdict."""
    r = subprocess.run([cfg["nm"], "-u", str(obj)],
                       capture_output=True, text=True)
    bad = [ln.split()[-1] for ln in r.stdout.splitlines()
           if re.search(r"__aeabi_(f|d|i2f|ui2f|f2|d2)", ln)]
    if bad:
        raise RuntimeError(
            f"FP-hard option void for 0x{addr:08x}: candidate "
            f"pulls FP libcalls {bad}")
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.skipdata = True  # literal pools must not desync the sweep
    found = sorted({i.mnemonic for i in md.disasm(data, addr)
                    if i.mnemonic.split(".")[0] in
                    ("vadd", "vsub", "vmul", "vdiv", "vfma",
                     "vfms", "vfnma", "vfnms", "vnmul", "vcvt")})
    if not found:
        raise RuntimeError(
            f"FP-hard option void for 0x{addr:08x}: candidate "
            "contains no VFP arithmetic instruction")
    return found


def build_cand(symbol, src, addr, size, leaf):
    cfg = dict(cprobe.COMPILERS["gcc13"])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    if addr in gen_band.FP_HARD:
        # Task FI: hard-float candidate build for the
        # FP-arithmetic tier (gen_band.FP_HARD). Only the
        # float-abi flag changes; the mechanism check
        # proves the option took effect.
        flags = ["-mfloat-abi=hard" if f == "-mfloat-abi=soft"
                 else f for f in cprobe.CPU_FLAGS]
        tag = f"dn_{symbol}_gcc13_fp"
        obj = cprobe.compile_obj(cfg, DECOMP / src, "-Os", tag,
                                 flags=flags)
        data = cprobe.section_bytes(cfg, obj, symbol, tag + "_x") \
            if leaf else cprobe.vma_bytes(cfg, obj, symbol, addr,
                                          size, tag + "_x")
        _check_fp_hard(cfg, obj, data, addr)
        return data
    obj = cprobe.compile_obj(cfg, DECOMP / src, "-Os", f"dn_{symbol}_gcc13")
    if leaf:
        return cprobe.section_bytes(cfg, obj, symbol, f"dn_{symbol}_gcc13_x")
    return cprobe.vma_bytes(cfg, obj, symbol, addr, size,
                            f"dn_{symbol}_gcc13_x")


def dn_run(code, addr, regs_in, scratch_in, case, zero_ram=False,
           pokes=None, call_model=None, hit=None, env_advance=None,
           callees=None, frame_pokes=None):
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
    img = cprobe.IMAGE.read_bytes()
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(cprobe.FLASH_OF_RAW0, img)
    uc.mem_write(addr, code)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_map(wbase, wsize)
        uc.mem_write(wbase, b"\x00" * wsize if zero_ram
                     else ae2._seeded_window(wbase, wsize, case))
    uc.mem_map(ae2.VMA_STACK, 0x10000)
    uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
    uc.mem_write(ae2.VMA_SCRATCH, scratch_in)
    uc.mem_map(ae2.VMA_SENTINEL, ae2.PAGE)
    uc.mem_write(ae2.VMA_SENTINEL, b"\x70\x47" * (ae2.PAGE // 2))
    if addr in gen_band.ENTRY_REGS:
        # Task FI: entry-register page (gen_band.ENTRY_REGS).
        uc.mem_map(gen_band.ENTRY_REGS_ADDR, ae2.PAGE)
        uc.mem_write(gen_band.ENTRY_REGS_ADDR, b"".join(
            (v & 0xFFFFFFFF).to_bytes(4, "little")
            for v in list(regs_in[4:13]) +
            [ae2.VMA_SENTINEL | 1]))
    if pokes:
        for paddr, data in pokes.items():
            uc.mem_write(paddr, data)
    demand = {}

    def hook(uc, access, address, sz, value, _):
        page = address & ~(ae2.PAGE - 1)
        if access == UC_MEM_FETCH_UNMAPPED:
            try:
                uc.mem_map(page, ae2.PAGE)
            except UcError:
                return False
            uc.mem_write(page, b"\x70\x47" * (ae2.PAGE // 2))
            demand[page] = "stub"
            return True
        if access in (UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED):
            try:
                uc.mem_map(page, ae2.PAGE)
            except UcError:
                return False
            uc.mem_write(page, ae2._seeded_page(page, case))
            demand[page] = "data"
            return True
        return False

    uc.hook_add(UC_HOOK_MEM_INVALID, hook)
    span_lo, span_hi = addr, addr + len(code)
    calls = {}
    # Task EB: known external call targets are abstracted
    # even inside the run window (see ae2_probe._run_vma).
    _callees = callees or ()
    # Task EA: ITSTATE-residue guard (see itstate_fix.py).
    it_guard = itstate_fix.make_guard(code, addr)
    # Task EG: abstraction re-entry guard (itstate_fix).
    _arrival = itstate_fix.ArrivalTracker()

    def chook(uc, address, sz, _):
        if span_lo <= address < span_hi and \
                (address not in _callees or
                 not _arrival.is_call_arrival(uc, address)):
            if it_guard is not None:
                it_guard(uc, address)
            if hit is not None:
                hit.add(address)
            _arrival.note(address)
            return
        if ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + ae2.PAGE:
            return
        if call_model:
            key = address if address in call_model else \
                ("indirect" if "indirect" in call_model else None)
            if key is not None:
                vals = call_model[key]
                n = calls.get(key, 0)
                calls[key] = n + 1
                spec = vals[min(n, len(vals) - 1)]
                if isinstance(spec, dict):
                    for regidx, off, data in spec.get("writes", []):
                        base = uc.reg_read(reg_ids[regidx])
                        uc.mem_write(base + off, data)
                    # Task DZ: absolute-address side effects —
                    # an environment agent acting while the
                    # callee runs (e.g. the peer task that clears
                    # a poll flag; see RESULTS-DZ §2). Modelled
                    # identically for original and candidate.
                    for aaddr, data in spec.get("abs_writes", []):
                        uc.mem_write(aaddr, data)
                    uc.reg_write(UC_ARM_REG_R0, spec.get("ret", 0))
                else:
                    uc.reg_write(UC_ARM_REG_R0, spec)
                uc.reg_write(UC_ARM_REG_PC,
                             uc.reg_read(UC_ARM_REG_LR))
                return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, chook)
    if frame_pokes:
        # Task EI: frame-poke model (frame_poke.py) —
        # candidate-only; writes the case's formed frame
        # state into the candidate's _frame after its
        # entry zeroing.
        frame_poke.FramePoker(frame_pokes).install(uc)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
               UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    if env_advance is not None:
        # Task DZ: env_advance = {"addr", "step"} — the word at
        # the absolute address is an environment-owned counter
        # (see ae2_probe._run_vma's env_advance note); it
        # advances by step on every read.
        from unicorn import UC_HOOK_MEM_READ
        waddr = env_advance["addr"] & 0xFFFFFFFF
        wstep = env_advance["step"]

        def ahook(uc, access, address, size, value, _):
            if address <= waddr and waddr + 4 <= address + size or \
                    address == waddr:
                try:
                    cur = int.from_bytes(uc.mem_read(waddr, 4),
                                         "little")
                    uc.mem_write(waddr, ((cur + wstep) & 0xFFFFFFFF)
                                 .to_bytes(4, "little"))
                except UcError:
                    pass

        uc.hook_add(UC_HOOK_MEM_READ, ahook)
    for rid, val in zip(reg_ids, regs_in):
        uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
    try:
        uc.emu_start(addr | 1, ae2.VMA_SENTINEL, count=40000)
    except UcError as e:
        if uc.reg_read(UC_ARM_REG_PC) != ae2.VMA_SENTINEL:
            return None, f"fault: {e}", None
    if uc.reg_read(UC_ARM_REG_PC) != ae2.VMA_SENTINEL:
        return None, "did not return", None
    regs_out = [uc.reg_read(r) for r in reg_ids]
    sp = uc.reg_read(UC_ARM_REG_SP)
    mem = {"scratch": bytes(uc.mem_read(ae2.VMA_SCRATCH, 0x10000)),
           "stack": bytes(uc.mem_read(ae2.VMA_STACK + 0x4000, 0x4000))}
    for wbase, wsize in ae2.RAM_WINDOWS:
        mem[f"win_{wbase:08x}"] = bytes(uc.mem_read(wbase, wsize))
    for page, kind in demand.items():
        if kind == "data":
            content = bytes(uc.mem_read(page, ae2.PAGE))
            if content != ae2._seeded_page(page, case):
                mem[f"page_{page:08x}"] = content
    return (regs_out, sp, mem), None, calls


# Task DY: deltas consumed by the frame-pointer relativization
# in compare() (one entry per relativized case); runners clear
# and read this to record the evidence.
frame_deltas_used = []


def compare(o, c, returns_value=True, relativize_frame=False):
    cmp_regs = ([0] if returns_value else []) + list(range(4, 12))
    diffs = [i for i in cmp_regs if o[0][i] != c[0][i]]
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    if not diffs and o[1] == c[1] and om == cm:
        return None
    if relativize_frame:
        d = ae2.frame_delta_explains(o, c, cmp_regs)
        if d is not None:
            frame_deltas_used.append(d)
            return None
    if diffs:
        return f"r{diffs[0]} differs (orig 0x{o[0][diffs[0]]:08X} " \
               f"cand 0x{c[0][diffs[0]]:08X})"
    if o[1] != c[1]:
        return "sp differs"
    keys = [k for k in om if om.get(k) != cm.get(k)]
    return f"memory writes differ ({keys[:2]})"


def directed_run(orig, cand, addr, cases, returns_value=True,
                 relativize_frame=False):
    """cases: list of dicts for dn_run. Returns (compared, fail, hit)."""
    hit = set()
    compared = 0
    for idx, cs in enumerate(cases):
        kw = dict(cs)
        kw.pop("regs")
        # Task EI: frame_pokes are candidate-side state;
        # the original receives them as absolute stack
        # pokes (frame_poke.py).
        fp = kw.pop("frame_pokes", None)
        okw = dict(kw)
        if fp:
            merged = dict(okw.get("pokes") or {})
            merged.update(frame_poke.absolute_pokes(fp))
            okw["pokes"] = merged
        o, oe, _ = dn_run(orig, addr, cs["regs"], hit=hit, **okw)
        if o is None:
            continue
        c, ce, _ = dn_run(cand, addr, cs["regs"],
                          frame_pokes=fp, **kw)
        if c is None:
            return compared, f"case {idx}: candidate {ce} " \
                             f"where original completed", hit
        why = compare(o, c, returns_value,
                      relativize_frame=relativize_frame)
        if why:
            return compared, f"case {idx}: {why}", hit
        compared += 1
    return compared, None, hit


def std_coverage_hit(fn, orig):
    hit = set()
    completed = 0
    import random as _r
    for idx, (regs, zero_ram) in enumerate(vb.coverage_cases(fn.addr)):
        rng = _r.Random(idx * 7919 + fn.addr)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        if vb._run_cov(orig, fn.addr, regs, scratch, idx, zero_ram, hit,
                       lo=getattr(fn, "lo", None)):
            completed += 1
    return hit, completed


def blocks_of(fn, hit):
    covered, uncovered = [], []
    for baddr, blk in sorted(fn.blocks.items()):
        bend = blk[-1].address + blk[-1].size
        (covered if any(baddr <= h < bend for h in hit)
         else uncovered).append(baddr)
    return covered, uncovered


# ---------------------------------------------------------------- cases

def cases_08281ef2():
    S = ae2.VMA_SCRATCH
    STUB = S + 0xF000

    def build(nodes_next, seed):
        scr = bytearray(0x10000)
        head = S + 0x200
        for i, nxt in enumerate(nodes_next):
            struct.pack_into("<I", scr, 0x200 + 0x10 * i,
                             nxt if nxt is not None else 0)
        regs = [head, STUB | 1, 0xAAAA0001] + \
            [S + 0x100 + 4 * k for k in range(10)]
        return {"regs": regs, "scratch_in": bytes(scr), "case": seed,
                "zero_ram": seed % 2 == 0,
                "call_model": {"indirect": [0]}}

    head = S + 0x200
    n1, n2 = S + 0x210, S + 0x220
    out = []
    out.append(build([n1, n2, head], 5000))          # circular, all-0 pred
    out.append(build([n1, n2, 0], 5001))             # NULL-terminated
    out.append(build([head], 5002))                  # self-loop
    out.append(build([n1, 0], 5003))                 # 2-node NULL term
    # predicate returns 1 on the 2nd call
    c = build([n1, n2, head], 5004)
    c["call_model"] = {"indirect": [0, 1]}
    out.append(c)
    # predicate returns 1 immediately
    c = build([n1, n2, head], 5005)
    c["call_model"] = {"indirect": [1]}
    out.append(c)
    # empty list: a0 = 0
    c = build([n1, n2, head], 5006)
    c["regs"] = [0, STUB | 1, 0xAAAA0001] + \
        [S + 0x100 + 4 * k for k in range(10)]
    out.append(c)
    return out




def _img_word(a):
    img = cprobe.IMAGE.read_bytes()
    return struct.unpack_from("<I", img, a - cprobe.FLASH_OF_RAW0)[0]


def _regs(a0=0, a1=0, a2=0, a3=0):
    S = ae2.VMA_SCRATCH
    r = [S + 0x100 + 4 * k for k in range(13)]
    r[0], r[1], r[2], r[3] = a0, a1, a2, a3
    return r


def _case(regs, seed=6000, zero_ram=False, pokes=None, call_model=None,
          scratch=None):
    return {"regs": regs,
            "scratch_in": scratch if scratch is not None
            else b"\x00" * 0x10000,
            "case": seed, "zero_ram": zero_ram, "pokes": pokes,
            "call_model": call_model}


def cases_08216b64():
    S = ae2.VMA_SCRATCH
    obj0, obj1 = S + 0x200, S + 0x300
    out = []

    def mk(byte4c, word4f, hw53, seed, head=True):
        scr = bytearray(0x10000)
        if head:
            struct.pack_into("<I", scr, 0x204, obj1)
        scr[0x300 + 0x4C] = byte4c
        struct.pack_into("<I", scr, 0x300 + 0x4F, word4f)
        struct.pack_into("<H", scr, 0x300 + 0x53, hw53)
        return _case(_regs(a0=obj0), seed=seed,
                     scratch=bytes(scr), zero_ram=(seed % 2 == 0))

    out.append(mk(0, 0, 0, 6000, head=False))        # [a0+4]==0 path
    out.append(mk(0x00, 0, 0, 6001))                 # byte 0
    out.append(mk(0x02, 0, 0, 6002))                 # byte 2
    out.append(mk(0x07, 0, 0, 6003))                 # byte other
    out.append(mk(0xFF, 0x12D, 0xAA, 6004))          # pair 1
    out.append(mk(0xFF, 0x53A, 0x4C35, 6005))        # pair 2
    out.append(mk(0xFF, 0x8A9, 0x0001, 6006))        # pair 3
    out.append(mk(0xFF, 0x12D, 0xAB, 6007))          # word ok, hw wrong
    out.append(mk(0xFF, 0x9999, 0xAA, 6008))         # word wrong
    return out


def cases_081fa67c():
    base = _img_word(0x081FA728)
    lit = _img_word(0x081FA740)
    out = []

    def mk(masklo, maskhi, a0, ret, seed):
        pokes = {base + 0x18: struct.pack("<I", 0),
                 base + 0x1C: struct.pack("<I", masklo),
                 base + 0x20: struct.pack("<I", maskhi),
                 base + 0x24: struct.pack("<I", 0x500)}
        return _case(_regs(a0=a0), seed=seed, pokes=pokes,
                     call_model={0x081FA390: [ret]})

    out.append(mk(1 << 5, 0, 5, 0, 6100))            # -> a70c, ret 0
    out.append(mk(1 << 5, 0, 5, 0xDEAD, 6101))       # -> a71a + a720
    out.append(mk(1 << 5, 0, 5, lit, 6102))          # -> a71a, eq exit
    out.append(mk((1 << 5) | (1 << 6), 0, 5, 0, 6103))  # stays nonzero
    out.append(mk(0, 1 << 3, 35, 0, 6104))           # hi word -> a70c
    return out


def cases_08219828():
    S = ae2.VMA_SCRATCH
    out = []
    scr = bytes((i * 7 + 3) & 0xFF for i in range(4096)) + \
        b"\x00" * (0x10000 - 4096)
    for n, seed in ((0, 6200), (1, 6201), (3, 6202)):
        cm = None
        if n:
            cm = {0x082196A8: [{"ret": 0,
                                "writes": [(0, 0, bytes([n]))]}]}
        out.append(_case(_regs(a0=S + 0x400), seed=seed, scratch=scr,
                         call_model=cm))
    return out


def cases_082966b8():
    S = ae2.VMA_SCRATCH
    out = []
    out.append(_case(_regs(a0=S + 0x200, a1=S + 0x300), seed=6300,
                     call_model={0x082757A0: [0], 0x08296680: [0]}))
    out.append(_case(_regs(a0=S + 0x200, a1=S + 0x300), seed=6301,
                     call_model={0x082757A0: [0],
                                 0x08296680: [0x1234]}))
    eff = {"ret": 1, "writes": [(0, 0, struct.pack("<I", 0xFFFFFFDD))]}
    out.append(_case(_regs(a0=S + 0x200, a1=S + 0x300), seed=6302,
                     call_model={0x082757A0: [eff]}))
    eff2 = {"ret": 1, "writes": [(0, 0, struct.pack("<I", 0x1000))]}
    out.append(_case(_regs(a0=S + 0x200, a1=S + 0x300), seed=6303,
                     call_model={0x082757A0: [eff2]}))
    return out


def cases_08296290():
    S = ae2.VMA_SCRATCH
    out = []
    out.append(_case(_regs(a0=S + 0x200), seed=6400,
                     call_model={0x082757A0: [0]}))
    eff = {"ret": 2, "writes": [(0, 0, struct.pack("<I", 0x1000)),
                                (0, 4, struct.pack("<I", 0x2000))]}
    out.append(_case(_regs(a0=S + 0x200), seed=6401,
                     call_model={0x082757A0: [eff]}))
    eff2 = {"ret": 1, "writes": [(0, 0, struct.pack("<I", 0xFFFFFFDD))]}
    out.append(_case(_regs(a0=S + 0x200), seed=6402,
                     call_model={0x082757A0: [eff2]}))
    eff3 = {"ret": 3, "writes": [(0, 0, struct.pack("<I", 0x1000)),
                                 (0, 4, struct.pack("<I", 0x2000)),
                                 (0, 8, struct.pack("<I", 0x3000))]}
    out.append(_case(_regs(a0=S + 0x200), seed=6403,
                     call_model={0x082757A0: [eff3]}))
    return out


def cases_08272404():
    S = ae2.VMA_SCRATCH
    l1 = _img_word(0x082724EC)
    l2 = _img_word(0x082724F0)
    l4 = _img_word(0x082724F8)
    g = _img_word(0x08272500)
    slot = g + 0x130
    out = []

    def mk(a1, ret, seed, slotv=None):
        pokes = None
        if slotv is not None:
            pokes = {slot: struct.pack("<I", slotv)}
        return _case(_regs(a0=0, a1=a1, a2=S + 0x100, a3=0x11112222),
                     seed=seed, pokes=pokes,
                     call_model={0x08281A7A: [ret]})

    out.append(mk(l1, 0, 6500))
    out.append(mk(l2, 0, 6501))
    out.append(mk(l2 + 0x1C07, 0, 6502))
    out.append(mk(l2 + 0x1C07, 0x55, 6503, slotv=0))
    out.append(mk(l2 + 0x1C07, 0x55, 6504, slotv=0x77))
    out.append(mk(l4, 0, 6505))
    out.append(mk(l4 + 0x3B, 0x99, 6506))
    other = next(v for v in (1, 3, 7, 0xDEAD)
                 if v not in (l1, l2, l2 + 0x1C07, l4, l4 + 0x3B)
                 and (v < l1 or v > l4))
    out.append(mk(other, 0, 6507))
    return out


def cases_0827801c():
    S = ae2.VMA_SCRATCH
    g = _img_word(0x08278100)
    obj = S + 0x200
    out = []

    def mk(p18c, p1bc, p190, hword, w4, ret, seed, a0=None):
        scr = bytearray(0x10000)
        struct.pack_into("<H", scr, 0x200 + 0x14, hword)
        struct.pack_into("<I", scr, 0x200 + 0x04, w4)
        pokes = {g + 0x18C: struct.pack("<I", p18c),
                 g + 0x1BC: struct.pack("<I", p1bc),
                 g + 0x190: struct.pack("<I", p190)}
        return _case(_regs(a0=obj if a0 is None else a0), seed=seed,
                     scratch=bytes(scr), pokes=pokes,
                     call_model={0x08295434: [ret]})

    out.append(mk(obj, 0, 0x18, 0x8020, 0, 1, 6600))
    out.append(mk(obj, 0x20, 0, 0x0020, 0, 0, 6601))
    out.append(mk(S + 0x999, 0, 0, 0x0020, 0, 0, 6602))
    out.append(mk(obj, 0, 0, 0x0020, 0, 0, 6603, a0=0))
    return out




def _pattern_scratch(seed=7):
    return bytes(((i * 31 + seed * 17) >> 3 ^ (i * 7)) & 0xFF
                 for i in range(4096)) + b"\x00" * (0x10000 - 4096)


def cases_082db53c():
    S = ae2.VMA_SCRATCH
    b5 = _img_word(0x082DB834)
    b6 = _img_word(0x082DB838)
    obj, sub, obj2, obj3 = S + 0x200, S + 0x300, S + 0x400, S + 0x600
    out = []

    def mk(state, prof, seed):
        scr = bytearray(_pattern_scratch(seed))
        # object graph in scratch
        struct.pack_into("<I", scr, 0x204, sub)       # obj+4
        struct.pack_into("<I", scr, 0x20C, obj2)      # obj+0xc
        struct.pack_into("<H", scr, 0x600, 0x40)      # obj3 hw (addr base)
        if prof == 2:
            scr[0x200 + 0x19C] = 0x55
            scr[0x200 + 0x19F] = 0x33
            scr[0x200 + 0x1A0] = 0x2A
        elif prof == 3:
            scr[0x200 + 0x19C] = 0x55
            scr[0x200 + 0x1A0] = 0x2A
        pokes = {
            b5 + 0x22C: struct.pack("<I", obj),
            b5 + 0x300: struct.pack("<I",
                                    obj3 if prof in (2, 5) else 0),
            b5 + 0x30D: bytes([1 if prof == 2 else 0]),
            b5 + 0x320: struct.pack("<I", 0xABC),
            b5 + 0x32C: bytes([2]),
            b6 + 0x20: bytes([state]),
            b6 + 0x38: struct.pack("<I", 0xDEF),
            b6 + 0x24: struct.pack("<I", obj3),
        }
        cm = {0x082DABDC: [0x60 if prof == 2 else
                           (0x20 if prof == 3 else
                            (1 if prof in (4, 5) else 0))],
              0x0830A370: [0 if prof == 2 else obj3],
              0x08309D30: [0 if prof == 2 else obj3]}
        return _case(_regs(a0=obj), seed=seed, scratch=bytes(scr),
                     pokes=pokes, call_model=cm)

    seed = 6700
    for state in (0, 1, 2, 3, 4, 5):
        for prof in (1, 2, 3):
            out.append(mk(state, prof, seed))
            seed += 1
    for state in (1, 2):
        for prof in (4, 5):
            out.append(mk(state, prof, seed))
            seed += 1
    return out


def cases_082512ac():
    S = ae2.VMA_SCRATCH
    obj, obj2, obj3 = S + 0x200, S + 0x400, S + 0x500
    lit_a = _img_word(0x08251474)
    lit_b = _img_word(0x0825147C)
    out = []
    seed = 6800

    def mk(a1, a2, a3, sd, b6=0, h4=0x98, cm=None):
        scr = bytearray(_pattern_scratch(sd))
        struct.pack_into("<I", scr, 0x200, obj2)      # [a0] -> obj2
        struct.pack_into("<H", scr, 0x400, 0x98)      # obj2 hw +0
        struct.pack_into("<H", scr, 0x400 + 4, h4)    # obj2 hw +4
        scr[0x400 + 6] = b6                           # obj2 byte +6
        struct.pack_into("<H", scr, 0x500 + 2, 0x20)  # obj3 hw +2
        scr[0x500 + 6] = 1                            # obj3 byte +6
        scr[0x500 + 7] = 0                            # obj3 byte +7
        return _case(_regs(a0=obj, a1=a1, a2=a2, a3=a3), seed=sd,
                     scratch=bytes(scr), call_model=cm)

    for idx in range(0, 16):
        for a2 in (0, 1, 2, 0xF, 0x10, 0x12):
            out.append(mk(idx, a2, obj2, seed)); seed += 1
    for idx in range(0, 16):
        out.append(mk(idx, 0, 0, seed)); seed += 1
        out.append(mk(idx, 0, obj3, seed)); seed += 1
    # obj2 field variants for the a2==0x12 sub-case chain
    for idx in (0, 1, 2, 3, 8, 9):
        out.append(mk(idx, 0x12, obj2, seed, b6=0, h4=0)); seed += 1
        out.append(mk(idx, 0x12, obj2, seed, b6=0, h4=0x100))
        seed += 1
        out.append(mk(idx, 0x12, obj2, seed, b6=5, h4=8)); seed += 1
    # literal-compare cases (51402 / 5142a blocks), idx unknown a
    # priori: sweep all case indices
    for idx in range(0, 16):
        out.append(mk(idx, lit_a, obj3, seed)); seed += 1
        out.append(mk(idx, lit_a, 0, seed)); seed += 1
        out.append(mk(idx, lit_b, obj3, seed)); seed += 1
        out.append(mk(idx, lit_b, obj3, seed,
                      cm={0x081FF2DC: [0]})); seed += 1
        out.append(mk(idx, lit_b | 0x40, obj3, seed)); seed += 1
        out.append(mk(idx, lit_b, obj3, seed,
                      cm={0x08221B84: [0]})); seed += 1
    return out


def cases_08291f68():
    S = ae2.VMA_SCRATCH
    obj, obj2 = S + 0x200, S + 0x400
    out = []
    seed = 6900

    def mk(typ, prof, sd):
        scr = bytearray(_pattern_scratch(sd))
        struct.pack_into("<I", scr, 0x204, obj2)      # [a1+4]
        scr[0x200] = typ
        cm = None
        if prof == 2:
            cm = {0x082917A8: [0x500], 0x082914B8: [1],
                  0x08283D60: [1]}
        elif prof == 3:
            cm = {0x082917A8: [0], 0x082914B8: [0],
                  0x08283D60: [1]}
        else:
            cm = {0x082917A8: [0], 0x082914B8: [0],
                  0x08283D60: [0]}
        return _case(_regs(a0=obj2, a1=obj, a2=0x55, a3=obj), seed=sd,
                     scratch=bytes(scr), call_model=cm)

    for typ in (0, 1, 2, 3, 4, 5, 6, 7, 8, 9):
        for prof in (1, 2, 3):
            out.append(mk(typ, prof, seed)); seed += 1

    # --- round 2: sub-branch steering
    def mk2(typ, sd, a0v=None, a2v=None, a1p4=None, a1p8=None,
            b40=None, b_r6=None, pokes=None, cm=None):
        scr = bytearray(_pattern_scratch(sd))
        struct.pack_into("<I", scr, 0x204,
                         obj2 if a1p4 is None else a1p4)
        scr[0x200] = typ
        if a1p8 is not None:
            struct.pack_into("<I", scr, 0x208, a1p8)
            struct.pack_into("<H", scr, 0x600 + 6, 0x10)
            if b_r6 is not None:
                scr[0x600 + 0x10 + 2] = b_r6
                scr[0x600 + 0x10 + 3] = 0x55
        if b40 is not None:
            scr[0x400 + 0x40] = b40
        return _case(_regs(a0=obj2 if a0v is None else a0v,
                           a1=obj, a2=0x55 if a2v is None else a2v,
                           a3=obj),
                     seed=sd, scratch=bytes(scr), pokes=pokes,
                     call_model=cm)

    obj4 = S + 0x600
    for typ in range(1, 9):
        out.append(mk2(typ, seed, a1p4=4,
                       cm={0x08283D60: [1]})); seed += 1
        out.append(mk2(typ, seed, a1p4=4,
                       cm={0x08283D60: [0]})); seed += 1
    for typ in range(1, 9):
        for ret in (0, 1):
            out.append(mk2(typ, seed, a1p4=0,
                           cm={0x082914B8: [ret]})); seed += 1
    for typ in range(1, 9):
        out.append(mk2(typ, seed, a0v=0)); seed += 1
    for typ in range(1, 9):
        for b40 in (0x20, 0x10, 0x00, 0x30):
            out.append(mk2(typ, seed, b40=b40)); seed += 1
    for a2v, ret, b in ((1, 0, None), (1, 5, 0x7C), (1, 5, 0),
                        (2, 0, None), (2, 5, 0x7C), (2, 5, 0),
                        (2, 5, 0x30), (2, 5, 0x31), (2, 5, 0x42)):
        for typ in range(1, 9):
            out.append(mk2(typ, seed, a2v=a2v, a1p8=obj4, b_r6=b,
                           cm={0x082917EC: [ret]})); seed += 1
    return out


def cases_082115cc():
    S = ae2.VMA_SCRATCH
    obj = S + 0x200
    out = []
    seed = 7000
    for idx in range(28):
        for a1 in (0, obj):
            scr = bytearray(_pattern_scratch(seed))
            struct.pack_into("<I", scr, 0x200, obj + 0x40)
            out.append(_case(_regs(a0=0x30000002 + idx, a1=a1,
                                   a2=obj),
                             seed=seed, scratch=bytes(scr)))
            seed += 1
    out.append(_case(_regs(a0=0x30000002 + 40, a1=0, a2=obj),
                     seed=seed, scratch=_pattern_scratch(seed)))
    return out


BUILDERS = {
    "0x08281ef2": cases_08281ef2,
    "0x08216b64": cases_08216b64,
    "0x081fa67c": cases_081fa67c,
    "0x08219828": cases_08219828,
    "0x082966b8": cases_082966b8,
    "0x08296290": cases_08296290,
    "0x08272404": cases_08272404,
    "0x0827801c": cases_0827801c,
    "0x082db53c": cases_082db53c,
    "0x082512ac": cases_082512ac,
    "0x08291f68": cases_08291f68,
    "0x082115cc": cases_082115cc,
}


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    mode = sys.argv[1] if len(sys.argv) > 1 else "std"
    only = set(sys.argv[2:])
    out = {}
    if OUT.exists():
        out = json.loads(OUT.read_text())["adjudications"]
    for addr_s, (symbol, src, size, leaf, span) in sorted(ENTRIES.items()):
        if only and addr_s not in only:
            continue
        addr = int(addr_s, 16)
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + span]
        cand = build_cand(symbol, src, addr, span, leaf)
        adj = out.get(addr_s, {"address": addr_s, "symbol": symbol})
        if mode == "std":
            verdict, detail = ae2.semantic_check_vma(
                orig, cand, addr, cases=128, returns_value=True)
            adj["extended_verdict"] = verdict
            adj["extended_detail"] = detail
            try:
                fn = gen_band.Func(addr, span, md)
            except Exception as e:
                adj["blocks_total"] = None
                adj["blocks_uncovered"] = [f"gen_band: {e}"]
                adj["adjudication"] = (f"std differential {verdict}; "
                                       "block decode unsupported")
                out[addr_s] = adj
                print(json.dumps(adj), flush=True)
                OUT.write_text(json.dumps({"adjudications": out},
                                          indent=1))
                continue
            hit, completed = std_coverage_hit(fn, orig)
            covered, uncovered = blocks_of(fn, hit)
            adj["blocks_total"] = len(fn.blocks)
            adj["blocks_covered"] = len(covered)
            adj["blocks_uncovered"] = [f"0x{b:08x}" for b in uncovered]
            adj["coverage_cases_completed"] = completed
            frame_delta = None
            if verdict != "PASS":
                frame_delta = vb.classify_frame_address(orig, cand, addr)
                if frame_delta is not None:
                    adj["frame_delta"] = frame_delta
            if frame_delta is not None and not uncovered:
                adj["adjudication"] = \
                    "confirmed C-semantic (frame-address caveat)"
            elif verdict == "PASS" and not uncovered:
                adj["adjudication"] = "confirmed C-semantic"
            elif verdict == "PASS":
                adj["adjudication"] = ("STAYS asm: differentials PASS "
                                       "but blocks unexercised: "
                                       + ", ".join(adj["blocks_uncovered"]))
            else:
                adj["adjudication"] = f"STAYS asm: differential {verdict}"
        elif mode == "dir":
            builder = BUILDERS[addr_s]
            cases = builder()
            compared, fail, hit = directed_run(orig, cand, addr, cases)
            fn = gen_band.Func(addr, span, md)
            shit, _ = std_coverage_hit(fn, orig)
            covered, uncovered = blocks_of(fn, shit | hit)
            adj["directed_compared"] = compared
            adj["directed_fail"] = fail
            adj["blocks_total"] = len(fn.blocks)
            adj["blocks_covered"] = len(covered)
            adj["blocks_uncovered"] = [f"0x{b:08x}" for b in uncovered]
            adj["adjudication"] = (
                f"directed: compared={compared} fail={fail} "
                f"blocks {len(covered)}/{len(fn.blocks)}")
        out[addr_s] = adj
        print(json.dumps(adj), flush=True)
        OUT.write_text(json.dumps({"adjudications": out}, indent=1))


if __name__ == "__main__":
    main()
