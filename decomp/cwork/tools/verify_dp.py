#!/usr/bin/env python3
"""verify_dp — Task DP adjudication tooling.

Item 1 root-cause + re-adjudication for the loop-walk records
0x0827928c / 0x0827a8a0, bespoke steering for 256-511 B stays,
and fragment combined-unit adjudication. Reuses verify_do's
generic corpora and verify_dn's dn_run/build_cand.
Modes:
  repro           — re-run DO's failing directed cases (19 / 108)
                    with a PC-visit trace on orig and candidate.
  trace <addr> <caseidx> [cap] — trace one generic case.
  run  <addr> <builder> — run a bespoke builder from BUILDERS.
Output: adjudication-dp.json (incremental).
Run with the decomp-tools venv python from decomp/.
"""
import importlib.util
import json
import struct
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import itstate_fix  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
vb = _load("verify_band", "verify_band.py")
vdn = _load("verify_dn", "verify_dn.py")
vdo = _load("verify_do", "verify_do.py")

OUT = DECOMP / "cwork/adjudication-dp.json"
SPAN = {"0x0827928c": 448, "0x0827a8a0": 258, "0x0827a5f0": 376,
        "0x082186b8": 458, "0x08293718": 290}
SRC = {"0x0827928c": "cwork/band3/band-sim/func_0827928c__0827928c.c",
       "0x0827a8a0": "cwork/band3/band-sim/func_0827a8a0__0827a8a0.c",
       "0x0827a5f0": "cwork/band3/band-sim/func_0827a5f0__0827a5f0.c",
       "0x082186b8": "cwork/band3/band-sim/func_082186b8__082186b8.c",
       "0x08293718": "cwork/band3/band-sim/func_08293718__08293718.c"}


def _indirect_check(uc, target):
    """Task FB mechanism check for one intercepted
    indirect-call arrival: the instruction at LR-2 must
    decode as blx rN (16-bit Thumb register form, 0x4780
    mask) and rN must hold target|1. The Thumb bit is
    part of the mechanism, not a courtesy: an even
    pointer switches the core to ARM state at the call
    and faults both sides before any hook can abstract
    it (Task FB diagnosis, RESULTS-FB)."""
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3,
                                   UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7,
                                   UC_ARM_REG_R8, UC_ARM_REG_R9,
                                   UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12, UC_ARM_REG_SP,
                                   UC_ARM_REG_LR, UC_ARM_REG_PC)
    all_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
               UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
               UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR,
               UC_ARM_REG_PC]
    lr = uc.reg_read(UC_ARM_REG_LR)
    site = (lr & ~1) - 2
    try:
        hw = int.from_bytes(uc.mem_read(site, 2), "little")
    except Exception:
        return False
    if hw & 0xFF80 != 0x4780:
        return False
    val = uc.reg_read(all_ids[(hw >> 3) & 0xF])
    return val & ~1 == target and val & 1 == 1


def _indirect_apply(uc, spec, reg_ids):
    """Apply one indirect-call model spec (same dict/int
    semantics as the address-keyed call_model specs)."""
    from unicorn.arm_const import UC_ARM_REG_R0
    if isinstance(spec, dict):
        for regidx, off, data in spec.get("writes", []):
            b = uc.reg_read(reg_ids[regidx])
            uc.mem_write(b + off, data)
        for aaddr, data in spec.get("abs_writes", []):
            uc.mem_write(aaddr, data)
        uc.reg_write(UC_ARM_REG_R0, spec.get("ret", 0))
    else:
        uc.reg_write(UC_ARM_REG_R0, spec)


