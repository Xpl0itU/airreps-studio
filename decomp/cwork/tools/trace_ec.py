#!/usr/bin/env python3
"""trace_ec — Task EC first-divergence tooling.

An event-recording twin of verify_dp.dn_run_cap (same window
setup, ITSTATE guard, callee abstraction incl. the EB window-
callee rule, call_model / env_advance semantics). In addition
to the run result it records, in execution order:

  pc_seq  — every in-window PC (original: mappable to the
            gen_band block sequence; candidate: its own
            compiled layout, disassemblable from the blob);
  events  — the observable event stream, identical in kind
            for both sides:
              ("call", target, r0, r1, r2, r3) at every
              callee abstraction,
              ("wr", addr, size, value) for every write
              outside the stack and flash windows (scratch,
              RAM windows, demand pages),
              ("ret", r0) at the sentinel return.

The first index where the two event streams differ is the
first OBSERVABLE divergence; the original's block sequence
up to that event localises the original side, and the
candidate's hot-PC set + blob disassembly localises the
candidate side.

Modes:
  gen  <addr> <idx> [cap]   generic_cases (verify_do) case
  gen2 <addr> <idx> [cap]   generic_cases2 case
  std  <addr> <idx> [cap]   ae2 std case (inputs regenerated
                            exactly as semantic_check_vma
                            builds them)
Output: JSON summary on stdout; full traces in
cwork/trace-ec-<addr>-<mode><idx>.json.
"""
import importlib.util
import json
import random
import struct
import sys
from array import array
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


vdz = _load("verify_dz", "verify_dz.py")
vdn = vdz.vdn
vdp = vdz.vdp
vdo = vdz.vdo
ae2 = vdz.ae2
IMG = vdz.IMG

EV_CAP = 400000


def ev_run(code, addr, regs_in, scratch_in, case, zero_ram=False,
           pokes=None, call_model=None, cap=300000, lo=None,
           env_advance=None, callees=None):
    """dn_run_cap twin + pc_seq / event recording. Returns
    (result, err, calls, pc_seq, events)."""
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB,
                         UC_MODE_MCLASS, UC_HOOK_MEM_INVALID,
                         UC_HOOK_CODE, UC_HOOK_MEM_WRITE,
                         UC_HOOK_MEM_READ,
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
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
               UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
               UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(cprobe.FLASH_OF_RAW0, IMG)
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
                page = paddr & ~(ae2.PAGE - 1)
                uc.mem_map(page, ae2.PAGE)
                uc.mem_write(page, ae2._seeded_page(page, case))
                demand[page] = "data"
                uc.mem_write(paddr, data)
    span_lo, span_hi = (addr if lo is None else lo), addr + len(code)
    calls = {}
    _callees = callees or ()
    it_guard = itstate_fix.make_guard(code, addr)
    pc_seq = array("I")
    events = []

    def chook(uc, address, sz, _):
        if span_lo <= address < span_hi and \
                address not in _callees:
            if it_guard is not None:
                it_guard(uc, address)
            pc_seq.append(address)
            return
        if ae2.VMA_SENTINEL <= address < ae2.VMA_SENTINEL + ae2.PAGE:
            return
        if len(events) < EV_CAP:
            events.append(("call", address,
                           uc.reg_read(UC_ARM_REG_R0),
                           uc.reg_read(UC_ARM_REG_R1),
                           uc.reg_read(UC_ARM_REG_R2),
                           uc.reg_read(UC_ARM_REG_R3)))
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
                    for aaddr, data in spec.get("abs_writes", []):
                        uc.mem_write(aaddr, data)
                    uc.reg_write(UC_ARM_REG_R0, spec.get("ret", 0))
                else:
                    uc.reg_write(UC_ARM_REG_R0, spec)
                uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
                return
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, chook)

    def whook(uc, access, address, sz, value, _):
        if ae2.VMA_STACK <= address < ae2.VMA_STACK + 0x10000:
            return
        if ae2.IMG_WINDOW[0] <= address < \
                ae2.IMG_WINDOW[0] + ae2.IMG_WINDOW[1]:
            return
        if len(events) < EV_CAP:
            events.append(("wr", address, sz,
                           value & ((1 << (8 * sz)) - 1)
                           if sz <= 8 else -1))

    uc.hook_add(UC_HOOK_MEM_WRITE, whook)
    if env_advance is not None:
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
    err = None
    try:
        uc.emu_start(addr | 1, ae2.VMA_SENTINEL, count=cap)
    except UcError as e:
        if uc.reg_read(UC_ARM_REG_PC) != ae2.VMA_SENTINEL:
            err = f"fault: {e}"
    returned = uc.reg_read(UC_ARM_REG_PC) == ae2.VMA_SENTINEL
    if returned:
        events.append(("ret", uc.reg_read(UC_ARM_REG_R0)))
        regs_out = [uc.reg_read(r) for r in reg_ids]
        sp = uc.reg_read(UC_ARM_REG_SP)
        mem = {"scratch": bytes(uc.mem_read(ae2.VMA_SCRATCH, 0x10000)),
               "stack": bytes(uc.mem_read(ae2.VMA_STACK + 0x4000,
                                          0x4000))}
        for wbase, wsize in ae2.RAM_WINDOWS:
            mem[f"win_{wbase:08x}"] = bytes(uc.mem_read(wbase, wsize))
        for page, kind in demand.items():
            if kind == "data":
                content = bytes(uc.mem_read(page, ae2.PAGE))
                if content != ae2._seeded_page(page, case):
                    mem[f"page_{page:08x}"] = content
        return (regs_out, sp, mem), None, calls, pc_seq, events
    return None, err or "did not return", calls, pc_seq, events


