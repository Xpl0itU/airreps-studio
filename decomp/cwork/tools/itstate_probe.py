#!/usr/bin/env python3
"""itstate_probe — Task EA item 2: the Unicorn ITSTATE
artefact (RESULTS-DZ section 4).

0x082f50a0 std case 0: the candidate's pair-head load at
cand+0x9E records zero executions under the harness while
its neighbours record one each, and CPSR ITSTATE reads a
stale 0x12 across the loop head. DZ exonerated the candidate
(byte-exact in isolation). This probe reproduces case 0
exactly (ae2 semantic_check_vma's case generation) and
instruments the candidate run:

  repro   — PC visit counts (verify_dp.trace_run) for orig
            and candidate on case 0.
  track   — per-instruction CPSR ITSTATE sampled in the
            code hook vs an architectural IT tracker over
            the executed stream (capstone); first divergence
            wins.
  flush   — trace_run variant that drops Unicorn's TB
            cache for the span at every visit to a watch
            address (does forced retranslation fix it?).
  isolate — candidate bytes in a minimal map (no image, no
            RAM windows, no code hook): DZ's isolation
            configuration, for contrast.
"""
import importlib.util
import json
import random
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
vdn = _load("verify_dn", "verify_dn.py")
vdo = _load("verify_do", "verify_do.py")
vdp = _load("verify_dp", "verify_dp.py")
gdp = _load("gen_dp", "gen_dp.py")

IMG = cprobe.IMAGE.read_bytes()
ADDR = 0x082F50A0
SPAN = 762


def build():
    orig = IMG[ADDR - cprobe.FLASH_OF_RAW0:
               ADDR - cprobe.FLASH_OF_RAW0 + SPAN]
    gdp.gen(ADDR, SPAN)
    cand = vdn.build_cand("func_082f50a0",
                          "cwork/dp/func_082f50a0__082f50a0.c",
                          ADDR, SPAN, False)
    return orig, cand


def std_case(case):
    """ae2.semantic_check_vma's exact case generation."""
    rng_master = random.Random(ADDR)
    seed = rng_master.randrange(1 << 30)
    for _ in range(case):
        seed = rng_master.randrange(1 << 30)
    rng = random.Random(seed + case)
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
                regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
            elif kind == 2:
                regs.append(rng.randrange(0, 2 ** 32))
            else:
                regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x1000))
    return regs, scratch, zero_ram


def cmd_repro():
    orig, cand = build()
    regs, scratch, zr = std_case(0)
    print("case0 regs:", [hex(r) for r in regs])
    for name, code in (("orig", orig), ("cand", cand)):
        ret, total, visits, err = vdp.trace_run(
            code, ADDR, regs, scratch, 0, zero_ram=zr, cap=40000)
        print(f"{name}: returned={ret} insns={total} err={err}")
        for off in range(0x90, 0xB0, 2):
            a = ADDR + off
            if visits.get(a):
                print(f"   +0x{off:02x} {a:#010x}: {visits[a]}")
        print(f"   +0x9e load visits: {visits.get(ADDR + 0x9E, 0)}")


def itstate_of(cpsr):
    return (((cpsr >> 25) & 0x3) << 6) | ((cpsr >> 10) & 0x3F)


class ITTracker:
    """Architectural ITSTATE over an executed stream.
    State before an instruction executes: (cond, mask) with
    mask's low bit marking the last arm. After an IT insn of
    length n: mask = encoding, arms consume mask[3:0]... we
    track the raw 8-bit ITSTATE value as ARM ARM defines:
    ITSTATE[7:5] = cond[3:1] ++ ... simpler: keep the list of
    pending (cond, firstcond-bit) per arm: at each non-IT
    insn, if pending, the insn's effective cond is pending[0]
    possibly inverted per its mask bit; ITSTATE encoding:
    bits[7:2] hold cond+mask history. We only need the
    *encoded* value to compare with CPSR: encoding after
    `it` with cond c and mask m (4 bits, m[0]=1): ITSTATE =
    (c << 4) | m, where c is 4-bit with c[0] the T/E bit
    base... The canonical encoding: ITSTATE[7:5]=cond[3:1],
    ITSTATE[4:0] = mask[3:0]<<1 | cond[0]... For comparison
    purposes we reconstruct: pending arms list of effective
    conds; the encoded ITSTATE's low 5 bits are the shift
    register. Implement per ARM ARM: on IT insn, ITSTATE =
    (cond & 0xF) << 4 | mask... let me instead track the
    shift register directly: state s (8 bits). IT insn:
    s = (firstcond << 4) | mask4 where firstcond is the
    4-bit condition field and mask4 the 4-bit mask (bit0=1).
    Each subsequent insn: s = (s & 0xE0) | ((s & 0x1F) << 1)
    truncated to 8 bits with bit pattern: new low5 =
    (old low5 << 1) & 0x1F... ARM: ITSTATE[4:0] shifts left
    by 1 each arm, ITSTATE[7:5] unchanged until empty."""

    def __init__(self):
        self.s = 0

    def before(self):
        return self.s

    def step(self, insn):
        m = insn.mnemonic.lower().replace(".w", "")
        if m in gen_band.IT_MNS or (m.startswith("it") and
                                    len(m) <= 4 and
                                    all(c in "te" for c in m[2:])):
            # parse from raw bytes: IT is 16-bit: 1011 1111
            # cond[3:0] mask[3:0]
            b = insn.bytes
            hw = b[0] | (b[1] << 8)
            cond = (hw >> 8) & 0xF
            mask = hw & 0xF
            self.s = ((cond << 4) | mask) & 0xFF
            return
        if self.s & 0x1F:
            low = (self.s & 0x1F) << 1
            self.s = (self.s & 0xE0) | (low & 0x1F)
            if self.s & 0x1F == 0:
                self.s = 0