def trace_run(code, addr, regs_in, scratch_in, case, zero_ram=False,
              pokes=None, call_model=None, cap=40000, lo=None,
              callees=None, indirect_target=None):
    """dn_run twin + PC visit counter inside the span."""
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                         UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                         UC_MEM_FETCH_UNMAPPED, UC_MEM_READ_UNMAPPED,
                         UC_MEM_WRITE_UNMAPPED, UcError)
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_SP,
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
    if pokes:
        for paddr, data in pokes.items():
            try:
                uc.mem_write(paddr, data)
            except UcError:
                # Task DW: a poke into a not-yet-mapped demand
                # page (e.g. an MMIO window the original reads)
                # maps the page with its seeded content first,
                # exactly as the access hook would, then writes.
                page = paddr & ~(ae2.PAGE - 1)
                uc.mem_map(page, ae2.PAGE)
                uc.mem_write(page, ae2._seeded_page(page, case))
                demand[page] = "data"
                uc.mem_write(paddr, data)
    span_lo, span_hi = (addr if lo is None else lo), \
        addr + len(code)
    calls = {}
    visits = Counter()
    total = [0]
    icalls = [0]
    iviol = []
    # Task EB: known external call targets are abstracted
    # even inside the run window (see ae2_probe._run_vma).
    _callees = callees or ()
    # Task EA: ITSTATE-residue guard (see itstate_fix.py).
    it_guard = itstate_fix.make_guard(code, addr)
    # Task EG: abstraction re-entry guard (itstate_fix).
    _arrival = itstate_fix.ArrivalTracker()

    def chook(uc, address, sz, _):
        total[0] += 1
        if span_lo <= address < span_hi and \
                (address not in _callees or
                 not _arrival.is_call_arrival(uc, address)):
            if it_guard is not None:
                it_guard(uc, address)
            visits[address] += 1
            _arrival.note(address)
            return
        if ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + ae2.PAGE:
            return
        if indirect_target is not None and \
                address == indirect_target and \
                call_model and "indirect_call" in call_model:
            # Task FB indirect-call model: mechanism-check
            # the arrival, then apply the case's declared
            # spec on its own occurrence counter (never
            # shared with an address-keyed model).
            if not _indirect_check(uc, indirect_target):
                iviol.append(
                    "indirect-call violation: arrival at "
                    f"0x{address:08x} not via a checked "
                    "blx rN holding target|1")
                uc.emu_stop()
                return
            vals = call_model["indirect_call"]
            n = icalls[0]
            icalls[0] = n + 1
            _indirect_apply(uc, vals[min(n, len(vals) - 1)],
                            reg_ids)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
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
                        b = uc.reg_read(reg_ids[regidx])
                        uc.mem_write(b + off, data)
                    # Task DZ: absolute-address side effects
                    # (see verify_dn.dn_run's note).
                    for aaddr, data in spec.get("abs_writes", []):
                        uc.mem_write(aaddr, data)
                    uc.reg_write(UC_ARM_REG_R0, spec.get("ret", 0))
                else:
                    uc.reg_write(UC_ARM_REG_R0, spec)
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
                return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, chook)
    from unicorn.arm_const import (UC_ARM_REG_R1, UC_ARM_REG_R2,
                                   UC_ARM_REG_R3, UC_ARM_REG_R4,
                                   UC_ARM_REG_R5, UC_ARM_REG_R6,
                                   UC_ARM_REG_R7, UC_ARM_REG_R8,
                                   UC_ARM_REG_R9, UC_ARM_REG_R10,
                                   UC_ARM_REG_R11, UC_ARM_REG_R12)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
               UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10,
               UC_ARM_REG_R11, UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs_in):
        uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
    err = None
    try:
        uc.emu_start(addr | 1, ae2.VMA_SENTINEL, count=cap)
    except UcError as e:
        err = str(e)
    if iviol:
        return False, total[0], visits, iviol[0]
    returned = uc.reg_read(UC_ARM_REG_PC) == ae2.VMA_SENTINEL
    return returned, total[0], visits, err