def std_case_inputs(addr, want):
    """Regenerate semantic_check_vma's input for std case
    `want` exactly (same rng consumption order)."""
    rng_master = random.Random(addr)
    for case in range(want + 1):
        rng = random.Random(rng_master.randrange(1 << 30) + case)
        zero_ram = (case % 4 == 3)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = ae2.VMA_SCRATCH + 0x100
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
                    regs.append(ae2.VMA_SCRATCH
                                  + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(ae2.VMA_SCRATCH
                                  + rng.randrange(0, 0x1000))
    return regs, scratch, zero_ram


def block_seq(fn, pc_seq):
    """Compress a PC sequence to (block_addr, count) runs."""
    starts = sorted(fn.blocks)
    import bisect
    out = []
    for pc in pc_seq:
        k = bisect.bisect_right(starts, pc) - 1
        b = starts[k] if k >= 0 else pc
        if out and out[-1][0] == b:
            out[-1][1] += 1
        else:
            out.append([b, 1])
    return out


def evdiff(eo, ec):
    n = min(len(eo), len(ec))
    for i in range(n):
        if eo[i] != ec[i]:
            return i
    if len(eo) != len(ec):
        return n
    return None


def disasm(code, addr, pcs, ctx=10):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    lines = {}
    for i in md.disasm(code, addr):
        lines[i.address] = f"0x{i.address:08x}  {i.mnemonic:8s} " \
                           f"{i.op_str}"
    out = []
    for pc in pcs:
        lo = max(addr, pc - 2 * ctx)
        hi = pc + 2 * ctx
        out.append(f"--- around 0x{pc:08x}")
        a = lo
        while a < hi:
            if a in lines:
                mark = ">>" if a == pc else "  "
                out.append(f"{mark} {lines[a]}")
            a += 2
    return "\n".join(out)


def run(mode, addr_s, idx, cap):
    addr = int(addr_s, 16)
    span = vdz.span_of(addr_s)
    lo = vdz.LO.get(addr_s)
    orig = IMG[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    gdp = vdz.gdp
    gdp.gen(addr, span, lo=lo)
    cand = vdn.build_cand(
        f"func_{addr:08x}", f"cwork/dp/func_{addr:08x}__{addr:08x}.c",
        addr, span, False)
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md, lo=lo)
    _slo = lo if lo is not None else addr
    callees = frozenset(
        (i.operands[0].imm & ~1)
        for i in fn.insns.values()
        if i.mnemonic.replace(".w", "") in ("bl", "blx")
        and i.operands and i.operands[0].type == 2
        and not (_slo <= (i.operands[0].imm & ~1) < addr + span))
    env = vdz.ENV_MODEL.get(addr_s)
    if mode == "gen":
        cs = vdo.generic_cases(addr, span)[idx]
    elif mode == "gen2":
        cs = vdo.generic_cases2(addr, span)[idx]
    elif mode == "std":
        regs, scratch, zero_ram = std_case_inputs(addr, idx)
        cs = {"regs": regs, "scratch_in": scratch, "case": idx,
              "zero_ram": zero_ram, "pokes": None,
              "call_model": env}
    kw = dict(cs)
    regs = kw.pop("regs")
    if env and kw.get("call_model"):
        kw["call_model"] = {**env, **kw["call_model"]}
    elif env:
        kw["call_model"] = env
    res = {}
    seqs = {}
    for name, code in (("orig", orig), ("cand", cand)):
        r, err, calls, pc_seq, events = ev_run(
            code, addr, regs, cap=cap, lo=lo, callees=callees, **kw)
        seqs[name] = (pc_seq, events)
        res[name] = {
            "returned": r is not None, "err": err,
            "insns": len(pc_seq), "events": len(events),
            "r0": (f"0x{r[0][0]:08x}" if r else None),
            "hot": [(f"0x{a:08x}", n) for a, n in
                    Counter(pc_seq).most_common(10)],
        }
    eo, ec = seqs["orig"][1], seqs["cand"][1]
    d = evdiff(eo, ec)
    res["event_divergence"] = d
    if d is not None:
        res["orig_events_around"] = [list(map(str, e))
                                      for e in eo[max(0, d - 3):d + 3]]
        res["cand_events_around"] = [list(map(str, e))
                                      for e in ec[max(0, d - 3):d + 3]]
    bo = block_seq(fn, seqs["orig"][0])
    res["orig_blocks_total"] = len(bo)
    res["orig_blocks_tail"] = [[f"0x{b:08x}", n] for b, n in bo[-14:]]
    res["cand_pc_tail"] = [f"0x{p:08x}" for p in seqs["cand"][0][-40:]]
    outp = DECOMP / f"cwork/trace-ec-{addr_s}-{mode}{idx}.json"
    full = {"summary": res,
            "orig_pc_seq": [int(p) for p in seqs["orig"][0]],
            "cand_pc_seq": [int(p) for p in seqs["cand"][0]],
            "orig_events": [list(e) for e in eo],
            "cand_events": [list(e) for e in ec],
            "orig_block_seq": [[int(b), n] for b, n in bo]}
    outp.write_text(json.dumps(full))
    res["trace_file"] = str(outp)
    print(json.dumps(res, indent=1))
    hot = [a for a, _ in res["cand"]["hot"][:4]]
    if hot:
        print(disasm(cand, addr, [int(a, 16) for a in hot], ctx=8))


if __name__ == "__main__":
    mode = sys.argv[1]
    cap = int(sys.argv[4]) if len(sys.argv) > 4 else 300000
    run(mode, sys.argv[2], int(sys.argv[3]), cap)