def cmd_track():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB,
                         UC_MODE_MCLASS, UC_HOOK_CODE,
                         UC_HOOK_MEM_INVALID, UcError)
    from unicorn.arm_const import UC_ARM_REG_CPSR, \
        UC_ARM_REG_PC, UC_ARM_REG_LR, UC_ARM_REG_SP
    orig, cand = build()
    regs, scratch, zr = std_case(0)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    insns = {}
    for i in md.disasm(cand, ADDR):
        insns[i.address] = i
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    img = IMG
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(cprobe.FLASH_OF_RAW0, img)
    uc.mem_write(ADDR, cand)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_map(wbase, wsize)
        uc.mem_write(wbase, b"\x00" * wsize if zr
                     else ae2._seeded_window(wbase, wsize, 0))
    uc.mem_map(ae2.VMA_STACK, 0x10000)
    uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
    uc.mem_write(ae2.VMA_SCRATCH, scratch)
    uc.mem_map(ae2.VMA_SENTINEL, ae2.PAGE)
    uc.mem_write(ae2.VMA_SENTINEL, b"\x70\x47" * (ae2.PAGE // 2))

    def hook(uc, access, address, sz, value, _):
        from unicorn import UC_MEM_FETCH_UNMAPPED, \
            UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED
        page = address & ~(ae2.PAGE - 1)
        try:
            uc.mem_map(page, ae2.PAGE)
        except UcError:
            return False
        if access == UC_MEM_FETCH_UNMAPPED:
            uc.mem_write(page, b"\x70\x47" * (ae2.PAGE // 2))
        else:
            uc.mem_write(page, ae2._seeded_page(page, 0))
        return True

    uc.hook_add(UC_HOOK_MEM_INVALID, hook)
    tracker = ITTracker()
    state = {"div": None, "n": 0, "stream": []}

    def chook(uc, address, size, _):
        state["n"] += 1
        if not (ADDR <= address < ADDR + SPAN):
            if ae2.VMA_SENTINEL <= address < \
                    ae2.VMA_SENTINEL + ae2.PAGE:
                return
            uc.reg_write(UC_ARM_REG_PC,
                         uc.reg_read(UC_ARM_REG_LR))
            return
        cpsr = uc.reg_read(UC_ARM_REG_CPSR)
        uni = itstate_of(cpsr)
        exp = tracker.before()
        state["stream"].append((address, uni, exp))
        if state["div"] is None and uni != exp:
            state["div"] = (state["n"], address, uni, exp,
                            list(state["stream"][-14:]))
        insn = insns.get(address)
        if insn is not None:
            tracker.step(insn)

    uc.hook_add(UC_HOOK_CODE, chook)
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3,
                                   UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7,
                                   UC_ARM_REG_R8, UC_ARM_REG_R9,
                                   UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
               UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
               UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs):
        uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, ae2.VMA_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, ae2.VMA_SENTINEL | 1)
    try:
        uc.emu_start(ADDR | 1, ae2.VMA_SENTINEL, count=40000)
    except UcError as e:
        print("emu error:", e)
    print("returned:", uc.reg_read(UC_ARM_REG_PC) == ae2.VMA_SENTINEL,
          "insns hooked:", state["n"])
    if state["div"]:
        n, a, uni, exp, ctx = state["div"]
        print(f"FIRST ITSTATE DIVERGENCE at hooked insn {n}, "
              f"pc {a:#010x}: unicorn ITSTATE={uni:#04x} "
              f"architectural={exp:#04x}")
        for pc, u, e in ctx:
            i = insns.get(pc)
            print(f"   {pc:#010x} uni={u:#04x} exp={e:#04x}  "
                  f"{i.mnemonic} {i.op_str}" if i else
                  f"   {pc:#010x} uni={u:#04x} exp={e:#04x}  ?")
    else:
        print("no ITSTATE divergence observed in hook stream")


if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "repro":
        cmd_repro()
    elif mode == "track":
        cmd_track()