def dn_run_cap(code, addr, regs_in, scratch_in, case, zero_ram=False,
               pokes=None, call_model=None, hit=None, cap=40000,
               lo=None, env_advance=None, callees=None, sp_shift=0,
               frame_pokes=None, indirect_target=None):
    """vdn.dn_run twin with a configurable instruction cap.
    Task DP item 1 root cause: DO's 'candidate did not return'
    cases are cap artefacts — the originals return at
    36.5k/39.2k insns (cap 40k) while the sim-backend candidates
    need ~58k/60k for the same cyclic walks."""
    import unicorn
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
    if pokes:
        for paddr, data in pokes.items():
            try:
                uc.mem_write(paddr, data)
            except UcError:
                # Task DW: a poke into a not-yet-mapped demand
                # page (e.g. an MMIO window the original reads)
                # maps the page with its seeded content first,
                # exactly as the access hook would, then writes.
                page = paddr & ~(ae2.PAGE - 1)
                uc.mem_map(page, ae2.PAGE)
                uc.mem_write(page, ae2._seeded_page(page, case))
                demand[page] = "data"
                uc.mem_write(paddr, data)
    span_lo, span_hi = (addr if lo is None else lo), \
        addr + len(code)
    calls = {}
    icalls = [0]
    iviol = []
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
        if indirect_target is not None and \
                address == indirect_target and \
                call_model and "indirect_call" in call_model:
            # Task FB indirect-call model (see trace_run).
            if not _indirect_check(uc, indirect_target):
                iviol.append(
                    "indirect-call violation: arrival at "
                    f"0x{address:08x} not via a checked "
                    "blx rN holding target|1")
                uc.emu_stop()
                return
            vals = call_model["indirect_call"]
            n = icalls[0]
            icalls[0] = n + 1
            _indirect_apply(uc, vals[min(n, len(vals) - 1)],
                            reg_ids)
            uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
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
                        b = uc.reg_read(reg_ids[regidx])
                        uc.mem_write(b + off, data)
                    # Task DZ: absolute-address side effects
                    # (see verify_dn.dn_run's note).
                    for aaddr, data in spec.get("abs_writes", []):
                        uc.mem_write(aaddr, data)
                    uc.reg_write(UC_ARM_REG_R0, spec.get("ret", 0))
                else:
                    uc.reg_write(UC_ARM_REG_R0, spec)
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
                return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, chook)
    if frame_pokes:
        # Task EI: frame-poke model (frame_poke.py) —
        # candidate-only; see verify_dn.dn_run's note.
        import frame_poke as _fp
        _fp.FramePoker(frame_pokes).install(uc)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
               UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10,
               UC_ARM_REG_R11, UC_ARM_REG_R12]
    if env_advance is not None:
        # Task DZ: env_advance = {"addr", "step"} (see
        # verify_dn.dn_run's note).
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
    uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000 + sp_shift)
    uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
    try:
        uc.emu_start(addr | 1, ae2.VMA_SENTINEL, count=cap)
    except UcError as e:
        if uc.reg_read(UC_ARM_REG_PC) != ae2.VMA_SENTINEL:
            return None, f"fault: {e}", None
    if iviol:
        return None, iviol[0], None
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


# Task ES: case indices explained by the saved-register
# slot model in the most recent directed_run_cap call
# (same reporting pattern as vdn.frame_deltas_used).
saved_slot_explained = []


def _slot_explains(o, c, entry, push):
    """Task ES saved-register slot model (directed corpora
    only, per-record declared in verify_dz.SAVED_SLOT): the
    original's exit callee-saved registers are its popped
    stack slots, which its own in-frame writes may have
    overwritten; the compiled candidate's exit registers are
    ABI-restored entry values, so the two can differ exactly
    where the original's saved slot no longer holds the
    entry value. A diff is explained iff SP and non-stack
    memory agree, every differing compared register is in
    the entry push list, the candidate's exit value equals
    the entry value, and the original's exit value equals
    the word at that register's saved slot in the
    original's final stack image."""
    if o[1] != c[1]:
        return False
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    if om != cm:
        return False
    diffs = [i for i in [0] + list(range(4, 12))
             if o[0][i] != c[0][i]]
    if not diffs:
        return False
    stk = o[2].get("stack")
    if stk is None:
        return False
    base = ae2.VMA_STACK + 0x4000
    sp0 = ae2.VMA_STACK + 0x8000
    n = len(push)
    for i in diffs:
        if i not in push or c[0][i] != entry[i]:
            return False
        off = sp0 - 4 * (n - push.index(i)) - base
        if off < 0 or off + 4 > len(stk):
            return False
        if int.from_bytes(stk[off:off + 4], "little") != o[0][i]:
            return False
    return True


def directed_run_cap(orig, cand, addr, cases, cap=300000,
                     returns_value=True, lo=None,
                     relativize_frame=False, callees=None,
                     cand_sp_shift=0, saved_push=None,
                     indirect_target=None):
    hit = set()
    compared = 0
    # Task FB: a case may declare the indirect-call model
    # only for a record with a registered target; a
    # declaration without one is a case failure, never a
    # silent plain abstraction.
    if indirect_target is None and any(
            "indirect_call" in (cs.get("call_model") or {})
            for cs in cases):
        return 0, "indirect_call declared but the record " \
                  "has no INDIRECT_CALL target", hit
    for idx, cs in enumerate(cases):
        kw = dict(cs)
        kw.pop("regs")
        # Task EI: frame_pokes are candidate-side state;
        # the original receives them as absolute stack
        # pokes (frame_poke.py).
        import frame_poke as _fp
        fp = kw.pop("frame_pokes", None)
        okw = dict(kw)
        if fp:
            merged = dict(okw.get("pokes") or {})
            merged.update(_fp.absolute_pokes(fp))
            okw["pokes"] = merged
        o, oe, _ = dn_run_cap(orig, addr, cs["regs"], cap=cap, hit=hit,
                              lo=lo, callees=callees,
                              indirect_target=indirect_target, **okw)
        if o is None:
            # Task FB: a model violation on the original
            # side fails the case; it is not a skippable
            # non-completion.
            if oe and oe.startswith("indirect-call violation"):
                return compared, f"case {idx}: {oe}", hit
            continue
        c, ce, _ = dn_run_cap(cand, addr, cs["regs"], cap=cap, lo=lo,
                              callees=callees, sp_shift=cand_sp_shift,
                              frame_pokes=fp,
                              indirect_target=indirect_target, **kw)
        if c is None:
            return compared, f"case {idx}: candidate {ce} " \
                             f"where original completed", hit
        if cand_sp_shift:
            # Task EG frame-base alignment: the candidate ran
            # with its stack base shifted by the declared
            # frame delta; normalise its final SP back to
            # the caller's frame before comparing.
            c = (c[0], c[1] - cand_sp_shift, c[2])
        why = vdn.compare(o, c, returns_value,
                          relativize_frame=relativize_frame)
        if why and saved_push and not cand_sp_shift and \
                _slot_explains(o, c, cs["regs"], saved_push):
            saved_slot_explained.append(idx)
            compared += 1
            continue
        if why:
            return compared, f"case {idx}: {why}", hit
        compared += 1
    return compared, None, hit


def get_case(addr_s, idx):
    addr = int(addr_s, 16)
    cases = vdo.generic_cases(addr, SPAN[addr_s])
    return cases[idx]


def cmd_repro(addr_s, idx):
    addr = int(addr_s, 16)
    span = SPAN[addr_s]
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    cand = vdn.build_cand(f"func_{addr:08x}", SRC[addr_s], addr, span,
                          False)
    cs = get_case(addr_s, idx)
    print(f"case {idx}: regs={[hex(r) for r in cs['regs'][:4]]} "
          f"call_model={cs.get('call_model')} seed={cs.get('case')}")
    for name, code in (("orig", orig), ("cand", cand)):
        kw = dict(cs)
        regs = kw.pop("regs")
        ret, total, visits, err = trace_run(code, addr, regs, **kw)
        top = visits.most_common(8)
        print(f"  {name}: returned={ret} insns={total} err={err}")
        print(f"    hot: {[(hex(a), n) for a, n in top]}")


def _regs(a0=0, a1=0, a2=0, a3=0):
    S = ae2.VMA_SCRATCH
    r = [S + 0x100 + 4 * k for k in range(13)]
    r[0], r[1], r[2], r[3] = a0, a1, a2, a3
    return r


def _case(regs, seed=7000, zero_ram=False, pokes=None, call_model=None,
          scratch=None):
    return {"regs": regs,
            "scratch_in": scratch if scratch is not None
            else b"\x00" * 0x10000,
            "case": seed, "zero_ram": zero_ram, "pokes": pokes,
            "call_model": call_model}


def cases_0827928c_bespoke():
    """Valid-object corpora for the two blocks the generic corpus
    never reaches: 0x0827935e (record-loop tail: allocation's
    halfword+4 still 0 -> log call) and 0x08279430 (0x40 list
    walk: removed node's next is NULL)."""
    S = ae2.VMA_SCRATCH
    G = 0x142086D0
    T1, T2 = S + 0x1000, S + 0x1200
    OBJ = S + 0x2000
    out = []
    # --- type 0x20, count=1, no table match, OBJ hw+4 == 0 -> 935e
    scr = bytearray(0x10000)
    buf = 0x400
    scr[buf] = 1                                   # count byte
    rec = buf + 1
    struct.pack_into("<H", scr, rec, 0x7777)       # record key hw
    for j in range(0x2d):
        scr[rec + j] = (0x40 + j) & 0xFF
    struct.pack_into("<H", scr, rec, 0x7777)
    struct.pack_into("<H", scr, T1 - S, 0x1111)    # table1: no match
    struct.pack_into("<H", scr, T2 - S, 0x2222)
    pokes = {G + 4: struct.pack("<I", T1), G + 8: struct.pack("<I", T2)}
    cm = {0x082828F4: [OBJ], 0x0828380C: [0], 0x08272104: [0],
          0x082824B0: [0], 0x081FC7FC: [0], 0x081FC2E4: [0],
          0x08283798: [0], 0x081FD6EC: [0], 0x0826BBEC: [0]}
    out.append(_case(_regs(0x20, S + 0x300, S + buf, 0), seed=7100,
                     pokes=pokes, call_model=cm, scratch=bytes(scr)))
    # variant: table match at index 0 -> OBJ hw+4 set (skips 935e)
    scr2 = bytearray(scr)
    struct.pack_into("<H", scr2, T1 - S, 0x7777)
    struct.pack_into("<H", scr2, OBJ - S + 4, 0)
    out.append(_case(_regs(0x20, S + 0x300, S + buf, 0), seed=7101,
                     pokes=pokes, call_model=cm, scratch=bytes(scr2)))
    # --- type 0x40, single node, byte+0x76 != 0, next NULL -> 9430
    HG = 0x14241518
    N1 = S + 0x3000
    scr3 = bytearray(0x10000)
    scr3[N1 - S + 0x76] = 0x55
    struct.pack_into("<I", scr3, N1 - S, 0)
    pokes3 = {HG + 0x30: struct.pack("<I", N1)}
    cm3 = {0x0827161C: [0], 0x081FC2E4: [0]}
    out.append(_case(_regs(0x40, S + 0x300, 0, 0), seed=7102,
                     pokes=pokes3, call_model=cm3, scratch=bytes(scr3)))
    # variant: two nodes, first byte==0 (kept), second removed w/ NULL
    N2 = S + 0x3100
    scr4 = bytearray(0x10000)
    struct.pack_into("<I", scr4, N1 - S, N2)
    scr4[N1 - S + 0x76] = 0
    struct.pack_into("<I", scr4, N2 - S, 0)
    scr4[N2 - S + 0x76] = 0x55
    out.append(_case(_regs(0x40, S + 0x300, 0, 0), seed=7103,
                     pokes=pokes3, call_model=cm3, scratch=bytes(scr4)))
    return out


def cases_0827a8a0_bespoke():
    """Valid-object corpora for the type==4 and type==2 paths and
    the loop-B 0x0827a98a exit.

    Termination subtlety (found in DP): the reload-head loops
    (type 4 byte dispatch, type 2 bit-1 scan) only terminate
    because the real callees unlink the visited node. A callee
    write-model can only write via AAPCS argument registers, so
    the head struct is aliased onto its first node: node N sits
    at H+4, hence [H+4] IS N's next field, the type halfword is
    at N+0x10 and the node halfword at N+0x14 (distinct slots).
    A callee write via r0 (the node) to [r0] then clears exactly
    the head pointer the loop reloads."""
    S = ae2.VMA_SCRATCH
    H = S + 0x200
    N = H + 4
    X = S + 0x600
    CLR_NEXT = {"ret": 0, "writes": [(0, 0, struct.pack("<I", 0))]}
    out = []
    seed = 7200

    def alias(typ, node_hw, node_byte, cm, extra=None):
        scr = bytearray(0x10000)
        struct.pack_into("<I", scr, N - S, N)          # [H+4] = N
        struct.pack_into("<H", scr, N - S + 0x10, typ)
        struct.pack_into("<H", scr, N - S + 0x14, node_hw)
        scr[N - S + 0x1E] = node_byte
        if extra:
            extra(scr)
        return _case(_regs(H, 0xAAAA, 0, 0), seed=seed,
                     scratch=bytes(scr), call_model=cm)

    # type 4, [H+0x3c] != 0 -> 8c0/8c4; node byte>3 -> c750 unlinks
    def ex1(scr):
        struct.pack_into("<I", scr, N - S + 0x38, X)
    out.append(alias(4, 0, 5,
                     {0x0827C750: [CLR_NEXT], 0x08281C04: [0],
                      0x0827A87C: [0], 0x081FC2E4: [0]}, ex1))
    seed += 1
    # type 4, byte==0 hw bit0 set -> c688 clears node hw (write via
    # r0 at +0x14); second visit byte==0 hw==0 -> c6e8 unlinks
    CLR_HW = {"ret": 0, "writes": [(0, 0x14, struct.pack("<H", 0))]}
    out.append(alias(4, 1, 0,
                     {0x0827C688: [CLR_HW], 0x0827C6E8: [CLR_NEXT],
                      0x0827A87C: [0], 0x081FC2E4: [0]}))
    seed += 1
    # type 4, byte==0 hw bit0 clear -> c6e8 directly
    out.append(alias(4, 0, 0,
                     {0x0827C6E8: [CLR_NEXT], 0x0827A87C: [0],
                      0x081FC2E4: [0]}))
    seed += 1
    # type 4, byte==2 -> c6e8
    out.append(alias(4, 0, 2,
                     {0x0827C6E8: [CLR_NEXT], 0x0827A87C: [0],
                      0x081FC2E4: [0]}))
    seed += 1
    # type 2, node bit1 set -> function clears it, c6e8 unlinks
    out.append(alias(2, 2, 0,
                     {0x0827C6E8: [CLR_NEXT], 0x081FC2E4: [0]}))
    seed += 1
    # type 2, first node bit1 clear -> advance (95a) via [N] to a
    # second node (at X) whose bit1 is set; c6e8 write via r0
    # zeroes its next; reload still yields it once, bit1 now
    # cleared by the function itself, advance to NULL -> exit
    def ex6(scr):
        struct.pack_into("<I", scr, N - S, X)
        struct.pack_into("<H", scr, X - S + 0x14, 2)
        struct.pack_into("<I", scr, X - S, X)
    out.append(alias(2, 0, 0,
                     {0x0827C6E8: [CLR_NEXT], 0x081FC2E4: [0]}, ex6))
    seed += 1

    # --- loop B (type 1): plain layout, no aliasing needed
    N1 = S + 0x400

    def mkB(node_hw, x_hw, head_hw, c2b0_ret):
        scr = bytearray(0x10000)
        struct.pack_into("<H", scr, 0x200 + 0x14, head_hw)
        struct.pack_into("<I", scr, 0x200 + 4, N1)
        struct.pack_into("<I", scr, N1 - S, 0)
        struct.pack_into("<H", scr, N1 - S + 0x14, node_hw)
        struct.pack_into("<H", scr, X - S + 0x10, x_hw)
        cm = {0x0827A170: [X], 0x0827C2B0: [c2b0_ret],
              0x081FC2E4: [0]}
        return _case(_regs(H, 0xAAAA, 0, 0), seed=seed,
                     scratch=bytes(scr), call_model=cm)

    # bit2 set; X hw > head hw; c2b0 returns the 0x0827a912
    # literal (r6 reload) -> 98a exit
    out.append(mkB(4, 0x100, 1, 0x03FFFFF2)); seed += 1
    # bit2 set; head hw >= X hw -> c2b0(0x34) -> advance to NULL
    out.append(mkB(4, 0, 0x400, 0)); seed += 1
    return out


def cases_0827a5f0_bespoke():
    """Block 0x0827a728 is the match-found exit of the scan over
    the array ext_081fd9d0 fills into the caller's frame slot
    (sp+0xc). Model fd9d0 with a write of one entry pointer via
    its r0 (the slot address) and return count 1; the entry's
    halfword+2 equals the a1 key. The 20-entry RAM pointer table
    at 0x142414B8 is zeroed so the earlier scan finds nothing,
    and a1 is chosen off the flash table's key set."""
    S = ae2.VMA_SCRATCH
    ENT = S + 0x400
    TBL = S + 0x380
    OBJ = S + 0x200
    scr = bytearray(0x10000)
    struct.pack_into("<H", scr, ENT - S + 2, 0xBEEF)
    struct.pack_into("<I", scr, TBL - S, ENT)
    struct.pack_into("<H", scr, OBJ - S + 0x1C, 0)
    pokes = {0x142414B8: b"\x00" * 80}
    cm = {0x081FD9D0: [{"ret": 1,
                        "writes": [(0, 0, struct.pack("<I", TBL))]}],
          0x0828380C: [0], 0x081FC2E4: [0], 0x0827A140: [0],
          0x081FC33C: [0], 0x0828380C: [0]}
    return [_case(_regs(OBJ, 0xBEEF, S + 0x300, 0), seed=7300,
                  pokes=pokes, call_model=cm, scratch=bytes(scr))]


def cases_082186b8_bespoke():
    """Blocks 0x0821876e/8774/877c sit in the third table scan,
    gated on entry fields +0x238/+0x240 both being zero. The
    table at 0x14233170 is RAM: zero it wholesale via pokes and
    sweep the dispatch argument."""
    out = []
    pokes = {0x14233170: b"\x00" * 0x900}
    for i, a0 in enumerate((0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12)):
        out.append(_case(_regs(a0, 0, 0, 0), seed=7400 + i,
                         pokes=pokes))
    return out


def cases_08293718_bespoke():
    """TBB dispatch on byte[record+4] (table at 0x082937a8,
    target = 0x082937a8 + 2*byte): value 1 -> 0x082937b6 (with
    byte[record]==0x0d -> 0x082937bc), 2 -> 0x082937de,
    12 -> 0x08293836. Prereqs: a0 != 0 and ext_0827bd10
    returning nonzero."""
    S = ae2.VMA_SCRATCH
    REC = S + 0x200
    OBJ = S + 0x400
    out = []
    cm = {0x0827BD10: [1], 0x082832D0: [0], 0x082832EC: [0],
          0x08281B58: [0], 0x08309DE0: [0], 0x081FC2E4: [0],
          0x0827BCEC: [OBJ]}
    for i, v in enumerate((1, 2, 12)):
        scr = bytearray(0x10000)
        scr[REC - S] = 0x0D
        struct.pack_into("<H", scr, REC - S + 2, 0x10)
        scr[REC - S + 4] = v
        for j in range(0x20):
            scr[REC - S + 8 + j] = (0x30 + j) & 0xFF
        out.append(_case(_regs(OBJ, REC, 0, 0), seed=7500 + i,
                         call_model=cm, scratch=bytes(scr)))
    return out


BESPOKE = {"0x0827928c": cases_0827928c_bespoke,
           "0x0827a8a0": cases_0827a8a0_bespoke,
           "0x0827a5f0": cases_0827a5f0_bespoke,
           "0x082186b8": cases_082186b8_bespoke,
           "0x08293718": cases_08293718_bespoke}


def cmd_bespoke_only(addr_s):
    addr = int(addr_s, 16)
    span = SPAN[addr_s]
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    cand = vdn.build_cand(f"func_{addr:08x}", SRC[addr_s], addr, span,
                          False)
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    bcomp, bfail, bhit = directed_run_cap(
        orig, cand, addr, BESPOKE[addr_s](), cap=300000)
    print(json.dumps({
        "address": addr_s, "bespoke_compared": bcomp,
        "bespoke_fail": bfail,
        "bespoke_hit": [f"0x{h:08x}" for h in sorted(bhit)]}))


def cmd_bespoke(addr_s):
    addr = int(addr_s, 16)
    span = SPAN[addr_s]
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    cand = vdn.build_cand(f"func_{addr:08x}", SRC[addr_s], addr, span,
                          False)
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    shit, _ = vdn.std_coverage_hit(fn, orig)
    gcomp, gfail, ghit = directed_run_cap(
        orig, cand, addr, vdo.generic_cases(addr, span), cap=300000)
    bcomp, bfail, bhit = directed_run_cap(
        orig, cand, addr, BESPOKE[addr_s](), cap=300000)
    covered, uncovered = vdn.blocks_of(fn, shit | ghit | bhit)
    print(json.dumps({
        "address": addr_s, "generic_compared": gcomp,
        "generic_fail": gfail, "bespoke_compared": bcomp,
        "bespoke_fail": bfail, "blocks_total": len(fn.blocks),
        "blocks_covered": len(covered),
        "blocks_uncovered": [f"0x{b:08x}" for b in uncovered]}))


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "repro":
        cmd_repro("0x0827928c", 19)
        cmd_repro("0x0827a8a0", 108)
    elif mode == "trace":
        cmd_repro(sys.argv[2], int(sys.argv[3]))
    elif mode == "bespoke":
        cmd_bespoke(sys.argv[2])
    elif mode == "bespoke-only":
        cmd_bespoke_only(sys.argv[2])
