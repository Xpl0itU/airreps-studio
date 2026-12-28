#!/usr/bin/env python3
"""Boot-region C-candidate probe (Task BY promotion tranche).

For each function in a manifest (JSON), this tool:

  1. extracts the ORIGINAL bytes from the pre-tranche source build
     (decomp/build/bootregion/probe-baseline.bin — the region built
     from the checked-in asm-bytes source BEFORE this tranche touched
     it; byte-identical to the corrected re-capture by the
     bootregion_build.py --verify gate, which is the tranche's final
     check and the only sanctioned reader of the capture itself.
     This probe never reads the capture.);

  2. compiles the candidate C source with the compiler ladder
     (GCC 13.2.1, GCC 15.2.1, LLVM-ET-Arm 19.1.5 clang) at
     -Os/-O2/-O1/-O0 and extracts the candidate's bytes:
       - object mode (leaves): the .text.func_<vma> section the
         candidate declares via a section attribute;
       - VMA mode (non-leaves): link at the function's real VMA,
         binding every undefined symbol named boot_<addr8> or
         ext_<addr8> to that address (the cprobe.py route);

  3. byte-compares the full span (code + literal pool) and, for
     leaves that fail the byte tier, runs the Unicorn semantic
     differential (pipeline.py's model, generalised: pages are
     mapped on demand at whatever absolute address the code touches
     — the bootloader's MMIO/RAM windows — with identical seeded
     contents for both runs; final registers + all touched memory
     are compared). INCONCLUSIVE never counts as a pass.

Tier assignment per function: C-byte if any (compiler, opt)
byte-matches the full span; else C-semantic on a semantic PASS
(leaves only); else asm with the recorded classification.

Usage:
  bootregion_probe.py --manifest <json> [--compilers gcc13,gcc15,llvm-et]
                      [--semantic] [--out results.json]

Manifest: {"functions": [{"address": "0x........", "symbol":
  "boot_........", "source": "<path relative to decomp/>",
  "size": <bytes>, "leaf": true|false}]}
Candidate convention: the C function is named <symbol> and placed
in section ".text.func_<vma8>" via a section attribute.
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
BUILD = DECOMP / "build" / "bootregion-probe"
BASELINE = DECOMP / "build" / "bootregion" / "probe-baseline.bin"
XIP = 0x08000000

DT = Path.home() / "workspace/airreps/decomp-tools"
COMPILERS = {
    "gcc13": {
        "cc": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-gcc"),
        "ld": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-ld"),
        "objcopy": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objcopy"),
        "nm": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-nm"),
        "kind": "gcc",
    },
    "gcc15": {
        "cc": str(Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-gcc"),
        "ld": str(Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-ld"),
        "objcopy": str(Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-objcopy"),
        "nm": str(Path.home() / "workspace/airreps/mp-build/toolchains/gcc15/bin/arm-none-eabi-nm"),
        "kind": "gcc",
    },
    "llvm-et": {
        "cc": str(DT / "llvm-et-arm-19.1.5/bin/clang"), "kind": "clang",
        "extra": ["--target=arm-none-eabi"],
        "ld": str(DT / "llvm-et-arm-19.1.5/bin/ld.lld"),
        "objcopy": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objcopy"),
        "nm": str(DT / "llvm-et-arm-19.1.5/bin/llvm-nm"),
    },
}
# Fixed flag set: the boot-region build compiles promoted C with
# exactly these flags (plus the per-file opt level recorded in
# src/boot/cbuild.json), so a byte proof here is a build proof.
CPU_FLAGS = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
             "-ffreestanding", "-nostdlib", "-fno-builtin", "-Wall"]
OPT_LEVELS = ["-Os", "-O2", "-O1", "-O0"]


def run(cmd):
    r = subprocess.run([str(c) for c in cmd], capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError((r.stderr or r.stdout).strip().splitlines()[-1]
                           if (r.stderr or r.stdout).strip() else "tool failed")
    return r


def compile_obj(cfg, src: Path, opt: str, tag: str) -> Path:
    BUILD.mkdir(parents=True, exist_ok=True)
    obj = BUILD / f"{tag}_{opt[1:]}.o"
    run([cfg["cc"], *cfg.get("extra", []), *CPU_FLAGS, opt, "-c",
         str(src), "-o", str(obj)])
    return obj


def section_bytes(cfg, obj: Path, vma: int, tag: str) -> bytes:
    out = BUILD / f"{tag}.bin"
    run([cfg["objcopy"], "-O", "binary",
         f"--only-section=.text.func_{vma:08x}", str(obj), str(out)])
    data = out.read_bytes()
    if not data:
        raise RuntimeError(f"section .text.func_{vma:08x} empty/not found")
    return data


def vma_bytes(cfg, obj: Path, symbol: str, vma: int, tag: str) -> bytes:
    r = subprocess.run([cfg["nm"], "-u", str(obj)], capture_output=True, text=True)
    assigns = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if not parts:
            continue
        sym = parts[-1]
        m = re.fullmatch(r"(?:boot|ext)_([0-9a-f]{8})", sym)
        if not m:
            raise RuntimeError(f"undefined symbol {sym} is not a boot_/ext_ binding")
        assigns.append(f"{sym} = 0x{m.group(1)};")
    script = BUILD / f"{tag}_vma.ld"
    script.write_text("\n".join(assigns) + "\nSECTIONS {\n"
                      f"  .text.func_{vma:08x} {vma:#x} : "
                      f"{{ *(.text.func_{vma:08x}) }}\n"
                      "  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }\n}\n")
    elf = BUILD / f"{tag}_vma.elf"
    run([cfg["ld"], "-T", str(script), "-o", str(elf), str(obj)])
    out = BUILD / f"{tag}_vma.bin"
    run([cfg["objcopy"], "-O", "binary",
         f"--only-section=.text.func_{vma:08x}", str(elf), str(out)])
    return out.read_bytes()


def classify(orig: bytes, cand: bytes) -> str:
    if orig == cand:
        return "identical"
    if len(orig) != len(cand):
        return f"length differs (orig {len(orig)} vs cand {len(cand)})"
    n = len(orig)
    diffs = [i for i in range(n) if orig[i] != cand[i]]
    if len(diffs) <= max(2, n // 8):
        return f"encoding-class ({len(diffs)}/{n} bytes differ)"
    return f"structural ({len(diffs)}/{n} bytes differ)"


# ------------------------------------------------------------ semantic
SEM_CODE = 0x10000000
SEM_STACK = 0x20000000
SEM_SCRATCH = 0x30000000
SEM_SENTINEL = 0x0000FFF0
PAGE = 0x1000

# ------------------------------------------- non-leaf stubbed runner
# Task CE tranche 2: the leaf runner above cannot prove non-leaves —
# a BL out of the span lands in demand-mapped filler. The stubbed
# runner below places BOTH sides at the function's real VMA (the
# whole baseline region is mapped and the side's bytes overlaid, so
# PC-relative pool loads keep the real VMA's Align(PC,4) parity and
# in-region references resolve to the true bytes), and abstracts
# every callee identically for original and candidate, following the
# CM4 programme's band model (ae2_probe / steer_recovery):
#   * execution leaving the span at a call site (BL/BLX ending at
#     LR, or any transfer to a target in the function's callee set —
#     the tail-call form) resumes at LR;
#   * a steering plan may set r0 at a call exit; plans key on
#     (callee target, occurrence), then callee target, then a
#     default — never on a global exit index (Task CA's discipline);
#   * compared state is the AAPCS-observable state: r0 (only when
#     the function returns a value), r4-r11, SP, and non-stack
#     memory (scratch + demand-mapped data pages). Frame-private
#     stack bytes are recorded but not gated.
# Block coverage of the ORIGINAL is measured over the same runs
# (identity plan first, then contributing steered plans); a
# C-semantic verdict requires a differential PASS *and* full block
# coverage — a pass without coverage is not a proof.
STUB_STACK = 0x20000000
STUB_SCRATCH = 0x30000000
STUB_SENTINEL = 0x70000000
REGION_BASE = 0x08000000
REGION_SPAN = 0x20000


def _tbb_targets(code: bytes, addr: int, insn_addr: int, mnemonic: str,
                 max_entries=None):
    """Case targets of a TBB/TBH at insn_addr within the span
    (table base = insn_addr + 4, target = base + 2*entry; entries
    read while the table position is below every target seen).
    Task HN: when the caller knows the index bound (the
    compare against the index register that guards the table),
    max_entries caps the read — the uncapped heuristic
    over-reads into the code after a short table when that code
    sits below the first case target (0x08003230: the >8 path
    at 0x3250 was read as table entries and produced a spurious
    target at the literal pool, 0x3268)."""
    base = insn_addr + 4
    step = 1 if mnemonic == "tbb" else 2
    end = addr + len(code)
    targets = []
    pos = base
    while pos < end and (not targets or pos < min(targets)):
        if max_entries is not None and len(targets) >= max_entries:
            break
        off = pos - addr
        if off + step > len(code):
            break
        entry = code[off] if step == 1 else code[off] | (code[off + 1] << 8)
        if entry == 0:
            break
        t = base + 2 * entry
        if not (addr <= t < end):
            break
        targets.append(t)
        pos += step
    return targets


def _tbb_bound(insns: dict, tbb_addr: int, index_reg: str):
    """Index bound for a TBB/TBH: imm+1 of the nearest preceding
    cmp against the table's index register, or None."""
    from capstone.arm import ARM_OP_REG, ARM_OP_IMM
    for a in sorted((x for x in insns if x < tbb_addr), reverse=True):
        i = insns[a]
        if i.mnemonic.replace(".w", "") != "cmp":
            continue
        if len(i.operands) >= 2 and \
                i.operands[0].type == ARM_OP_REG and \
                i.reg_name(i.operands[0].reg) == index_reg and \
                i.operands[1].type == ARM_OP_IMM:
            return i.operands[1].imm + 1
        # a nearer instruction writing the index register
        # without a compare ends the search
        if i.operands and i.operands[0].type == ARM_OP_REG and \
                i.reg_name(i.operands[0].reg) == index_reg and \
                i.mnemonic.replace(".w", "") not in ("cmp", "cmn",
                                                    "tst"):
            return None
    return None


def cfg_blocks(code: bytes, addr: int, start=None):
    """Basic blocks of the span by recursive-descent decode
    (control-flow only, so literal pools are never decoded as
    code). Returns ({block_start: block_end}, complete_flag);
    complete_flag is False when a TBB/TBH or an undecodable
    instruction truncates the descent. Task HO: `start` overrides
    the descent root (an entry inside the span) for per-entry
    proofs over a shared-body unit span."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    end = addr + len(code)
    insns = {}
    complete = True
    work = [addr if start is None else start]
    seen = set()
    _IT = ("it", "itt", "ite", "ittt", "itte", "itet", "itttt",
           "ittte", "itete", "ittee", "ittet")
    branches = {"b", "beq", "bne", "bcs", "bhs", "bcc", "blo", "bmi",
                "bpl", "bvs", "bvc", "bhi", "bls", "bge", "blt",
                "bgt", "ble"}
    while work:
        a = work.pop()
        it_arms = 0
        while addr <= a < end and a not in seen:
            got = list(md.disasm(code[a - addr:end - addr], a, count=1))
            if not got:
                complete = False
                break
            i = got[0]
            seen.add(a)
            insns[a] = i
            m = i.mnemonic.replace(".w", "")
            nxt = a + i.size
            predicated = it_arms > 0
            if m in _IT:
                it_arms = len(m) - 1
            elif it_arms:
                it_arms -= 1
            if m in ("tbb", "tbh"):
                # Task CN: follow the jump table (same parse as
                # gen_band.parse_tbb_table) so case bodies are in
                # the coverage denominator.
                idx = None
                if i.operands and i.operands[0].type == 3:  # MEM
                    idx = i.reg_name(i.operands[0].mem.index)
                bound = _tbb_bound(insns, a, idx) if idx else None
                targets = _tbb_targets(code, addr, a, m, bound)
                if not targets:
                    complete = False
                work.extend(targets)
                break
            if m == "bx" and "lr" not in i.op_str and not predicated:
                complete = False  # indirect jump: targets unknown
                break
            if m == "bx" or (m == "pop" and "pc" in i.op_str):
                if predicated:
                    a = nxt
                    continue
                break
            if m.startswith("ldr") and i.op_str.startswith("pc,"):
                # jump table through memory (e.g. sysram-addressed
                # entries): case bodies are not in this CFG, so
                # coverage over it would overclaim. Task HO: a load
                # into pc from a stack slot ([sp, ...]) is a return
                # through the stacked LR, the `ldr pc, [sp], #n`
                # epilogue form — like pop {pc}, it ends the block
                # without leaving the function's own CFG.
                if not i.op_str.startswith("pc, [sp"):
                    complete = False
                if predicated:
                    a = nxt
                    continue
                break
            if m in branches:
                t = i.operands[-1].imm
                if addr <= t < end:
                    work.append(t)
                if i.cc == 15 and m == "b":
                    break
                a = nxt
                continue
            if m in ("cbz", "cbnz"):
                t = i.operands[-1].imm
                if addr <= t < end:
                    work.append(t)
                a = nxt
                continue
            a = nxt
    leaders = {addr}
    for a, i in insns.items():
        m = i.mnemonic.replace(".w", "")
        if m in ("tbb", "tbh"):
            idx = None
            if i.operands and i.operands[0].type == 3:  # MEM
                idx = i.reg_name(i.operands[0].mem.index)
            bound = _tbb_bound(insns, a, idx) if idx else None
            for t in _tbb_targets(code, addr, a, m, bound):
                if t in insns:
                    leaders.add(t)
            continue
        if m in branches or m in ("cbz", "cbnz"):
            t = i.operands[-1].imm
            if t in insns:
                leaders.add(t)
            if a + i.size in insns:
                leaders.add(a + i.size)
        if m == "bx" or (m == "pop" and "pc" in i.op_str):
            if a + i.size in insns:
                leaders.add(a + i.size)
    blocks = {}
    for start in sorted(leaders):
        a = start
        last = start
        while a in insns:
            last = a
            a += insns[a].size
            if a in leaders:
                break
        blocks[start] = insns[last].address + insns[last].size
    return blocks, complete


def _run_stubbed(code: bytes, addr: int, region: bytes, regs_in,
                 case_seed: int, callees=frozenset(), plan=None,
                 hit=None, pokes=(), start=None, stats=None,
                 mmio_models=()):
    """One stubbed run at the real VMA. plan: {"by_key":
    {(target, occ): value}, "by_target": {target: value},
    "default": value|None}; None value = identity (r0 unchanged).
    Returns ((regs, sp, mem, stack), None) or (None, err)."""
    import random
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                         UcError, UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                         UC_MEM_FETCH_UNMAPPED, UC_MEM_READ_UNMAPPED,
                         UC_MEM_WRITE_UNMAPPED)
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3,
                                   UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7,
                                   UC_ARM_REG_R8, UC_ARM_REG_R9,
                                   UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12, UC_ARM_REG_SP,
                                   UC_ARM_REG_LR, UC_ARM_REG_PC)
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    pages = {}

    def seed_page(base):
        # randbytes: same determinism contract as the leaf runner's
        # per-byte loop (seeded by (case_seed, base), identical for
        # both sides) at a fraction of the cost — page seeding is
        # this runner's hot path.
        return random.Random(f"by:{case_seed}:{base:#x}").randbytes(PAGE)

    def ensure(base, fill=None):
        base &= ~(PAGE - 1)
        if base not in pages:
            uc.mem_map(base, PAGE)
            uc.mem_write(base, fill if fill is not None
                         else seed_page(base))
            pages[base] = True
        return base

    def hook_invalid(uc_, access, address, size, value, user_data):
        if (address & ~(PAGE - 1)) >= 0xFFFFF000:
            return False  # top page wraps the address space; fault it
        if access == UC_MEM_FETCH_UNMAPPED:
            ensure(address, b"\x70\x47" * (PAGE // 2))  # bx lr filler
        else:
            ensure(address)
        return True

    uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
    if mmio_models:
        # Task HU: declared MMIO poll models (see MMIO_POLL_MODELS
        # for the contract). The read hook fires before the load
        # latches, so the word written here is the word the read
        # observes. State is a per-run read counter per address;
        # the transformation is a pure function of (stored word,
        # read count), applied by the same code to both sides.
        from unicorn import UC_HOOK_MEM_READ
        mmio_by_addr = {m["addr"]: m for m in mmio_models}
        mmio_reads = {}
        mmio_base = {}

        def hook_mmio(uc_, access, address, size, value, user_data):
            spec = mmio_by_addr.get(address)
            if spec is None or size != 4:
                return
            k = mmio_reads.get(address, 0)
            mmio_reads[address] = k + 1
            cur = int.from_bytes(uc_.mem_read(address, 4), "little")
            if "advance_step" in spec:
                base = mmio_base.setdefault(address, cur)
                v = (base + k * spec["advance_step"]) & 0xFFFFFFFF
            elif k >= spec["clear_after"]:
                v = cur & ~spec["clear_mask"] & 0xFFFFFFFF
            else:
                return
            if v != cur:
                uc_.mem_write(address, v.to_bytes(4, "little"))

        uc.hook_add(UC_HOOK_MEM_READ, hook_mmio)
    for off in range(0, REGION_SPAN, PAGE):
        ensure(REGION_BASE + off, b"\x00" * PAGE)
    uc.mem_write(REGION_BASE, region[:REGION_SPAN])
    uc.mem_write(addr, code)
    # Task CN stub-leak guard: Unicorn sometimes executes the
    # first callee instructions before the code hook's PC
    # redirect lands (traced at 0x08005170 -> 0x0800c0e0: push +
    # mov executed, corrupting the caller frame). Overlay bx lr
    # at every out-of-span callee entry so even a leaked fetch
    # returns immediately; the hook still applies steering.
    # Task HP: in-span callees are NOT overlaid (the bytes at that
    # address are this side's own code, reachable by fall-through);
    # chook abstracts their call arrivals instead.
    for callee in callees:
        if REGION_BASE <= callee < REGION_BASE + REGION_SPAN and \
                not (addr <= callee < addr + len(code)):
            uc.mem_write(callee, b"\x70\x47")
    for off in range(0, 0x10000, PAGE):
        # Task CN: stack pages carry a defined pattern (byte =
        # offset from the entry SP, mod 256) instead of seeded
        # random, matching the SIM candidate's _frame init. Reads
        # of stack slots no instruction wrote — e.g. a buffer a
        # stubbed callee would have filled — then agree on both
        # sides by construction of the abstraction.
        base = STUB_STACK + off
        ensure(base, bytes(((base + k - (STUB_STACK + 0x8000)) & 0xFF)
                           for k in range(PAGE)))
    ensure(STUB_SCRATCH)
    for off in range(0, 0x10000, PAGE):
        ensure(STUB_SCRATCH + off)
    ensure(STUB_SENTINEL, b"\x70\x47" * (PAGE // 2))
    # Task CN memory-poke steering: directed writes applied after
    # seeding, identically for original and candidate (the gating
    # state a memory-dependent block sits behind). Poked pages join
    # the compared-memory set on both sides.
    for paddr, psize, pvalue in pokes:
        ensure(paddr)
        uc.mem_write(paddr, pvalue.to_bytes(psize, "little"))

    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    span_lo, span_hi = addr, addr + len(code)
    occ = {}

    def is_call_exit(lr, target):
        ret = lr & ~1
        off = ret - addr
        if off < 2 or off > len(code):
            return False
        for start in (off - 4, off - 2):
            if start < 0:
                continue
            got = list(md.disasm(code[start:off], addr + start,
                                 count=1))
            if not got:
                continue
            i = got[0]
            if i.address + i.size != ret:
                continue
            if i.mnemonic.replace(".w", "") not in ("bl", "blx"):
                continue
            from capstone.arm import ARM_OP_IMM
            if i.operands and i.operands[-1].type == ARM_OP_IMM:
                return (i.operands[-1].imm & ~1) == target
            return True
        return False

    def apply_contract(uc_, target, o):
        # The stubbed-callee contract for one abstracted call:
        # Task CN callee-write steering (directed writes through
        # the argument registers, applied identically both sides;
        # writes land BEFORE r0 steering so a write through arg0
        # uses the caller's buffer pointer, not the steered return
        # value), then r0 steering keyed (target, occurrence),
        # then target, then the plan default; None = identity.
        for areg, off, wsz, wval in plan.get("writes", {}).get(
                (target, o), ()):
            waddr = uc_.reg_read(
                (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                 UC_ARM_REG_R3)[areg]) + off
            ensure(waddr)
            uc_.mem_write(waddr, wval.to_bytes(wsz, "little"))
        v = None
        if (target, o) in plan.get("by_key", {}):
            v = plan["by_key"][(target, o)]
        elif target in plan.get("by_target", {}):
            v = plan["by_target"][target]
        else:
            v = plan.get("default")
        if v is not None:
            uc_.reg_write(UC_ARM_REG_R0, v & 0xFFFFFFFF)

    def chook(uc_, address, size, _):
        target = address & ~1
        # Task HP: a declared callee whose address lies INSIDE this
        # side's own span must still be abstracted when it is arrived
        # at through a call. Before this check, the span test below
        # swallowed the arrival and the side executed its own bytes
        # at the callee address (convicted at 0x08006424 -> callee
        # 0x08006592, whose address sits inside the compiled
        # candidate's span [0x08006424, 0x08006746): the candidate
        # ran its own mid-body block instead of the call abstraction
        # the original side got, and r0 diverged). The call-exit
        # test keeps plain branches/fall-throughs into the same
        # address executing in-span, as they must.
        if target in callees and is_call_exit(
                uc_.reg_read(UC_ARM_REG_LR), target):
            pass  # abstract the call: redirect body below
        elif span_lo <= address < span_hi:
            if hit is not None:
                hit.add(address)
            return
        elif STUB_SENTINEL <= address < STUB_SENTINEL + PAGE:
            return
        lr = uc_.reg_read(UC_ARM_REG_LR)
        o = occ.get(target, 0)
        occ[target] = o + 1
        if plan is not None and (target in callees or
                                 is_call_exit(lr, target)):
            apply_contract(uc_, target, o)
        uc_.reg_write(UC_ARM_REG_PC, lr)

    if hit is None and not any(span_lo <= c < span_hi
                               for c in callees):
        # No coverage collection: only out-of-span transfers need
        # the hook, so hook the two ranges outside the span and
        # let in-span execution run unhooked (per-instruction
        # Python hooks are the runner's dominant cost). Task HP:
        # when a declared callee lies inside the span its arrivals
        # must reach chook, so those runs take the full hook.
        uc.hook_add(UC_HOOK_CODE, chook, begin=0, end=span_lo - 1)
        uc.hook_add(UC_HOOK_CODE, chook, begin=span_hi,
                    end=0xFFFFFFFF)
    else:
        uc.hook_add(UC_HOOK_CODE, chook)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
               UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs_in):
        uc.reg_write(rid, val)
    sp0 = STUB_STACK + 0x8000
    uc.reg_write(UC_ARM_REG_SP, sp0)
    uc.reg_write(UC_ARM_REG_LR, STUB_SENTINEL | 1)
    # Task HS even-target call abstraction (opt-in per entry via
    # CALL_ABSTRACT_EVEN): a register-indirect call whose target
    # has bit0 clear can never execute on M-class hardware
    # (INVSTATE) — in the emulator the transfer faults before any
    # instruction at the target runs, so the arrival abstraction
    # above never sees it and the whole case is lost. When the
    # run stops at such a target with LR pointing back at a
    # bl/blx to exactly that target (is_call_exit on this side's
    # own bytes), the call is abstracted with the standard
    # contract (apply_contract, keyed by the target VALUE, which
    # is state-determined and so identical on both sides whenever
    # their states agree) and execution resumes at LR. Soundness:
    # the interception is a pure function of run state, applied
    # by the same code to both sides; an even target has no
    # defined execution semantics to approximate; the track's
    # non-leaf standard already abstracts every out-of-span call
    # with this same contract. Entries not in the set keep the
    # fault behaviour exactly. Resumes are bounded (64/run).
    entry_addr = addr if start is None else start
    begin = entry_addr | 1
    resumes = 0
    while True:
        try:
            uc.emu_start(begin, STUB_SENTINEL, count=60000)
            break
        except UcError as e:
            pc = uc.reg_read(UC_ARM_REG_PC)
            if pc == STUB_SENTINEL:
                break
            lr = uc.reg_read(UC_ARM_REG_LR)
            if not (entry_addr in CALL_ABSTRACT_EVEN and
                    resumes < 64 and pc & 1 == 0 and
                    not (REGION_BASE <= pc <
                         REGION_BASE + REGION_SPAN) and
                    is_call_exit(lr, pc)):
                return None, f"fault: {e}"
            o = occ.get(pc, 0)
            occ[pc] = o + 1
            if plan is not None:
                apply_contract(uc, pc, o)
            if stats is not None:
                stats["even_call_abstracts"] = \
                    stats.get("even_call_abstracts", 0) + 1
            uc.reg_write(UC_ARM_REG_PC, lr)
            begin = lr
            resumes += 1
    if uc.reg_read(UC_ARM_REG_PC) != STUB_SENTINEL:
        return None, "did not return (instruction cap or wild branch)"
    regs_out = [uc.reg_read(r) for r in reg_ids]
    sp = uc.reg_read(UC_ARM_REG_SP)
    mem = {base: bytes(uc.mem_read(base, PAGE)) for base in sorted(pages)
           if base != REGION_BASE and
           not (REGION_BASE <= base < REGION_BASE + REGION_SPAN) and
           base != STUB_SENTINEL and
           not (STUB_STACK <= base < STUB_STACK + 0x10000)}
    stack = bytes(uc.mem_read(STUB_STACK + 0x4000, 0x4000))
    return (regs_out, sp, mem, stack), None


def _stub_cases(addr: int):
    """Seeded case families (the leaf runner's three families plus
    a directed small-value sweep per argument register)."""
    import random
    rng = random.Random(addr)
    cases = []
    for case in range(24):
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = STUB_SCRATCH + 0x100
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
                    regs.append(STUB_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2**32))
                else:
                    regs.append(STUB_SCRATCH + rng.randrange(0, 0x1000))
        cases.append((regs, rng.randrange(1 << 30)))
    sweep = [0, 1, 2, 3, 4, 5, 8, 16, 32, 64, 127, 128, 255, 0x1000]
    for r in range(4):
        for v in sweep:
            regs = [STUB_SCRATCH + 0x100 + 4 * k for k in range(4)] + \
                [0] * 9
            regs[r] = v
            cases.append((regs, (r << 16) | v))
    # second seeded batch, different seed domain: rare branches
    # that the first batch's families miss (Task CE validation:
    # three tranche-1 leaves needed it for full coverage).
    rng2 = random.Random(addr ^ 0xCE5EED)
    for case in range(24):
        family = case % 3
        if family == 0:
            regs = [rng2.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = STUB_SCRATCH + 0x100
            offs = sorted(rng2.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng2.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng2.randrange(4)
                if kind == 0:
                    regs.append(rng2.randrange(0, 64))
                elif kind == 1:
                    regs.append(STUB_SCRATCH + rng2.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng2.randrange(0, 2**32))
                else:
                    regs.append(STUB_SCRATCH + rng2.randrange(0, 0x1000))
        cases.append((regs, 0xCE0000 + rng2.randrange(1 << 30)))
    return cases


def _stub_compare(o, c, returns_value, returns_pair=False):
    # Task CN: returns_pair gates r1 too (64-bit/double return).
    cmp_regs = (([0, 1] if returns_pair else [0])
                if returns_value else []) + list(range(4, 12))
    diffs = [i for i in cmp_regs if o[0][i] != c[0][i]]
    if diffs:
        return f"r{diffs[0]} differs"
    if o[1] != c[1]:
        return "sp differs"
    if o[2] != c[2]:
        keys = [k for k in o[2] if o[2].get(k) != c[2].get(k)]
        return f"memory writes differ (pages {[hex(k) for k in keys[:2]]})"
    return None



# Task CN directed cases, derived from per-function gating
# analysis (provenance of each uncovered block's condition).
# regs are r0..r3 (r4-r12 zero); pokes are (address, size, value)
# applied after seeding to BOTH sides; plan is a steering plan.
# S = the stub scratch base 0x30000000.
_S = STUB_SCRATCH
_OBJ = _S + 0x100
_CFG = _S + 0x1000
_STAT = _S + 0x1100
_G = 0x04015000


def _obj_pokes(x=0x11223344, extra=()):
    # valid-object invariant word[obj+0x14] == ~word[obj], plus
    # status/config struct pointers (Task CN zero-comparable set)
    return [(_OBJ, 4, x), (_OBJ + 0x14, 4, (~x) & 0xFFFFFFFF),
            (_OBJ + 0xB0, 4, _CFG), (_OBJ + 0xAC, 4, _STAT)] + list(extra)


# Task HP: entry pokes applied to EVERY run of an entry (identity,
# steering and directed alike), for entries whose argument model
# the plain seeded stack cannot represent. 0x080068e0 (64-bit
# division) reads its fifth argument — the remainder pointer —
# from [entry_sp]; the original reads the harness stack-pattern
# word there while the compiled candidate reads the corresponding
# slot of its _frame model (gcc13 -Os build: push 0x24 + sub
# 0x804, the arg word is loaded from [sp, #1024], i.e. the real
# stack address entry_sp - 0x428). Both slots are seeded with one
# scratch pointer so the remainder write lands identically. If a
# future build moves the candidate's slot, this entry's gate
# fails loudly as a memory divergence, not silently.
# Task HS: entries whose runs may abstract register-indirect
# calls to even (architecturally non-executable, INVSTATE)
# targets under the standard stub contract — see the resume
# loop in _run_stubbed. 0x08006ba8's apply loop loads its
# callback pointer from a sysram table the body itself refills
# with halfword data mid-run (the strh fill at 0x08008072 over
# 0x040093b0), so the pointer read back is a data word
# (0x04000400) and the blx at 0x08007dc8 faults identically on
# both sides; every block behind that call was unreachable in
# the gate without the abstraction.
CALL_ABSTRACT_EVEN = {0x08006BA8}

# Task HU MMIO poll models (declared per record, default-off;
# entries not listed run with static memory exactly as before).
# A model is an evidence-derived contract for one polled register,
# applied identically to both sides through a MEM_READ hook (the
# hook fires before the load latches, so the value written by the
# hook is the value the read observes — verified empirically).
# Two forms, matching the two poll shapes in the code:
#   {"addr", "clear_mask", "clear_after"}: reads observe the
#     stored word; starting with read number clear_after+1 the
#     declared mask bits read back cleared (and are written back
#     cleared). For self-clearing busy bits: the function sets the
#     bit, hardware clears it when the operation completes. Only
#     the declared bits are ever touched; the function's own
#     writes and all other bits pass through unchanged.
#   {"addr", "advance_step"}: a free-running counter — read
#     number k (0-based) observes base + k*step, where base is
#     the stored word at the first read. Monotone, so an elapsed-
#     time poll (now - start > target) exits exactly when the
#     accumulated stride crosses the target, as on hardware.
# 0x0800BB28 (pinmux/GPIO config at 0xA2020000): every case sets
# one field's trigger bit in a command register (+0x250/254/258)
# and polls it until it reads 0, then polls the matching status
# register (+0x260/264/268) until the same field bit reads 0 and
# commits that 0. The block's fields are uniform: 4 fields at bit
# offsets 0/8/16/24 in every register (the ubfx/bfi patterns), so
# the mask is 0x01010101 at all six polled addresses. Read counts
# per address in any case: an RMW preload read may precede the
# poll; clear_after=2 lets the preload and the first poll read
# observe the stored word (the poll loop body executes) and the
# second poll read observe the cleared bit (the loop exits).
# 0x0800C008 (calibrated delay): the GPT counter at 0xA2130418
# is read once for the start value and then in the wait loop;
# the stride 0x100000 crosses any reachable target (an f32-
# converted tick count, at most 0xFFFFFFFF) within the runner's
# instruction cap, and inputs whose target is 0xFFFFFFFF do not
# return on hardware either (no u32 elapsed exceeds it) — those
# cases hit the cap and are skipped, as other non-completing
# cases are.
MMIO_POLL_MODELS = {
    0x0800BB28: tuple(
        {"addr": 0xA2020000 + off, "clear_mask": 0x01010101,
         "clear_after": 2}
        for off in (0x250, 0x254, 0x258, 0x260, 0x264, 0x268)),
    0x0800C008: (
        {"addr": 0xA2130418, "advance_step": 0x100000},),
    # Task HV: 0x0800b8d4 (delay wait): spins at 0x0800b900 on
    # the GPT2 counter word [0xA2130200 + 0x18] until the elapsed
    # count (now - start) exceeds the r0 argument — the same
    # free-running-counter shape as 0x0800c008, one instance
    # over. The stride crosses any u32 argument within the
    # runner's instruction cap (~4096 reads worst case); the
    # function commits nothing derived from the counter value,
    # it only waits on it.
    0x0800B8D4: (
        {"addr": 0xA2130218, "advance_step": 0x100000},),
}

ENTRY_POKES = {
    0x080068E0: [(STUB_STACK + 0x8000, 4, STUB_SCRATCH + 0x400),
                 (STUB_STACK + 0x8000 - 0x428, 4, STUB_SCRATCH + 0x400)],
    # Task HR: 0x08006ba8's sysram zero state (HP's baseline): the
    # one-time-init flag byte and the two sysram pages the routine
    # polls/walks must start zeroed or most runs hang in
    # state-dependent polls.
    0x08006BA8: [(0x0401664C, 1, 0),
                 (0x04015000, 0x1000, 0),
                 (0x04016000, 0x1000, 0)],
}

DIRECTED_CASES = {
    # byte[0x04015449]==0 gate, then table pointer word==0 reaches
    # the log+return-0xff blocks
    0x080048C0: [{"label": "directed: gate byte 0, table ptr null",
                  "regs": [_S + 0x100, _S + 0x104, _S + 0x108],
                  "pokes": [(0x04015449, 1, 0x00),
                            (0x0401544C, 4, 0x00000000)]}],
    # fetched byte at 0x04006108+(r2-1) must equal 0x20 exactly
    0x080049B0: [{"label": "directed: table byte 0x20 at index 1",
                  "regs": [_S + 0x100, _S + 0x104, 1],
                  "pokes": [(0x04006108, 1, 0x20)]}],
    # binary search: count/table/key/value for an exact key match
    0x08004C88: [{"label": "directed: one-record table, key match",
                  "regs": [0x12345678, _S + 0x100, _S + 0x104],
                  "pokes": [(0x04021A78, 4, 1),
                            (0x04021A7C, 4, _S + 0x1000),
                            (_S + 0x1000, 4, 0x12345678),
                            (_S + 0x1004, 4, 0x42)]}],
    # combined callee steering: 0x8005564 -> 0xfc AND 0x8005780 -> 0
    0x08005CE8: [{"label": "directed: steer 5564->0xfc, 5780->0",
                  "regs": [_S + 0x100, 1],
                  "plan": {"by_key": {(0x08005564, 0): 0xFC,
                                      (0x08005780, 0): 0}}}],
    # length window 0x1000 <= r1 < 0x8000; steer chunk callee to 0
    0x08005DC6: [{"label": "directed: r1=0x2000 length window",
                  "regs": [_S, 0x2000],
                  "plan": {"by_target": {0x08005658: 0}}}],
    # switch on r3 == 4 (the old sweep skipped 4)
    0x08008970: [{"label": "directed: r3=4 switch case",
                  "regs": [_S, 0, 0x40, 4]}],
    # (word[r0+0xc0] & 0x00ffff00) == 0x0020c200 exact match;
    # pointer fields pinned into scratch for seed independence
    0x0800A8BC: [{"label": "directed: struct word 0x0020c200",
                  "regs": [_S + 0x100],
                  "pokes": [(_S + 0x1C0, 4, 0x0020C200),
                            (_S + 0x1B0, 4, _S + 0x1000),
                            (_S + 0x1AC, 4, _S + 0x1100)]}],
    # byte[word[r0+0xb0]+0x11] == 0 (double deref)
    0x0800AC48: [{"label": "directed: nested byte 0",
                  "regs": [_S + 0x100],
                  "pokes": [(_S + 0x1B0, 4, _S + 0x1000),
                            (_S + 0x1011, 1, 0x00)]}],
    # TBB case 8 calls 0x08004930; the fall-through block needs
    # that callee to return 0 (steering rounds never reached the
    # call because no seeded case selected case 8 with r0,r1 set)
    0x0800495A: [{"label": "directed: TBB case 8, callee returns 0",
                  "regs": [_S + 0x100, _S + 0x104, 8],
                  "plan": {"by_target": {0x08004930: 0}}}],
    # byte[r0+0xc0] == 0 after the stubbed call
    0x0800AFAC: [{"label": "directed: struct byte +0xc0 zero",
                  "regs": [_S + 0x100],
                  "pokes": [(_S + 0x1B0, 4, _S + 0x1000),
                            (_S + 0x1C0, 1, 0x00)]}],

    # r0&7==5 path: word[0xa2040100] bit0==0 and word[0xa20a0444]
    # bit0==0 reach the af18 status poll on word[0xa204050c];
    # nibble bit2 set -> af72 cleanup (returning), nibble==1 with
    # counter bits19:16 of word[0xa204011c] 1->0 -> af58/af64 then
    # the af62 self-loop (non-returning; coverage via hit set, as
    # for the other hang blocks; candidate verified to non-return
    # identically on that case)
    0x0800ACF8: [{"label": "directed: status nibble 4, cleanup block",
                  "regs": [5],
                  "pokes": [(0xA2040100, 4, 0),
                            (0xA20A0444, 4, 0),
                            (0xA204050C, 4, 4)]},
                 {"label": "directed: status nibble 1, counter 1->0 then hang",
                  "regs": [5],
                  "pokes": [(0xA2040100, 4, 0),
                            (0xA20A0444, 4, 0),
                            (0xA204050C, 4, 1),
                            (0xA204011C, 4, 0x00010000)]}],
    # word[0x04015678]!=1, byte[0x0401567c]==0 reaches 5256;
    # byte[0x040155e8]&3==0 avoids the 527e hang and steering
    # 0x800c140 to a low-byte-0 return exits the retry loop
    0x0800521E: [{"label": "directed: init byte 0, state 0, c140->0",
                  "regs": [_S + 0x100],
                  "pokes": [(0x04015678, 4, 0),
                            (0x0401567C, 1, 0),
                            (0x040155E8, 1, 0)],
                  "plan": {"by_target": {0x0800C140: 0}}},
                 {"label": "directed: init byte 1, state 0, c140->0",
                  "regs": [_S + 0x100],
                  "pokes": [(0x04015678, 4, 0),
                            (0x0401567C, 1, 1),
                            (0x040155E8, 1, 0)],
                  "plan": {"by_target": {0x0800C140: 0}}},
                 {"label": "directed: init 0, state 4, c140->0",
                  "regs": [_S + 0x100],
                  "pokes": [(0x04015678, 4, 0),
                            (0x0401567C, 1, 0),
                            (0x040155E8, 1, 4)],
                  "plan": {"by_target": {0x0800C140: 0}}},
                 {"label": "directed: word 2, init 0, state 0xf8, c140->0",
                  "regs": [_S + 0x100],
                  "pokes": [(0x04015678, 4, 2),
                            (0x0401567C, 1, 0),
                            (0x040155E8, 1, 0xF8)],
                  "plan": {"by_target": {0x0800C140: 0}}},
                 {"label": "directed: c140 1 then 0 (one retry)",
                  "regs": [_S + 0x100],
                  "pokes": [(0x04015678, 4, 0),
                            (0x0401567C, 1, 0),
                            (0x040155E8, 1, 0)],
                  "plan": {"by_key": {(0x0800C140, 0): 1,
                                      (0x0800C140, 1): 0}}},
                 {"label": "directed: c140 0xff then 0x100 (one retry)",
                  "regs": [_S + 0x100],
                  "pokes": [(0x04015678, 4, 0),
                            (0x0401567C, 1, 1),
                            (0x040155E8, 1, 8)],
                  "plan": {"by_key": {(0x0800C140, 0): 0xFF,
                                      (0x0800C140, 1): 0x100}}},
                 {"label": "directed: word==1 early return",
                  "regs": [_S + 0x100],
                  "pokes": [(0x04015678, 4, 1),
                            (0x0401567C, 1, 0),
                            (0x040155E8, 1, 0)]}],
    # __adddf3: regs are A lo/hi, B lo/hi (double bits); special
    # values for the sign/zero/denormal/overflow/NaN blocks
    0x08005E64: [
        {"label": "directed: -1.0 + 0.5", "regs": [0, 0xBFF00000, 0, 0x3FE00000]},
        {"label": "directed: 1.0 + -0.5", "regs": [0, 0x3FF00000, 0, 0xBFE00000]},
        {"label": "directed: 1.0 + 2^-40 (exp diff > 32)", "regs": [0, 0x3FF00000, 0, 0x3D700000]},
        {"label": "directed: 1.0 + 2^-54 (halfway tie)", "regs": [0, 0x3FF00000, 0, 0x3C900000]},
        {"label": "directed: denormal 2^20 ulp + 1 ulp", "regs": [0x00100000, 0, 1, 0]},
        {"label": "directed: denormal 2^21 ulp + 1 ulp", "regs": [0x00200000, 0, 1, 0]},
        {"label": "directed: 0.0 + 0.0", "regs": [0, 0, 0, 0]},
        {"label": "directed: 0.0 + 1.0", "regs": [0, 0, 0, 0x3FF00000]},
        {"label": "directed: min normal + itself", "regs": [0, 0x00100000, 0, 0x00100000]},
        {"label": "directed: max finite + itself (overflow)", "regs": [0xFFFFFFFF, 0x7FEFFFFF, 0xFFFFFFFF, 0x7FEFFFFF]},
        {"label": "directed: +inf + -inf (NaN)", "regs": [0, 0x7FF00000, 0, 0xFFF00000]}],
    # __truncdfsf2: normal, float-denormal, inf, exact-halfway ties
    0x080065F4: [
        {"label": "directed: 1.0", "regs": [0, 0x3FF00000]},
        {"label": "directed: 2^-140 (float denormal)", "regs": [0, 0x37300000]},
        {"label": "directed: +inf", "regs": [0, 0x7FF00000]},
        {"label": "directed: 1+2^-24 halfway tie", "regs": [0x10000000, 0x3FF00000]},
        {"label": "directed: 2^-150 halfway tie", "regs": [0, 0x36900000]}],
    # __floatdisf: exact-halfway ties on both rounding paths
    0x08006834: [
        {"label": "directed: 2^24+1 tie", "regs": [16777217, 0]},
        {"label": "directed: -(2^24+1) tie", "regs": [0xFEFFFFF, 0xFFFFFFFF]},
        {"label": "directed: big-path tie 0x1_30000100", "regs": [0x30000100, 1]}],

    # index -> status ptr via table word[0x04005f6c+4*r0]+0x24
    # (r0==2: fixed 0xa21e0038); status bit0 clear returns, set
    # enters the elapsed loop, driven by callee-write timestamps
    # through 0x800c0e0's out-param (arg1)
    0x08005170: [{"label": f"directed: r0={r0} status even",
                  "regs": [r0],
                  "pokes": [(0x04005F6C + 4 * r0, 4, _S + 0x1000 - 0x24),
                            (_S + 0x1000, 4, v)]}
                 for r0, v in [(0, 0), (1, 2), (3, 0xFFFFFFFE),
                               (4, 0x12345678), (5, 0), (6, 2),
                               (7, 0x80000000)]] + [
                 {"label": "directed: r0=2 fixed status ptr even",
                  "regs": [2], "pokes": [(0xA21E0038, 4, 0)]},
                 {"label": "directed: status odd, elapsed>100 x101",
                  "regs": [0],
                  "pokes": [(0x04005F6C, 4, _S + 0x1000 - 0x24),
                            (_S + 0x1000, 4, 1)],
                  "plan": {"writes": {
                      **{(0x0800C0E0, 0): [(1, 0, 4, 0)]},
                      **{(0x0800C0E0, k): [(1, 0, 4,
                                            200 if k % 2 else 0)]
                         for k in range(1, 220)}}}}],
    # valid object; status/cfg/global gates + b650 steering;
    # elapsed-expired block via callee-write timestamps
    0x0800AFF8: [
        {"label": "directed: reset path",
         "regs": [_OBJ],
         "pokes": _obj_pokes(extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT, 1, 0), (_STAT + 2, 1, 0),
                                    (_STAT + 3, 1, 0),
                                    (_G + 0x684, 1, 0)])},
        {"label": "directed: reset path, obj 0",
         "regs": [_OBJ],
         "pokes": _obj_pokes(0, extra=[(_CFG + 0x10, 1, 0x33),
                                       (_CFG + 0xF, 1, 0x44),
                                       (_STAT, 1, 0), (_STAT + 2, 1, 0),
                                       (_STAT + 3, 1, 0),
                                       (_G + 0x684, 1, 0)])},
        {"label": "directed: reset path, obj all-ones",
         "regs": [_OBJ],
         "pokes": _obj_pokes(0xFFFFFFFF,
                             extra=[(_CFG + 0x10, 1, 0x55),
                                    (_CFG + 0xF, 1, 0x66),
                                    (_STAT, 1, 0), (_STAT + 2, 1, 0),
                                    (_STAT + 3, 1, 0),
                                    (_G + 0x684, 1, 0)])},
        {"label": "directed: cbnz path",
         "regs": [_OBJ],
         "pokes": _obj_pokes(extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT + 2, 1, 5)]),
         "plan": {"by_key": {(0x0800B650, 1): 0}}},
        {"label": "directed: afac path",
         "regs": [_OBJ],
         "pokes": _obj_pokes(extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT + 2, 1, 5),
                                    (_G + 0x685, 1, 1),
                                    (0x040094EF, 1, 0)]),
         "plan": {"by_key": {(0x0800B650, 1): 0xFF}}},
        {"label": "directed: early tst path",
         "regs": [_OBJ],
         "pokes": _obj_pokes(extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT, 1, 0xFF)]),
         "plan": {"by_key": {(0x0800B650, 0): 0xFF}}},
        {"label": "directed: counters >2 reset",
         "regs": [_OBJ],
         "pokes": _obj_pokes(extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT, 1, 0), (_STAT + 2, 1, 0),
                                    (_STAT + 3, 1, 0),
                                    (_G + 0x684, 1, 1),
                                    (_G + 0x688, 4, 5),
                                    (_G + 0x68C, 4, 9)])},
        {"label": "directed: steer ac48",
         "regs": [_OBJ],
         "pokes": _obj_pokes(0xDEADBEEF,
                             extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT, 1, 0), (_STAT + 2, 1, 0),
                                    (_STAT + 3, 1, 0)]),
         "plan": {"by_target": {0x0800AC48: 0x77}}},
        {"label": "directed: hang block (coverage only)",
         "regs": [_OBJ],
         "pokes": _obj_pokes(extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT + 2, 1, 5),
                                    (_G + 0x685, 1, 0)]),
         "plan": {"by_key": {(0x0800B650, 1): 0xFF}}},
        {"label": "directed: elapsed expired via timestamps",
         "regs": [_OBJ],
         "pokes": _obj_pokes(extra=[(_CFG + 0x10, 1, 0x11),
                                    (_CFG + 0xF, 1, 0x22),
                                    (_STAT + 2, 1, 5),
                                    (_G + 0x685, 1, 1),
                                    (0x040094EF, 1, 1)]),
         "plan": {"by_key": {(0x0800B650, 1): 0xFF},
                  "writes": {(0x0800C0E0, 0): [(1, 0, 4, 0)],
                             (0x0800C0E0, 1): [(1, 0, 4, 0x100)],
                             (0x0800C0E0, 2): [(1, 0, 4, 0x100)]}}}],
    # valid object; loop aff8(obj,0) until return != -0x79
    0x0800B0F8: [{"label": f"directed: obj {x:#x} aff8->{v:#x}",
                  "regs": [_OBJ],
                  "pokes": _obj_pokes(x, extra=[(_CFG + 0xB, 1, 1),
                                                (_CFG + 0xF, 1, 2),
                                                (_CFG + 0xC, 1, 3),
                                                (_OBJ + 0xC6, 2, half),
                                                (_G + 0x685, 1, 0)]),
                  "plan": {"by_target": {0x0800AFF8: v}}}
                 for x, half, v in [(0x11223344, 0x1234, 0),
                                    (0, 0, 1),
                                    (0xFFFFFFFF, 0xFFFF, 0xFFFFFF88),
                                    (0xDEADBEEF, 0x8000, 0x42),
                                    (0x55555555, 1, 0),
                                    (0xAAAAAAAA, 2, 0x7FFFFFFF)]] + [
                 {"label": "directed: aff8 -0x79 then 0 (loop once)",
                  "regs": [_OBJ],
                  "pokes": _obj_pokes(extra=[(_CFG + 0xB, 1, 1),
                                             (_CFG + 0xF, 1, 2),
                                             (_CFG + 0xC, 1, 3),
                                             (_OBJ + 0xC6, 2, 0x1234),
                                             (_G + 0x685, 1, 0)]),
                  "plan": {"by_key": {(0x0800AFF8, 0): 0xFFFFFF87,
                                      (0x0800AFF8, 1): 0}}}],
    # slot = r0+(r1&7)*16; word[slot+0x2c]/word[slot+0x34] in
    # {-1, r1} select the four paths (post-split routine)
    0x0800A524: [{"label": f"directed: slot2c={s2c:#x} slot34={s34:#x}",
                  "regs": [_OBJ, 5],
                  "pokes": [(_OBJ + 80 + 0x2C, 4, s2c),
                            (_OBJ + 80 + 0x30, 4, 0x11111111),
                            (_OBJ + 80 + 0x34, 4, s34),
                            (_OBJ + 80 + 0x38, 4, 0x22222222),
                            (_G + 0x188, 4, 0), (_G + 0x18C, 4, 10),
                            (_G + 0x190, 4, 20)]}
                 for s2c, s34 in [(0xFFFFFFFF, 0), (5, 0),
                                  (9, 0xFFFFFFFF), (9, 5)]],
    # poll: exit when byte[status] & byte[sp+0xf] == 0; stubbed
    # a40c leaves the stack-pattern byte 0xef, so status byte
    # 0x00/0x10 exits
    0x0800A47C: [{"label": f"directed: status {b:#x} half {h:#x}",
                  "regs": [_OBJ],
                  "pokes": [(_OBJ + 0xB0, 4, _CFG),
                            (_OBJ + 0xAC, 4, _STAT),
                            (_OBJ + 0xC6, 2, h), (_STAT, 1, b)]}
                 for b, h in [(0, 0x1234), (0x10, 0), (0, 0xFFFF),
                              (0x10, 0x8000), (0, 1), (0x10, 0x1234),
                              (0, 0x42)]],
}




def _4114_cases():
    # Task CN: entry gate byte[0x040093b8]==0xfb; NVDM-style
    # reads via 0x800a40c callee-writes; switch byte filled by
    # 0x800a874 via r0; final loop steered via 0x8003fc4 returns.
    # Three hang cases cover unconditional self-loop blocks
    # (coverage via hit set; candidate verified to hang alike).
    GATE = (0x040093B8, 1, 0xFB)
    def idx(v):
        return (0x040093BA, 2, v & 0xFFFF)
    def arr(a, b, c=0):
        return [(0x040151B4, 4, a), (0x040151B8, 4, b),
                (0x040151BC, 4, c)]
    LOOP = {(0x08003FC4, i): v for i, v in enumerate([2, 2, 3, 4, 5])}
    def main_plan(switch, f4occ=0, extra_key=None):
        by = {(0x08003FF4, f4occ): 1, **LOOP}
        if extra_key:
            by.update(extra_key)
        return {"by_key": by,
                "writes": {(0x0800A874, 0): [(0, 0, 1, switch)]}}
    cases = [
        {"label": "directed: gate -5, idx1, switch c2, loop seq",
         "regs": [_S + 0x100], "pokes": [GATE, idx(1)] + arr(10, 10),
         "plan": main_plan(0xC2)},
        {"label": "directed: idx0 zero-array, switch 51, direct loop exit",
         "regs": [_S + 0x100], "pokes": [GATE, idx(0)] + arr(0, 0),
         "plan": main_plan(0x51)},
        {"label": "directed: idx2 large product, switch c8",
         "regs": [_S + 0x100], "pokes": [GATE, idx(2)] + arr(0x2000, 0x2000),
         "plan": main_plan(0xC8)},
        {"label": "directed: switch ef, 3110->0",
         "regs": [_S + 0x100], "pokes": [GATE, idx(1)] + arr(10, 10),
         "plan": main_plan(0xEF, extra_key={(0x08003110, 0): 0})},
        {"label": "directed: byte 0 then second a874 writes 20",
         "regs": [_S + 0x100], "pokes": [GATE, idx(1)] + arr(10, 10),
         "plan": {"by_key": dict(LOOP),
                  "writes": {(0x0800A874, 0): [(0, 0, 1, 0x00)],
                             (0x0800A874, 1): [(0, 0, 1, 0x20)]}}},
    ]
    tbl = [(0x04005F89, 1, 3), (0x04005F8A, 1, 0x11),
           (0x04005F8B, 1, 0x22), (0x04005F8C, 1, 0x33)]
    buf = [(2, 0, 1, 0x11), (2, 1, 1, 0x22), (2, 2, 1, 0x33),
           (2, 10, 2, 0)]
    cases.append(
        {"label": "directed: idx-1, a40c buf, 3ff4->0 second read, table match",
         "regs": [_S + 0x100], "pokes": [GATE, idx(-1)] + arr(10, 10) + tbl,
         "plan": {"by_key": {(0x08003FF4, 0): 0, (0x08003FF4, 1): 1, **LOOP},
                  "writes": {(0x0800A40C, 0): [(2, 0, 1, 0x11)],
                             (0x0800A40C, 1): buf,
                             (0x0800A874, 0): [(0, 0, 1, 0xC2)]}}})
    cases.append(
        {"label": "directed: idx-1, a40c buf, 3ff4->1 skip second read, table match",
         "regs": [_S + 0x100], "pokes": [GATE, idx(-1)] + arr(10, 10) + tbl,
         "plan": {"by_key": {(0x08003FF4, 0): 1, (0x08003FF4, 1): 1, **LOOP},
                  "writes": {(0x0800A40C, 0): buf,
                             (0x0800A874, 0): [(0, 0, 1, 0x51)]}}})
    tbl7 = []
    for i in range(7):
        b = 0x04005F78 + 0xA * i
        tbl7 += [(b + 0x11, 1, 1), (b + 0x12, 1, 0xEE)]
    cases.append(
        {"label": "directed: idx-1, buf0=0, all 7 table entries mismatch, return 1",
         "regs": [_S + 0x100], "pokes": [GATE, idx(-1)] + arr(10, 10) + tbl7,
         "plan": {"writes": {(0x0800A40C, 0): [(2, 0, 1, 0x00)],
                             (0x0800A40C, 1): buf}}})
    for lab, sw, extra in [("switch 30 hang", 0x30, None),
                           ("switch d0 hang", 0xD0, None),
                           ("switch ef 3110->-0x78 hang", 0xEF,
                            {(0x08003110, 0): 0xFFFFFF88})]:
        cases.append({"label": "directed: " + lab, "regs": [_S + 0x100],
                      "pokes": [GATE, idx(1)] + arr(10, 10),
                      "plan": main_plan(sw, extra_key=extra)})
    return cases


DIRECTED_CASES[0x08004114] = _4114_cases()

# Task HN directed cases.
# 0x08003230: the TBB cases 1..8 and the past-table 0x10 case
# need the table word at 0x0401516c non-zero (seeded pages can
# leave it zero, which collapses every case to the cbz exit).
DIRECTED_CASES[0x08003230] = [
    {"label": f"directed: arg {a}, table word set",
     "regs": [a],
     "pokes": [(0x0401516C, 4, 0x12345000)]}
    for a in (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0x10, 0x11, 0xFFFFFFFF)
] + [{"label": "directed: arg 2, table word zero",
      "regs": [2],
      "pokes": [(0x0401516C, 4, 0)]}]
# 0x0800326e: base==0 degenerate (CE refutation), base-16 digit
# branch, and the val==0 arm. ctx object at _OBJ holds the
# output cursor _S+0x2000; buf at _S+0x3000.
DIRECTED_CASES[0x0800326E] = [
    {"label": f"directed: val {v:#x} base {b}",
     "regs": [_OBJ, v, b, _S + 0x3000],
     "pokes": [(_OBJ, 4, _S + 0x2000)]}
    for v, b in ((0, 10), (5, 0), (9, 0), (10, 0), (255, 0),
                 (255, 16), (0xABCDEF, 16), (100, 10), (7, 2),
                 (0xFFFFFFFF, 16), (0x12345678, 8))
]
# 0x080031fc: plant a stubbed callback target at context +4
# (tranche 1 was INCONCLUSIVE because seeded inputs cannot
# produce a callable target); steer its return on one case.
DIRECTED_CASES[0x080031FC] = [
    {"label": "directed: callback planted, steer 0x55",
     "regs": [_OBJ],
     "pokes": [(_OBJ + 8, 4, 0x11223344),
               (0x040093B4, 4, 0x080032D4)],
     "plan": {"by_target": {0x080032D4: 0x55}}},
    {"label": "directed: callback planted, default return",
     "regs": [_OBJ],
     "pokes": [(_OBJ + 8, 4, 0),
               (0x040093B4, 4, 0x080032D4)]},
]
# 0x08003fc4: planted search tables (seeded walks over random
# table memory almost never complete). Table A entries
# {10,100},{20,200},{30,0}; table B {10,77},{0,0}.
DIRECTED_CASES[0x08003FC4] = [
    {"label": f"directed: table A key {k}",
     "regs": [k, _S + 0x2000],
     "pokes": [(_S + 0x2000, 4, 10), (_S + 0x2004, 4, 100),
               (_S + 0x2008, 4, 20), (_S + 0x200C, 4, 200),
               (_S + 0x2010, 4, 30), (_S + 0x2014, 4, 0)]}
    for k in (5, 15, 20, 25, 100, 0x80000005)
] + [
    {"label": "directed: table B key 10",
     "regs": [10, _S + 0x2000],
     "pokes": [(_S + 0x2000, 4, 10), (_S + 0x2004, 4, 77),
               (_S + 0x2008, 4, 0), (_S + 0x200C, 4, 0)]},
]
# 0x0800a60c: the identity constants at +0x28/+0x38 of the
# 0xA2050000 block never occur in seeded memory; plant each
# branch's exact state.
DIRECTED_CASES[0x0800A60C] = [
    {"label": "directed: P2 match, shortcut word",
     "regs": [],
     "pokes": [(0xA2050028, 4, 0x0DE517AB),
               (0xA2050038, 4, 0x0DE517A9)]},
    {"label": "directed: P2 match, other word",
     "regs": [],
     "pokes": [(0xA2050028, 4, 0x0DE517AB),
               (0xA2050038, 4, 0x11111111)]},
    {"label": "directed: P3 match, word equal",
     "regs": [],
     "pokes": [(0xA2050028, 4, 0x0F1FAA4E),
               (0xA2050038, 4, 0x0F1FAA4C)]},
    {"label": "directed: P3 match, word off by one",
     "regs": [],
     "pokes": [(0xA2050028, 4, 0x0F1FAA4E),
               (0xA2050038, 4, 0x0F1FAA4D)]},
    {"label": "directed: no match",
     "regs": [],
     "pokes": [(0xA2050028, 4, 0x22222222),
               (0xA2050038, 4, 0x33333333)]},
]
# 0x0800a75c: the six store combinations (sel 2/5 x field
# 0x10/0x18/0x28) — the seeded sweep never forms these args.
DIRECTED_CASES[0x0800A75C] = [
    {"label": f"directed: arg {a:#x}",
     "regs": [a]}
    for a in (0x12, 0x1A, 0x2A, 0x15, 0x1D, 0x2D, 0x00, 0x13)
]
# 0x0800a30a: planted table with a terminating zero entry at
# index 2 (tranche 1 INCONCLUSIVE: the seeded families never
# produced the terminator).
DIRECTED_CASES[0x0800A30A] = [
    {"label": "directed: two entries then terminator",
     "regs": [_OBJ, _S + 0x1000],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 0xAAAA), (_S + 0x2004, 4, 0x10),
               (_S + 0x2008, 4, 0xBBBB), (_S + 0x200C, 4, 0x20),
               (_S + 0x2010, 4, 0)]},
    {"label": "directed: terminator at index 0",
     "regs": [_OBJ, _S + 0x1000],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 0)]},
    {"label": "directed: one entry then terminator",
     "regs": [_OBJ, _S + 0x1000],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 0x1111), (_S + 0x2004, 4, 0x99),
               (_S + 0x2008, 4, 0)]},
    {"label": "directed: four entries then terminator",
     "regs": [_OBJ, _S + 0x1000],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 1), (_S + 0x2004, 4, 0x10),
               (_S + 0x2008, 4, 2), (_S + 0x200C, 4, 0x20),
               (_S + 0x2010, 4, 3), (_S + 0x2014, 4, 0x30),
               (_S + 0x2018, 4, 4), (_S + 0x201C, 4, 0x40),
               (_S + 0x2020, 4, 0)]},
    {"label": "directed: zero second words",
     "regs": [_OBJ, _S + 0x1000],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 0x55), (_S + 0x2004, 4, 0),
               (_S + 0x2008, 4, 0x66), (_S + 0x200C, 4, 0),
               (_S + 0x2010, 4, 0)]},
    {"label": "directed: three entries, large seconds",
     "regs": [_OBJ, _S + 0x1000],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 0x10001), (_S + 0x2004, 4, 0xFFFF),
               (_S + 0x2008, 4, 0x20002), (_S + 0x200C, 4, 0xEEEE),
               (_S + 0x2010, 4, 0x30003), (_S + 0x2014, 4, 0xDDDD),
               (_S + 0x2018, 4, 0)]},
    {"label": "directed: out struct reused as table page",
     "regs": [_OBJ, _S + 0x1800],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 0x77), (_S + 0x2004, 4, 0x11),
               (_S + 0x2008, 4, 0)]},
]
# 0x0800a4b4: the return -1 block (first entry whose first
# word is 0 while the value is still uncovered) needs a
# planted table; seeded walks terminate earlier.
DIRECTED_CASES[0x0800A4B4] = [
    {"label": "directed: zero first at index 0",
     "regs": [_OBJ, 10],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 0), (_S + 0x2004, 4, 5)]},
    {"label": "directed: zero first at index 1",
     "regs": [_OBJ, 100],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 2), (_S + 0x2004, 4, 3),
               (_S + 0x2008, 4, 0), (_S + 0x200C, 4, 7)]},
    {"label": "directed: exact boundary quotient",
     "regs": [_OBJ, 6],
     "pokes": [(_OBJ + 0x14, 4, _S + 0x2000),
               (_S + 0x2000, 4, 2), (_S + 0x2004, 4, 3),
               (_S + 0x2008, 4, 0), (_S + 0x200C, 4, 0)]},
]


def _caveat_research_mode():
    """Task LD: the frame-address caveat acceptance in
    semantic_check_nonleaf is RETIRED as an adjudication rule.
    This flag keeps the old acceptance reachable for diagnosis
    only: it logs loudly per use, and a run that used it comes
    back INCONCLUSIVE (which never counts in this tool's gate
    discipline), so its results can never be written as a
    standing."""
    return os.environ.get("BOOTREGION_CAVEAT_RESEARCH") == "1"


def semantic_check_nonleaf(orig: bytes, cand: bytes, addr: int,
                           region: bytes, callees=(),
                           returns_value: bool = True,
                           returns_pair: bool = False,
                           entry=None, cand_addr=None,
                           cand_entry=None):
    """(verdict, detail, coverage) for a non-leaf under the stubbed
    runner. PASS requires differential agreement under the identity
    plan and every contributing steered plan, AND full block
    coverage of the original over the union of runs.
    Task HO per-entry form: `entry` starts the original (whose
    bytes span [addr, addr+len(orig))) at an interior entry of a
    shared-body unit; the candidate image is placed at cand_addr
    and started at cand_entry (defaults: addr / the entry)."""
    callees = frozenset(callees)
    blocks, complete = cfg_blocks(orig, addr, start=entry)
    c_addr = addr if cand_addr is None else cand_addr
    c_entry = entry if cand_entry is None else cand_entry
    entry_addr = entry  # the directed-case loop below rebinds `entry`
    cases = _stub_cases(addr)
    hit = set()
    compared = skipped = 0
    stack_diffs = 0
    caveat_deltas = set()

    entry_pokes = ENTRY_POKES.get(
        entry_addr if entry_addr is not None else addr, ())

    # Task HU: declared MMIO poll models for this entry (empty
    # for every record that does not declare one).
    mmio_models = MMIO_POLL_MODELS.get(
        entry_addr if entry_addr is not None else addr, ())

    run_stats = {}

    def diff_run(plan, case_list, collect_hit):
        nonlocal compared, skipped, stack_diffs
        comp = skip = 0
        # Task HS: entry pokes are the entry's baseline state and
        # land FIRST; a directed case's pokes refine it. The old
        # order (case pokes, then entry pokes) let 0x08006ba8's
        # page-zeroing entry pokes wipe the segment table its
        # directed shapes plant inside the zeroed sysram pages —
        # part of the gap HR attributed to seed variance alone.
        pokes = tuple(entry_pokes) + \
            tuple(plan.get("pokes", ()) if plan else ())
        for regs, seed in case_list:
            o, oerr = _run_stubbed(orig, addr, region, regs, seed,
                                   callees, plan,
                                   hit if collect_hit else None,
                                   pokes=pokes, start=entry_addr,
                                   stats=run_stats,
                                   mmio_models=mmio_models)
            if o is None:
                skip += 1
                continue
            c, cerr = _run_stubbed(cand, c_addr, region, regs, seed,
                                   callees, plan, pokes=pokes,
                                   start=c_entry, stats=run_stats,
                                   mmio_models=mmio_models)
            if c is None:
                return ("INCONCLUSIVE",
                        f"candidate {cerr} where original completed")
            comp += 1
            why = _stub_compare(o, c, returns_value, returns_pair)
            if why:
                # Frame-address caveat — RETIRED as an acceptance
                # rule (Task LD, the JR treatment). This branch
                # used to accept a sole r0 divergence when r0 held
                # a stack-window address on both sides at a single
                # constant orig-cand delta (a port of the CM4
                # programme's verify_band classifier; JR closed
                # the original, KV convicted the one boot standing
                # it promoted, 0x08004a00). A frame-caveat-shaped
                # divergence is now a FAIL like any other: the
                # only sanctioned way to pass such a record is the
                # ae2run daemon's relativize_frame compare, which
                # lives outside this tool. Under the declared
                # research flag (BOOTREGION_CAVEAT_RESEARCH=1) the
                # old acceptance is reproduced for DIAGNOSIS ONLY:
                # it logs loudly per case and the caller downgrades
                # the run to INCONCLUSIVE, which never counts — a
                # research-mode result can never be a standing.
                if _caveat_research_mode() and returns_value and \
                        why.startswith("r0 differs") and \
                        all(o[0][i] == c[0][i] for i in range(4, 12)) and \
                        o[1] == c[1] and o[2] == c[2] and \
                        STUB_STACK <= o[0][0] < STUB_STACK + 0x10000 and \
                        STUB_STACK <= c[0][0] < STUB_STACK + 0x10000:
                    d = o[0][0] - c[0][0]
                    caveat_deltas.add(d)
                    print(f"[LD] CAVEAT RESEARCH MODE: frame-address"
                          f" caveat divergence at {addr:#x} accepted"
                          f" for diagnosis only (orig r0="
                          f"0x{o[0][0]:08X} cand r0=0x{c[0][0]:08X}"
                          f" delta {d:#x}) — NOT a standing; the"
                          f" normal-mode verdict is FAIL",
                          file=sys.stderr, flush=True)
                else:
                    return "FAIL", (f"{why} (orig r0=0x{o[0][0]:08X} "
                                    f"cand r0=0x{c[0][0]:08X})")
            if o[3] != c[3]:
                stack_diffs += 1
        compared += comp
        skipped += skip
        return None, None

    verdict, detail = diff_run(None, cases, True)
    if verdict:
        return verdict, detail, None
    covered = {b for b, e in blocks.items()
               if any(b <= h < e for h in hit)}
    contributing = []
    # Task CN directed cases: provenance-derived (regs, pokes,
    # plan) tuples for blocks behind exact memory/argument states
    # the seeded families and steering value sets cannot reach
    # (see DIRECTED_CASES). Applied identically to both sides;
    # they contribute coverage and compared cases like any plan.
    if len(covered) < len(blocks) or compared < 6:
        for entry in DIRECTED_CASES.get(
                entry_addr if entry_addr is not None else addr, []):
            plan = dict(entry.get("plan") or {})
            plan["pokes"] = entry.get("pokes", ())
            plan["label"] = entry["label"]
            regs = list(entry["regs"]) + [0] * (13 - len(entry["regs"]))
            # Task HS: a directed case may carry its own case seed
            # ("seed"); the seeded demand-page contents are a
            # function of (seed, page), so shapes whose dispatch
            # variance lives in seeded memory need the seed that
            # won in exploration, not the fixed default. Entries
            # without "seed" run at 12345 exactly as before.
            verdict, detail = diff_run(
                plan, [(regs, entry.get("seed", 12345))], True)
            if verdict:
                return verdict, (f"under directed case "
                                 f"{entry['label']}: {detail}"), None
            covered = {b for b, e in blocks.items()
                       if any(b <= h < e for h in hit)}
            contributing.append(entry["label"])
    if len(covered) < len(blocks):
        values = [0, 1, 2, 3, 0xFFFFFFFF, 0x80000000, 0x100, 0x10000]
        probe_cases = cases[:8]
        # Targets to steer: each callee, plus None = a default plan
        # steering EVERY call exit (the indirect-call form, where
        # the target is data-dependent and names no callee).
        steer_targets = sorted(callees) + [None]
        for target in steer_targets:
            for v in values:
                if target is None:
                    plan = {"default": v, "label":
                            f"steer default -> {v:#x}"}
                else:
                    plan = {"by_target": {target: v}, "label":
                            f"steer {target:#x} -> {v:#x}"}
                h2 = set()
                for regs, seed in probe_cases:
                    _run_stubbed(orig, addr, region, regs, seed,
                                 callees, plan, h2, pokes=entry_pokes, start=entry_addr,
                                 mmio_models=mmio_models)
                new = {b for b, e in blocks.items()
                       if b not in covered and
                       any(b <= h < e for h in h2)}
                if not new:
                    continue
                verdict, detail = diff_run(plan, probe_cases, True)
                if verdict:
                    return verdict, (f"under steering plan "
                                     f"{plan['label']}: {detail}"), None
                covered |= new
                contributing.append(plan["label"])
                if len(covered) == len(blocks):
                    break
            if len(covered) == len(blocks):
                break
    if len(covered) < len(blocks) and compared >= 6:
        # Round 2: occurrence-keyed plans (Task CA's discipline) —
        # a block behind the Nth call to the same callee returning
        # a specific value is invisible to by-target plans.
        probe_cases = cases[:8]
        for target in sorted(callees):
            for occ in range(4):
                for v in (0, 1, 0xFFFFFFFF):
                    plan = {"by_key": {(target, occ): v}, "label":
                            f"steer {target:#x}@{occ} -> {v:#x}"}
                    h2 = set()
                    for regs, seed in probe_cases:
                        _run_stubbed(orig, addr, region, regs, seed,
                                     callees, plan, h2, pokes=entry_pokes, start=entry_addr,
                                     mmio_models=mmio_models)
                    new = {b for b, e in blocks.items()
                           if b not in covered and
                           any(b <= h < e for h in h2)}
                    if not new:
                        continue
                    verdict, detail = diff_run(plan, probe_cases, True)
                    if verdict:
                        return verdict, (f"under steering plan "
                                         f"{plan['label']}: {detail}"), None
                    covered |= new
                    contributing.append(plan["label"])
                    if len(covered) == len(blocks):
                        break
                if len(covered) == len(blocks):
                    break
            if len(covered) == len(blocks):
                break
    if len(caveat_deltas) > 1:
        return "FAIL", (f"frame-address caveat with non-constant "
                        f"deltas {sorted(caveat_deltas)[:4]}"), None
    cov = {"blocks_total": len(blocks), "blocks_covered": len(covered),
           "hit_addrs": sorted(hit),
           "cfg_complete": complete,
           "even_call_abstracts":
               run_stats.get("even_call_abstracts", 0),
           "uncovered": [f"{b:#x}" for b in sorted(set(blocks) - covered)],
           "steered_plans": contributing,
           "frame_caveat_delta": (next(iter(caveat_deltas))
                                  if caveat_deltas else None)}
    if compared < 6:
        return "INCONCLUSIVE", (f"only {compared} comparable cases "
                                f"completed ({skipped} skipped)"), cov
    if len(covered) < len(blocks):
        return "INCONCLUSIVE", (
            f"differential agrees on {compared} cases but block "
            f"coverage is {len(covered)}/{len(blocks)} — uncovered: "
            f"{cov['uncovered'][:8]}"), cov
    if not complete:
        return "INCONCLUSIVE", (
            f"differential agrees on {compared} cases with full "
            f"coverage of the decoded CFG ({len(blocks)} blocks), "
            "but the CFG is incomplete (indirect transfer / jump "
            "table through memory): reachable code outside the CFG "
            "is unproven, so this is not a proof"), cov
    stack_note = ("stack bytes also identical" if stack_diffs == 0 else
                  f"frame-private stack bytes differed in {stack_diffs} "
                  "case(s) (not gated, band model)")
    steer_note = (f"; steering contributed via {len(contributing)} "
                  "plan(s)" if contributing else "")
    if caveat_deltas:
        # Reachable only in research mode (BOOTREGION_CAVEAT_
        # RESEARCH=1): the normal-mode path returns FAIL at the
        # divergence itself. The retired acceptance reproduced
        # the era result, but a research run is a diagnosis,
        # never a standing — INCONCLUSIVE never counts.
        d = next(iter(caveat_deltas))
        return "INCONCLUSIVE", (
            f"frame-address caveat divergence at constant delta "
            f"{d:#x} accepted under the RETIRED rule for diagnosis "
            f"only (BOOTREGION_CAVEAT_RESEARCH=1): the differential "
            f"otherwise agrees on {compared} cases with full block "
            f"coverage {len(covered)}/{len(blocks)} — RESEARCH "
            f"RESULT, never a standing; the normal-mode verdict "
            f"for this candidate is FAIL"), cov
    return "PASS", (f"{compared} seeded cases ({skipped} skipped): "
                    f"AAPCS registers + non-stack memory identical "
                    f"(call-stubbed model{steer_note}); full block "
                    f"coverage {len(covered)}/{len(blocks)}; "
                    f"{stack_note}"), cov


def _run_one(code: bytes, regs_in, case_seed: int, code_base: int = None):
    """Run one side; pages mapped on demand, seeded identically.
    Returns ((regs, sp, {page_base: bytes}), None) or (None, err).
    code_base defaults to SEM_CODE; the original is placed at
    SEM_CODE + (vma & 3) by semantic_check so its PC-relative pool
    loads compute the same Align(PC, 4) as at the real VMA (boot
    functions at 2 mod 4 otherwise read their pools two bytes off)."""
    import random
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                         UcError, UC_HOOK_MEM_INVALID)
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                                   UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
                                   UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR,
                                   UC_ARM_REG_PC)
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    pages = {}

    def seed_page(base):
        rng = random.Random(f"by:{case_seed}:{base:#x}")
        return bytes(rng.randrange(256) for _ in range(PAGE))

    def ensure(base):
        base &= ~(PAGE - 1)
        if base not in pages:
            uc.mem_map(base, PAGE)
            uc.mem_write(base, seed_page(base))
            pages[base] = True
        return base

    def hook_invalid(uc_, access, address, size, value, user_data):
        ensure(address)
        return True

    if code_base is None:
        code_base = SEM_CODE
    uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
    ensure(code_base)
    uc.mem_write(code_base, code)
    ensure(SEM_STACK + 0x8000 - PAGE)
    ensure(SEM_STACK + 0x8000)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
               UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6, UC_ARM_REG_R7,
               UC_ARM_REG_R8, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs_in):
        uc.reg_write(rid, val)
    sp0 = SEM_STACK + 0x8000
    uc.reg_write(UC_ARM_REG_SP, sp0)
    uc.reg_write(UC_ARM_REG_LR, SEM_SENTINEL | 1)
    try:
        uc.emu_start(code_base | 1, SEM_SENTINEL, count=20000)
    except UcError as e:
        return None, f"fault: {e}"
    if uc.reg_read(UC_ARM_REG_PC) != SEM_SENTINEL:
        return None, "did not return (instruction cap or wild branch)"
    regs_out = [uc.reg_read(r) for r in reg_ids]
    sp = uc.reg_read(UC_ARM_REG_SP)
    # the code page is excluded: orig and candidate bytes differ by
    # construction (pipeline.py's model likewise compares only the
    # scratch and stack regions, never the code).
    mem = {base: bytes(uc.mem_read(base, PAGE)) for base in sorted(pages)
           if base != SEM_CODE}
    return (regs_out, sp, mem), None


def semantic_check(orig: bytes, cand: bytes, addr: int, cases: int = 24):
    """(verdict, detail): PASS / FAIL / INCONCLUSIVE — pipeline.py's
    seeded-case model, with on-demand page mapping so MMIO/RAM
    accesses execute instead of faulting the case away."""
    import random
    rng = random.Random(addr)
    compared = skipped = 0
    for case in range(cases):
        family = case % 3
        regs = []
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = SEM_SCRATCH + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + [rng.randrange(0, 256) for _ in range(9)]
        else:
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(SEM_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2**32))
                else:
                    regs.append(SEM_SCRATCH + rng.randrange(0, 0x1000))
        scratch_seed = rng.randrange(1 << 30)
        # give both sides the same scratch contents: pre-map scratch
        # by folding the seed into regs-independent page seeds — the
        # runner seeds pages from (case_seed, base); use a per-case
        # seed shared by both runs.
        o, oerr = _run_one(orig, regs, scratch_seed,
                           code_base=SEM_CODE + (addr & 3))
        if o is None:
            skipped += 1
            continue
        c, cerr = _run_one(cand, regs, scratch_seed)
        if c is None:
            return "INCONCLUSIVE", f"candidate {cerr} where original completed (case {case})"
        compared += 1
        if o != c:
            diffs = [i for i in range(13) if o[0][i] != c[0][i]]
            if diffs:
                why = f"r{diffs[0]} differs"
            elif o[1] != c[1]:
                why = "sp differs"
            else:
                why = "memory writes differ"
            return "FAIL", f"case {case}: {why} (orig r0=0x{o[0][0]:08X} cand r0=0x{c[0][0]:08X})"
    if compared < 6:
        return "INCONCLUSIVE", (f"only {compared} comparable cases completed "
                                f"({skipped} skipped: original faults / no return on synthetic inputs)")
    return "PASS", f"{compared} seeded input cases ({skipped} skipped): registers + memory writes identical"


def probe(fn, compiler_names, semantic: bool, baseline: bytes):
    addr = int(fn["address"], 16)
    size = fn["size"]
    src = Path(fn["source"])
    if not src.is_absolute():
        src = DECOMP / src
    orig = baseline[addr - XIP: addr - XIP + size]
    result = {"address": fn["address"], "symbol": fn["symbol"],
              "size": size, "leaf": fn.get("leaf", True), "compilers": {}}
    best_cand = {}
    for cname in compiler_names:
        cfg = COMPILERS[cname]
        if not Path(cfg["cc"]).exists():
            result["compilers"][cname] = {"error": f"compiler not found: {cfg['cc']}"}
            continue
        per = {}
        for opt in OPT_LEVELS:
            tag = f"{fn['symbol']}_{cname}"
            try:
                obj = compile_obj(cfg, src, opt, tag)
                if fn.get("leaf", True):
                    cand = section_bytes(cfg, obj, addr, tag + f"_{opt[1:]}")
                else:
                    cand = vma_bytes(cfg, obj, fn["symbol"], addr, tag + f"_{opt[1:]}")
                verdict = "PASS" if cand == orig else "FAIL"
                per[opt] = {"byte_compare": verdict,
                            "cand_len": len(cand),
                            "class": classify(orig, cand)}
                if opt == "-Os":
                    best_cand[cname] = cand
            except RuntimeError as e:
                per[opt] = {"error": str(e)[:200]}
        result["compilers"][cname] = per
    byte_pass = [(c, o) for c, per in result["compilers"].items()
                 if isinstance(per, dict)
                 for o, p in per.items() if isinstance(p, dict)
                 and p.get("byte_compare") == "PASS"]
    if byte_pass:
        result["tier"] = "C-byte"
        result["byte_pass"] = [f"{c}@{o}" for c, o in byte_pass]
    elif semantic and fn.get("leaf", True):
        # semantic differential on the gcc13 -Os candidate (the
        # build compiler) when available, else the first candidate.
        cand = best_cand.get("gcc13") or next(iter(best_cand.values()), None)
        if cand is None:
            result["tier"] = "asm"
            result["semantic"] = {"verdict": "INCONCLUSIVE",
                                  "detail": "no compiler produced a candidate"}
        else:
            verdict, detail = semantic_check(orig, cand, addr)
            result["semantic"] = {"verdict": verdict, "detail": detail,
                                  "candidate": "gcc13@-Os"}
            result["tier"] = "C-semantic" if verdict == "PASS" else "asm"
    elif semantic and not fn.get("leaf", True):
        # Task CE: non-leaf semantic proof under the call-stubbing
        # runner (callees + returns_value come from the manifest).
        cand = best_cand.get("gcc13") or next(iter(best_cand.values()), None)
        if cand is None:
            result["tier"] = "asm"
            result["semantic"] = {"verdict": "INCONCLUSIVE",
                                  "detail": "no compiler produced a candidate"}
        else:
            callees = [int(c, 16) if isinstance(c, str) else c
                       for c in fn.get("callees", [])]
            verdict, detail, cov = semantic_check_nonleaf(
                orig, cand, addr, baseline, callees,
                fn.get("returns_value", True),
                fn.get("returns_pair", False))
            result["semantic"] = {"verdict": verdict, "detail": detail,
                                  "candidate": "gcc13@-Os",
                                  "coverage": cov}
            result["tier"] = "C-semantic" if verdict == "PASS" else "asm"
    else:
        result["tier"] = "asm"
    return result


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--compilers", default="gcc13,gcc15,llvm-et")
    ap.add_argument("--semantic", action="store_true")
    ap.add_argument("--out")
    args = ap.parse_args()
    if not BASELINE.exists():
        raise SystemExit(f"baseline not found: {BASELINE} — build the "
                         "region from the unmodified asm-bytes source "
                         "first (bootregion_build.py) and snapshot it")
    baseline = BASELINE.read_bytes()
    man = json.loads(Path(args.manifest).read_text())
    names = [c.strip() for c in args.compilers.split(",") if c.strip()]
    results = [probe(fn, names, args.semantic, baseline)
               for fn in man["functions"]]
    from collections import Counter
    summary = dict(Counter(r["tier"] for r in results))
    summary["total"] = len(results)
    doc = {"summary": summary, "results": results}
    text = json.dumps(doc, indent=1)
    if args.out:
        Path(args.out).write_text(text)
    print(json.dumps(summary, indent=1))
    return 0


# Task HO directed cases.
# 0x0800326c: preset entry of the 0x0800326e number printer; the
# hex-digit arm at 0x80032ba needs remainder > 9 at base 16.
DIRECTED_CASES[0x0800326C] = [
    {"label": f"directed: val {v:#x} base {b}",
     "regs": [_OBJ, v, b, _S + 0x3000],
     "pokes": [(_OBJ, 4, _S + 0x2000)]}
    for v, b in ((0, 10), (5, 0), (9, 0), (10, 0), (255, 0),
                 (255, 16), (0xABCDEF, 16), (100, 10), (7, 2),
                 (0xFFFFFFFF, 16), (0x12345678, 8))
]
# Soft-float shared-body entries (0x08005e64 body): the seeded
# cases never reach the body's special-value arms (zero / Inf /
# NaN / subnormal handling at 0x8005fce, 0x8005ff4, 0x8005ffc,
# 0x8006000). Directed float bit-pattern pairs per entry.
_SF_SPECIALS = (0x00000000, 0x80000000, 0x3F800000, 0xBF800000,
                0x7F800000, 0xFF800000, 0x7FC00000, 0xFFC00000,
                0x00000001, 0x007FFFFF, 0x00800000, 0x7F7FFFFF,
                0x3F000000, 0x4B000000)
for _e in (0x080060DC, 0x080060E6, 0x08006106, 0x08006152):
    DIRECTED_CASES[_e] = [
        {"label": f"directed: sf {a:#010x} {b:#010x}", "regs": [a, b]}
        for a in _SF_SPECIALS
        for b in (0x00000000, 0x3F800000, 0x7F800000, 0x7FC00000, a)]
# 64-bit integer -> double entries: r0:r1 is the integer.

# Task HP: 0x080061d0 (double-precision body of the same soft-float
# family): the seeded families never reach its underflow shift
# arms (0x80062c0/0x80062c8/0x80062cc/0x8006304/0x8006334, banded
# by the result-exponent register) or its overflow arm
# (0x8006284). Directed double bit-pattern pairs: (r0:r1) x
# (r2:r3) over zero / subnormal / min-normal / 1.0 / max-normal /
# Inf / NaN patterns, both signs.
_DBL_PATTERNS = (
    (0x00000000, 0x00000000), (0x00000001, 0x00000000),
    (0xFFFFFFFF, 0x000FFFFF), (0x00000000, 0x00100000),
    (0x00000000, 0x3FF00000), (0x00000000, 0x40000000),
    (0xFFFFFFFF, 0x7FEFFFFF), (0x00000000, 0x7FF00000),
    (0x00000001, 0x7FF80000), (0x00000000, 0x80000000),
    (0x00000000, 0x80100000), (0x00000000, 0xBFF00000),
    (0x00000000, 0xFFF00000))
_DBL_PARTNERS = ((0x00000000, 0x00000000), (0x00000000, 0x3FF00000),
                 (0x00000000, 0x00100000), (0xFFFFFFFF, 0x7FEFFFFF),
                 (0x00000000, 0x7FF00000), (0x00000001, 0x00000000))
DIRECTED_CASES[0x080061D0] = [
    {"label": f"directed: dbl {a[1]:#010x}:{a[0]:#010x} "
              f"{b[1]:#010x}:{b[0]:#010x}",
     "regs": [a[0], a[1], b[0], b[1]]}
    for a in _DBL_PATTERNS
    for b in _DBL_PARTNERS + (a,)]
# Deep-underflow exponent windows for the 0x8006304 / 0x8006334
# shift bands: operand pairs whose product/quotient lands at
# exponents near -1000, -1050, -1075, -1100 (subnormal-output
# range, above the flush-to-zero arm at r4 <= -0x36 past 0x80062b2).
for _a, _b in (((0x00000000, 0x1A700000), (0x00000000, 0x23D00000)),
               ((0x00000000, 0x1A700000), (0x00000000, 0x5C100000)),
               ((0x00000000, 0x20B00000), (0x00000000, 0x5F300000)),
               ((0x00000000, 0x14300000), (0x00000000, 0x58F00000)),
               ((0x00000000, 0x23D00000), (0x00000000, 0x23D00000)),
               ((0x00000000, 0x00100000), (0x00000000, 0x3FF00000)),
               ((0x00000001, 0x00000000), (0x00000000, 0x40000000)),
               ((0x00000000, 0x7FEFFFFF), (0x00000000, 0x00100000)),
               ((0x00000000, 0x18E00000), (0x00000000, 0x23D00000)),
               ((0x00000000, 0x17F00000), (0x00000000, 0x23D00000)),
               ((0x00000000, 0x18E00000), (0x00000000, 0x5C100000)),
               ((0x00000000, 0x17F00000), (0x00000000, 0x5C100000))):
    DIRECTED_CASES[0x080061D0].append(
        {"label": f"directed: dbl-deep {_a[1]:#010x}:{_a[0]:#010x} "
                  f"{_b[1]:#010x}:{_b[0]:#010x}",
         "regs": [_a[0], _a[1], _b[0], _b[1]]})
# 0x08006424 is the sibling double body (double -> float): the
# same directed patterns reach its overflow / boundary arms
# (0x8006538, 0x8006568, 0x8006580) and, through its restart edge
# to 0x80062ae, the shared underflow arms above. Its directed
# cases run with r4-r12 zeroed, which is also the entry model
# its identity family needs (see RESULTS-HP item 1).
DIRECTED_CASES[0x08006424] = list(DIRECTED_CASES[0x080061D0])
# Task HP: 0x080068e0 (64-bit unsigned division): the seeded
# families cover only its main line; its normalization, quotient-
# correction and small-divisor arms need directed operand pairs
# (r0:r1 = dividend, r2:r3 = divisor). The remainder write goes
# through the ENTRY_POKES pointer above.
_DIVIDENDS = ((0x00000000, 0x00000000), (0x00000001, 0x00000000),
              (0xFFFFFFFF, 0x00000000), (0x00000000, 0x00000001),
              (0xFFFFFFFF, 0xFFFFFFFF), (0x00000000, 0x80000000),
              (0x12345678, 0x9ABCDEF0), (0x00000000, 0x00010000),
              (0x00010000, 0x00000000), (0x00000005, 0x00000000))
_DIVISORS = ((0x00000001, 0x00000000), (0x00000002, 0x00000000),
             (0x00000003, 0x00000000), (0xFFFFFFFF, 0x00000000),
             (0x00000000, 0x00000001), (0x00000001, 0x00000001),
             (0x00010001, 0x00000000), (0x00000000, 0x80000000),
             (0xFFFFFFFF, 0xFFFFFFFF), (0x00000007, 0x00000000))
DIRECTED_CASES[0x080068E0] = [
    {"label": f"directed: uldiv {a[1]:#x}:{a[0]:#x} / "
              f"{b[1]:#x}:{b[0]:#x}",
     "regs": [a[0], a[1], b[0], b[1]]}
    for a in _DIVIDENDS for b in _DIVISORS]
# Search-found pairs (Task HP randomized hit search over the
# original, biased to small/edge divisors): each reaches a
# quotient-correction arm the pattern cross misses.
for _regs in ((0xF9D5926B, 0x20BB8055, 0x002088B0, 0x00000000),
              (0x07B6306D, 0x5F18034C, 0x000058E1, 0x00000004),
              (0xA75571AB, 0x64A590CC, 0x8000C6B5, 0x00000000),
              (0xB1C52DB1, 0xF06089E3, 0x0008E8CF, 0x00000000),
              (0x5DBC6B7A, 0x2C4E4491, 0x8000D50B, 0x00000000),
              (0xB2C599E8, 0x6539A43D, 0xFFFF2FB7, 0x0000837D)):
    DIRECTED_CASES[0x080068E0].append(
        {"label": f"directed: uldiv search "
                  f"{_regs[1]:#x}:{_regs[0]:#x} / "
                  f"{_regs[3]:#x}:{_regs[2]:#x}",
         "regs": list(_regs)})

# Task HR: analytic Knuth-D construction for the path-C first-digit
# subtract-2 arm 0x8006afa (the one reachable named arm HP's search
# missed). s = clz(divisor hi) = 31, normalised V_hi = 0x8000FFFF:
# qhat = 0xFFFE, rhat = 0, T = u2 = 0, P = qhat*v_low = 0xFFFC0002
# > T + V_hi (no carry in T + V_hi), so the estimate drops by 2.
# Divisor (1, 0x0001FFFE) << 31 normalises to V_hi = 0x8000FFFF;
# dividend hi 0xFFFE0000 gives num = hi >> 1 = 0x7FFF0000 and
# U_mid >> 16 = 0. Verified against the original (quotient
# 0xFFFC0009 == (hi:lo) // divisor in bignum arithmetic).
DIRECTED_CASES[0x080068E0].append(
    {"label": "directed: uldiv knuth-c-sub2 "
              "0xfffe0000:0x0 / 0x1:0x1fffe",
     "regs": [0x00000000, 0xFFFE0000, 0x0001FFFE, 0x00000001]})
# Task HR: the clz(divisor hi) == 0 shortcut arm 0x8006b90 needs
# divisor hi == dividend hi >= 2^31 with divisor lo > dividend lo
# (divisor > dividend by one low unit, quotient 0).
DIRECTED_CASES[0x080068E0].append(
    {"label": "directed: uldiv d>n clz0 "
              "0x80000000:0x0 / 0x80000000:0x1",
     "regs": [0x00000000, 0x80000000, 0x00000001, 0x80000000]})

# Task HR: 0x08006ba8 (boot service dispatcher) directed
# shapes — the HR campaign's winning orig-only shapes,
# transcribed from decomp/cwork/boot-hr (shapes.py, camp9-12,
# session plants). Each shape runs under two seeded register
# variants; the sysram zero state is in ENTRY_POKES above.
DIRECTED_CASES[0x08006BA8] = [
    {'label': 'directed: hr base v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': []},
    {'label': 'directed: hr base v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': []},
    {'label': 'directed: hr T3 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67146702, 1, 2), (67146720, 1, 5), (67146738, 1, 6), (67146756, 1, 9), (67146774, 1, 10), (67146792, 1, 11), (67146810, 1, 12), (67146828, 1, 17), (67146846, 1, 23), (67146864, 1, 255)]},
    {'label': 'directed: hr T3 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67146702, 1, 2), (67146720, 1, 5), (67146738, 1, 6), (67146756, 1, 9), (67146774, 1, 10), (67146792, 1, 11), (67146810, 1, 12), (67146828, 1, 17), (67146846, 1, 23), (67146864, 1, 255)]},
    {'label': 'directed: hr C0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 0)]},
    {'label': 'directed: hr C0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 0)]},
    {'label': 'directed: hr C1t v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 134283265)]},
    {'label': 'directed: hr C1t v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 134283265)]},
    {'label': 'directed: hr C2t v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 134283265)], 'plan': {'by_key': {(134283264, 0): 0}}},
    {'label': 'directed: hr C2t v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 134283265)], 'plan': {'by_key': {(134283264, 0): 0}}},
    {'label': 'directed: hr F103a v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 259)]}}},
    {'label': 'directed: hr F103a v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 259)]}}},
    {'label': 'directed: hr F103b v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 259)]}, 'by_target': {134236352: 0}}},
    {'label': 'directed: hr F103b v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 259)]}, 'by_target': {134236352: 0}}},
    {'label': 'directed: hr F100a v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr F100a v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr F100b v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 0), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134234372: 0}}},
    {'label': 'directed: hr F100b v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 0), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134234372: 0}}},
    {'label': 'directed: hr A1 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A1 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A2 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840), (67196744, 4, 134316032), (67196748, 4, 4096), (67196752, 4, 134316032)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A2 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840), (67196744, 4, 134316032), (67196748, 4, 4096), (67196752, 4, 134316032)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A3 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134316032), (67196724, 4, 4096), (67196728, 4, 134316032), (67196732, 4, 134299648), (67196736, 4, 4096), (67196740, 4, 134299648), (67196744, 4, 134307840), (67196748, 4, 4096), (67196752, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A3 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134316032), (67196724, 4, 4096), (67196728, 4, 134316032), (67196732, 4, 134299648), (67196736, 4, 4096), (67196740, 4, 134299648), (67196744, 4, 134307840), (67196748, 4, 4096), (67196752, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A4 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A4 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A5 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 1), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A5 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 1), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr B808->0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'by_target': {134264840: 0}}},
    {'label': 'directed: hr B808->0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'by_target': {134264840: 0}}},
    {'label': 'directed: hr DUP key v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(134217776, 4, 0)]},
    {'label': 'directed: hr DUP key v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(134217776, 4, 0)]},
    {'label': 'directed: hr DUMM@1 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(134217776, 4, 1296913732), (134217780, 4, 1145980249), (67133828, 4, 0), (67133832, 4, 0)]},
    {'label': 'directed: hr DUMM@1 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(134217776, 4, 1296913732), (134217780, 4, 1145980249), (67133828, 4, 0), (67133832, 4, 0)]},
    {'label': 'directed: hr F103c v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 259)], (134236352, 0): [(0, 0, 1, 1)]}, 'by_target': {134236352: 0}}},
    {'label': 'directed: hr F103c v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 259)], (134236352, 0): [(0, 0, 1, 1)]}, 'by_target': {134236352: 0}}},
    {'label': 'directed: hr F100c 48c0 ident v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr F100c 48c0 ident v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr F100d 8b48 ident v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134240644: 1}}},
    {'label': 'directed: hr F100d 8b48 ident v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134240644: 1}}},
    {'label': 'directed: hr F100e 5984 ident v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0}}},
    {'label': 'directed: hr F100e 5984 ident v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0}}},
    {'label': 'directed: hr F100f bad magic v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 34), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr F100f bad magic v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 34), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A6 4a3e->0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134236734: 0}}},
    {'label': 'directed: hr A6 4a3e->0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134236734: 0}}},
    {'label': 'directed: hr A7 small +0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 32768), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A7 small +0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 32768), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A8 5dc6->0 len0/len1000 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 2), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 0), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr A8 5dc6->0 len0/len1000 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 2), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 0), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr A9 5dc6->0 len1000 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr A9 5dc6->0 len1000 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr A10 mode3 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 3), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A10 mode3 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 3), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A11 mode3 5dc6->0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 3), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr A11 mode3 5dc6->0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 3), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr A12 overlap v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 2), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 32768), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A12 overlap v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 2), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 32768), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A13 sort2 swap v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134316032), (67196724, 4, 4096), (67196728, 4, 134299648), (67196732, 4, 134299648), (67196736, 4, 4096), (67196740, 4, 134307840), (67196744, 4, 134307840), (67196748, 4, 4096), (67196752, 4, 134316032)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr A13 sort2 swap v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134316032), (67196724, 4, 4096), (67196728, 4, 134299648), (67196732, 4, 134299648), (67196736, 4, 4096), (67196740, 4, 134307840), (67196744, 4, 134307840), (67196748, 4, 4096), (67196752, 4, 134316032)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr DUMM@2 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(134217824, 4, 1296913732), (134217828, 4, 1145980249), (67133828, 4, 0), (67133832, 4, 8)]},
    {'label': 'directed: hr DUMM@2 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(134217824, 4, 1296913732), (134217828, 4, 1145980249), (67133828, 4, 0), (67133832, 4, 8)]},
    {'label': 'directed: hr BIG4 mode0 5dc6->0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 143736832), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 8392704), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr BIG4 mode0 5dc6->0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 143736832), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 8392704), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr F100g 40a4->0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0}}},
    {'label': 'directed: hr F100g 40a4->0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0}}},
    {'label': 'directed: hr F100h 4db2->0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0, 134237618: 0}}},
    {'label': 'directed: hr F100h 4db2->0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0, 134237618: 0}}},
    {'label': 'directed: hr B84C->0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [], 'plan': {'by_target': {134264908: 0}}},
    {'label': 'directed: hr B84C->0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [], 'plan': {'by_target': {134264908: 0}}},
    {'label': 'directed: hr BIG mode2 tbl v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 143736832), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 8392704), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr BIG mode2 tbl v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 143736832), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 8392704), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hr E all-len0 N=1 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 0), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr E all-len0 N=1 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 0), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hr F100h sb v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648), (67146672, 4, 134236735)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0, 134237618: 0}}},
    {'label': 'directed: hr F100h sb v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648), (67146672, 4, 134236735)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0, 134237618: 0}}},
    {'label': 'directed: hr spin DUMM@0 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(134217728, 4, 1296913732), (134217732, 4, 1145980249)]},
    {'label': 'directed: hr spin DUMM@0 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(134217728, 4, 1296913732), (134217732, 4, 1145980249)]},
    {'label': 'directed: hr e12 byte446 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67195974, 1, 1)], 'plan': {'by_target': {134264908: 0}}},
    {'label': 'directed: hr e12 byte446 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67195974, 1, 1)], 'plan': {'by_target': {134264908: 0}}},
    {'label': 'directed: hr session name len10 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67133321, 1, 10), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (67133325, 1, 51), (67133326, 1, 52), (67133327, 1, 53), (67133328, 1, 54), (67133329, 1, 55), (67133330, 1, 56), (67133331, 1, 57)]},
    {'label': 'directed: hr session name len10 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67133321, 1, 10), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (67133325, 1, 51), (67133326, 1, 52), (67133327, 1, 53), (67133328, 1, 54), (67133329, 1, 55), (67133330, 1, 56), (67133331, 1, 57)]},
    {'label': 'directed: hr session name len3 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50)]},
    {'label': 'directed: hr session name len3 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50)]},
    {'label': 'directed: hr session stream tst-arm v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (67137780, 1, 1), (67137781, 1, 4), (67137782, 1, 5), (67137783, 1, 0), (67137784, 1, 0), (67137785, 1, 0), (67137786, 1, 1), (67137787, 1, 4), (67137788, 1, 5), (67137789, 1, 16), (67137790, 1, 0), (67137791, 1, 0), (67137792, 1, 3), (67137793, 1, 0), (67137794, 1, 4), (67137795, 1, 0)]},
    {'label': 'directed: hr session stream tst-arm v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (67137780, 1, 1), (67137781, 1, 4), (67137782, 1, 5), (67137783, 1, 0), (67137784, 1, 0), (67137785, 1, 0), (67137786, 1, 1), (67137787, 1, 4), (67137788, 1, 5), (67137789, 1, 16), (67137790, 1, 0), (67137791, 1, 0), (67137792, 1, 3), (67137793, 1, 0), (67137794, 1, 4), (67137795, 1, 0)]},
    {'label': 'directed: hr session stream tag3 v0', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (67137780, 1, 1), (67137781, 1, 4), (67137782, 1, 5), (67137783, 1, 0), (67137784, 1, 0), (67137785, 1, 0), (67137786, 1, 1), (67137787, 1, 4), (67137788, 1, 5), (67137789, 1, 0), (67137790, 1, 0), (67137791, 1, 0), (67137792, 1, 3), (67137793, 1, 0), (67137794, 1, 4), (67137795, 1, 0)]},
    {'label': 'directed: hr session stream tag3 v1', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (67137780, 1, 1), (67137781, 1, 4), (67137782, 1, 5), (67137783, 1, 0), (67137784, 1, 0), (67137785, 1, 0), (67137786, 1, 1), (67137787, 1, 4), (67137788, 1, 5), (67137789, 1, 0), (67137790, 1, 0), (67137791, 1, 0), (67137792, 1, 3), (67137793, 1, 0), (67137794, 1, 4), (67137795, 1, 0)]},
]
# Task HS: seeded variants of the HR shapes above. The
# directed-case mechanism ran every entry at the fixed seed
# 12345, but the dispatch variance lives in the seeded
# demand-page contents, so the HR exploration union (275/401)
# sat 116 blocks above the gate figure. Each entry below is
# one (shape, seeded case) pair from the exploration case
# list (_stub_cases[:8]) chosen by a greedy set cover over
# the gate's uncovered set (boot-hs/seed_sweep.py +
# chosen_pairs.json); the "seed" key is honoured by
# semantic_check_nonleaf (default 12345, as before).
DIRECTED_CASES[0x08006BA8] += [
    {'label': 'directed: hs F100h sb case5 seed', 'regs': [1, 1047877311, 7, 37, 3969409148, 805309942, 805309567, 805312552, 805312580, 805314280, 805314224, 17, 3], 'seed': 457301935, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648), (67146672, 4, 134236735)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0, 134237618: 0}}},
    {'label': 'directed: hs A8 5dc6->0 len0/len1000 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 2), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 0), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hs A7 small +0 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 32768), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hs C1t case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 134283265)]},
    {'label': 'directed: hs BIG mode2 tbl case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 143736832), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 8392704), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hs E all-len0 N=1 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 0), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134241734: 0}}},
    {'label': 'directed: hs F100g 40a4->0 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0}}},
    {'label': 'directed: hs C0 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 0)]},
    {'label': 'directed: hs A3 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134316032), (67196724, 4, 4096), (67196728, 4, 134316032), (67196732, 4, 134299648), (67196736, 4, 4096), (67196740, 4, 134299648), (67196744, 4, 134307840), (67196748, 4, 4096), (67196752, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hs A5 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 1), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hs A6 4a3e->0 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134236734: 0}}},
    {'label': 'directed: hs A12 overlap case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 2), (67196704, 1, 0), (67196720, 4, 134299648), (67196724, 4, 32768), (67196728, 4, 134299648), (67196732, 4, 134307840), (67196736, 4, 4096), (67196740, 4, 134307840)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hs A13 sort2 swap case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 3), (67196704, 1, 0), (67196720, 4, 134316032), (67196724, 4, 4096), (67196728, 4, 134299648), (67196732, 4, 134299648), (67196736, 4, 4096), (67196740, 4, 134307840), (67196744, 4, 134307840), (67196748, 4, 4096), (67196752, 4, 134316032)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1}}},
    {'label': 'directed: hs e12 byte446 case0 seed', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67195974, 1, 1)], 'plan': {'by_target': {134264908: 0}}},
# Task HS: session-cluster arms. The record index is the
# low halfword of the matched name pointer (strh/ldrsh pun
# at 0x08006fd0), so the record for the (regs, seed) pair
# below sits at 0x040070f4 + 0x48*28293; the magic bytes
# at [r4+0x19f..0x1a1] are planted directly (the entry
# pokes land first, so they survive the page zeroing).
    {'label': 'directed: hs session magic60 (record idx 28293, third!=5)', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (69174876, 1, 1), (69174877, 1, 0), (69174878, 1, 66), (69174879, 1, 0), (69174880, 1, 0), (67195295, 1, 239), (67195296, 1, 96), (67195297, 1, 23)]},
    {'label': 'directed: hs session magic80', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (69174876, 1, 1), (69174877, 1, 0), (69174878, 1, 66), (69174879, 1, 0), (69174880, 1, 0), (67195295, 1, 239), (67195296, 1, 128), (67195297, 1, 23)]},
    {'label': 'directed: hs session magic third=1 (r3==1 arm)', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (69174876, 1, 1), (69174877, 1, 3), (69174878, 1, 1), (69174879, 1, 97), (69174880, 1, 98), (69174881, 1, 99), (69174882, 1, 0), (67195295, 1, 239), (67195296, 1, 96), (67195297, 1, 23)]},
    {'label': 'directed: hs session hdr-byte via a40c write ([sp+0xb0]=1)', 'regs': [157, 142, 147, 108, 93, 208, 33, 76, 94, 69, 119, 10, 167], 'seed': 267507991, 'pokes': [(67133321, 1, 3), (67133322, 1, 48), (67133323, 1, 49), (67133324, 1, 50), (67195236, 1, 1), (67195116, 4, 805314560), (805314748, 2, 512), (805314750, 2, 0), (67195112, 4, 805314816), (805314856, 4, 0)], 'plan': {'writes': {(134259724, 0): [(2, 0, 1, 1)]}}},
    {'label': 'directed: hs F100h sb, [sb] call occ2 -> 0 (7d10 arm)', 'regs': [98, 169, 41, 92, 121, 246, 173, 38, 68, 202, 97, 245, 215], 'seed': 524435064, 'pokes': [(67196700, 4, 134299648), (67196708, 4, 134365184), (67196712, 4, 134299648), (67196716, 4, 1), (67196704, 1, 2), (67196720, 4, 134299648), (67196724, 4, 4096), (67196728, 4, 134299648), (67146672, 4, 134236735)], 'plan': {'writes': {(134236828, 0): [(1, 0, 2, 256)], (134236352, 0): [(0, 0, 1, 0), (1, 0, 4, 134299648), (2, 0, 4, 1048576)], (134234372, 0): [(1, 0, 1, 17), (1, 1, 1, 0), (1, 2, 1, 10), (1, 3, 1, 0)], (134234372, 1): [(1, 1, 1, 1), (1, 2, 4, 4096), (1, 6, 4, 65536)]}, 'by_key': {(134236352, 0): 0, (134234372, 0): 0, (134234372, 1): 0, (134234372, 2): 0, (134236734, 2): 0}, 'by_target': {134238184: 0, 134253384: 0, 134240644: 1, 134234276: 0, 134237618: 0}}},
]

# Task HO directed cases, round 4 (split pieces).
# 0x0800b16c pieces: the object at r0 must satisfy the magic
# pair word[obj] == ~word[obj+0x14] or the original hangs in
# its assert loop; piece 1 also dereferences word[obj+0xb0].
for _e in (0x0800B358,):
    DIRECTED_CASES[_e] = [
        {"label": "directed: valid magic object", "regs": [_S + 0x100],
         "pokes": [(_S + 0x100, 4, 0x12345678),
                   (_S + 0x114, 4, 0xEDCBA987),
                   (_S + 0x1B0, 4, _S + 0x400)]},
        {"label": "directed: valid magic object zero", "regs": [_S + 0x100],
         "pokes": [(_S + 0x100, 4, 0), (_S + 0x114, 4, 0xFFFFFFFF),
                   (_S + 0x1B0, 4, _S + 0x400)]},
    ]


# Task HV2: 0x0800b1ac field-varied family (scan in
# boot-hv/scanb1ac.py over arg1's top nibble, 0x08003fc4's
# return, [obj+0xba] and the globals byte at 0x04015684).
# The g684=1 case never returns on either side (the flag
# byte is cleared by the real 0x0800b7b8, stubbed here) and
# contributes its blocks through the hit set; the bad-magic
# case covers the entry assert hang block the same way.
def _b1ac_case(label, arg1, fc4, ba, g684, aff8_busy_occ=()):
    bk = {(0x08003FC4, 0): fc4, (0x08003FC4, 1): fc4}
    for i in range(8):
        bk[(0x0800AFF8, i)] = 0xFFFFFF87 if i in aff8_busy_occ else 0
    return {"label": label, "regs": [_S + 0x100, arg1, 0, 0],
            "pokes": [(_S + 0x100, 4, 0x12345678),
                      (_S + 0x114, 4, 0xEDCBA987),
                      (_S + 0x1B0, 4, _S + 0x400),
                      (_S + 0x100 + 0xBA, 2, ba),
                      (0x04015000 + 0x684, 1, g684)],
            "plan": {"by_key": bk}}


DIRECTED_CASES[0x0800B1AC] = [
    _b1ac_case("directed HV2: class 0, fc4 0x1000", 0, 0x1000, 0, 0),
    _b1ac_case("directed HV2: class 1, fc4 0x1000", 0x10000000, 0x1000, 0, 0),
    _b1ac_case("directed HV2: class 2, fc4 0x1000", 0x20000000, 0x1000, 0, 0),
    _b1ac_case("directed HV2: class 4, fc4 0x1000", 0x40000000, 0x1000, 0, 0),
    _b1ac_case("directed HV2: class 0, fc4 0x400", 0, 0x400, 0, 0),
    _b1ac_case("directed HV2: aff8 busy at occ2 (b326 loop)",
               0, 0x1000, 0, 0, aff8_busy_occ=(2,)),
    _b1ac_case("directed HV2: g684 set (b7b8 loop, hit-set only)",
               0, 0x1000, 0, 1),
    {"label": "directed HV2: bad magic (assert hang, hit-set only)",
     "regs": [_S + 0x100],
     "pokes": [(_S + 0x100, 4, 0x12345678), (_S + 0x114, 4, 0),
               (_S + 0x1B0, 4, _S + 0x400)]},
]


# Task HV2: 0x0800b16c field-varied family. The body reads
# the byte at [[obj+0xb0]+0x18] (passed to 0x0800a3d0) and
# loops on 0x0800aff8 until it returns != -0x79.
def _b16c_case(label, x, byte, aff8_rets):
    return {"label": label, "regs": [_S + 0x100],
            "pokes": [(_S + 0x100, 4, x),
                      (_S + 0x114, 4, (~x) & 0xFFFFFFFF),
                      (_S + 0x1B0, 4, _S + 0x400),
                      (_S + 0x400 + 0x18, 1, byte)],
            "plan": {"by_key": {(0x0800AFF8, i): v
                                for i, v in enumerate(aff8_rets)}}}


DIRECTED_CASES[0x0800B16C] = [
    _b16c_case("directed HV2: byte 0x11, aff8 done", 0x12345678, 0x11, [0]),
    _b16c_case("directed HV2: byte 0x33, aff8 busy once", 0x12345678,
               0x33, [0xFFFFFF87, 0]),
    _b16c_case("directed HV2: byte 0x77, aff8 busy twice", 0x12345678,
               0x77, [0xFFFFFF87, 0xFFFFFF87, 3]),
    _b16c_case("directed HV2: byte 0x00, aff8 other", 0x12345678, 0x00, [1]),
    _b16c_case("directed HV2: byte 0xff, aff8 busy x3", 0x12345678,
               0xFF, [0xFFFFFF87, 0xFFFFFF87, 0xFFFFFF87, 0]),
    _b16c_case("directed HV2: byte 0x42, aff8 7", 0x12345678, 0x42, [7]),
    _b16c_case("directed HV2: zero magic, byte 0x99", 0, 0x99, [0]),
]
# 0x08006692 piece entries (__addsf3 family): float specials.
for _e in (0x08006694, 0x0800669C, 0x080066A0):
    DIRECTED_CASES[_e] = [
        {"label": f"directed: sf {a:#010x} {b:#010x}", "regs": [a, b]}
        for a in _SF_SPECIALS
        for b in (0x00000000, 0x3F800000, 0x7F800000, 0x7FC00000, a)]
# extreme exponent disparity for the addsf3 normalisation loop
for _e in (0x08006694, 0x0800669C):
    DIRECTED_CASES[_e] += [
        {"label": f"directed: sf wide {a:#010x} {b:#010x}", "regs": [a, b]}
        for a, b in ((0x7F7FFFFF, 0x00000001), (0x00000001, 0x7F7FFFFF),
                     (0x7F7FFFFF, 0x00800000), (0xFF7FFFFF, 0x00000001),
                     (0x7F7FFFFF, 0x007FFFFF), (0x00800000, 0x7F7FFFFF),
                     (0xBFC00000, 0x3FA00000), (0x3FC00000, 0xBFA00000),
                     (0x3FC00000, 0x3FA00000), (0xBFC00000, 0xBFA00000),
                     (0xFF7FFFFF, 0x7F000000), (0x7F7FFFFF, 0xFF000000),
                     (0x7F7FFFFF, 0x7F000000),
                     (0xFF7FFFFF, 0x7F7FFFFF), (0x7F7FFFFF, 0xFF7FFFFF),
                     (0x7F7FFFFE, 0x7F7FFFFF), (0xFF7FFFFE, 0x7F7FFFFF),
                     (0x7F7FFFFF, 0xFF7FFFFE), (0x7EFFFFFE, 0x7EFFFFFF),
                     (0xFEFFFFFE, 0x7EFFFFFF), (0x7EFFFFFF, 0xFEFFFFFE))]

# Task HO directed cases, round 3 (singles coverage arms).
# 0x0800406c: byte[0x0401519e] == 1 arm.
DIRECTED_CASES[0x0800406C] = [
    {"label": "directed: flag byte 1", "regs": [_S + 0x100],
     "pokes": [(0x0401519E, 1, 1)]},
]
# 0x08005118: word[0x040154bc] == 0 makes the delta <= 7 arm.
DIRECTED_CASES[0x08005118] = [
    {"label": "directed: stored word 0", "regs": [_S + 0x100],
     "pokes": [(0x040154BC, 4, 0)]},
]
# 0x08005954 / 0x08005d64 / 0x08005d96: steer the query callee
# to 0xfc and the worker callee to 0.
for _e in (0x08005954, 0x08005D64, 0x08005D96):
    DIRECTED_CASES[_e] = [
        {"label": "directed: steer 5564->0xfc, 5780->0",
         "regs": [_S + 0x100],
         "plan": {"by_target": {0x08005564: 0xFC, 0x08005780: 0}}},
    ]
# 0x080087e0: field word at +0xc8 zero (with r2 > 0x3f) and
# small-sum arm.
DIRECTED_CASES[0x080087E0] = [
    {"label": "directed: field 0, r2 0x40", "regs": [_S + 0x100, 0, 0x40, 0],
     "pokes": [(_S + 0x1C8, 4, 0)]},
    {"label": "directed: field 5, r2 0x10", "regs": [_S + 0x100, 0, 0x10, 0],
     "pokes": [(_S + 0x1C8, 4, 5)]},
]
# 0x080086b4: mode 1 with byte[0x04021a70] == 1; mode 2 with
# field word at +0xc8 small.
DIRECTED_CASES[0x080086B4] = [
    {"label": "directed: mode 1 flag set", "regs": [_S + 0x100, 1],
     "pokes": [(0x04021A70, 1, 1)]},
    {"label": "directed: mode 2 field small", "regs": [_S + 0x100, 2],
     "pokes": [(_S + 0x1C8, 4, 0x20)]},
]
# 0x08004fe8: three retry/count arms via callee steering.
DIRECTED_CASES[0x08004FE8] = [
    {"label": "directed: first loop retry", "regs": [1, 0, 1],
     "plan": {"by_key": {(0x0800406C, 0): 0xFFFFFF9C}}},
    {"label": "directed: third loop retry", "regs": [1, 0, 0x40],
     "plan": {"by_key": {(0x0800406C, 1): 0xFFFFFF9C},
              "by_target": {0x08004104: 0}}},
    {"label": "directed: big count", "regs": [1, 0, 0x100],
     "plan": {"by_target": {0x08008658: 0x200, 0x08004104: 0}}},
    # Task HV: the 0x0800508c delay arm of the second loop. The
    # outer chunk loop (0x080050e0..0x0800510a) decrements r5 by
    # r4 per pass and re-enters at 0x0800505e; only when r5
    # drains to 0 does control fall into the second loop at
    # 0x08005060, whose poll call (0x0800406c occurrence 2 in
    # this run: loop1 = 0, chunk-loop poll = 1) must return
    # -0x64 for the beq at 0x08005068 to take the delay arm.
    {"label": "directed HV: drained count, second-loop retry",
     "regs": [1, 0, 0x80],
     "plan": {"by_key": {(0x0800406C, 2): 0xFFFFFF9C},
              "by_target": {0x08008880: 0}}},
]
# 0x08004db2: planted argument structs + callee steering.
_Db = _S + 0x100
_Dc = _S + 0x400
_Da = _S + 0x700
DIRECTED_CASES[0x08004DB2] = [
    {"label": "directed: structs main path", "regs": [_Da, _Db, _Dc],
     "pokes": [(_Dc + 4, 4, 0x10), (_Db + 4, 4, 0x20), (_Da + 4, 4, 0x30)]},
    {"label": "directed: structs poll path", "regs": [_Da, _Db, _Dc],
     "pokes": [(_Dc + 4, 4, 0x10), (_Db + 4, 4, 0x20), (_Da + 4, 4, 0x30),
               (0x04015000, 4, 0)],
     "plan": {"by_target": {0x08008564: 0}}},
    {"label": "directed: low bits set", "regs": [_Da, _Db, _Dc],
     "pokes": [(_Dc + 4, 4, 0x10), (_Db + 4, 4, 0x21), (_Da + 4, 4, 0x30)]},
    {"label": "directed: range inverted", "regs": [_Da, _Db, _Dc],
     "pokes": [(_Dc + 4, 4, 0x10), (_Db + 4, 4, 0x20), (_Da + 4, 4, 0x10)]},
    {"label": "directed: worker fails", "regs": [_Da, _Db, _Dc],
     "pokes": [(_Dc + 4, 4, 0x10), (_Db + 4, 4, 0x20), (_Da + 4, 4, 0x30)],
     "plan": {"by_target": {0x08008564: 0xFFFFFFFF}}},
]
# 0x0800b910: record-table classification bytes at 0x04006f00,
# key halfword at 0x04006f0a.
DIRECTED_CASES[0x0800B910] = [
    {"label": "directed: class 0x12", "regs": [_S + 0x100],
     "pokes": [(0x04006F0A, 2, 0x50), (0x04006F00, 1, 0x12)]},
    {"label": "directed: class 0x1a", "regs": [_S + 0x100],
     "pokes": [(0x04006F0A, 2, 0x50), (0x04006F00, 1, 0x1A)]},
    {"label": "directed: class 0x2a", "regs": [_S + 0x100],
     "pokes": [(0x04006F0A, 2, 0x50), (0x04006F00, 1, 0x2A)]},
    {"label": "directed: class 0x15", "regs": [_S + 0x100],
     "pokes": [(0x04006F0A, 2, 0x50), (0x04006F00, 1, 0x15)]},
    {"label": "directed: key 0xd3 class 0x12", "regs": [_S + 0x100],
     "pokes": [(0x04006F0A, 2, 0xD3), (0x04006F00, 1, 0x12),
               (0x04015451, 1, 2)]},
]

# Task HO directed cases, round 2 (family coverage arms).
# 0x08004a3e: r0 == 0x08000000 takes the adjust arm at 0x4a60;
# the table walk needs a planted record in the struct at
# 0x04015000 (word[+0x44c] != 0, byte != 0xff, record fields
# [.+5] <= query, [.+0xd] reaching the query end).
DIRECTED_CASES[0x08004A3E] = [
    {"label": "directed: r0 0x08000000 adjust arm", "regs": [0x08000000, 0]},
    {"label": "directed: table walk match", "regs": [0x1000, 0],
     "pokes": [(0x0401544C, 4, 0x04015000), (0x04015000, 1, 1),
               (0x04015005, 4, 0x800), (0x0401500D, 4, 0x1000)]},
]
# 0x080084b4: the r2 == 0x18 arm.
DIRECTED_CASES[0x080084B4] = [
    {"label": "directed: size 0x18", "regs": [_S + 0x100, _S + 0x1000, 0x18]},
]
# 0x08008564: byte[0x04021d67] == 1 arm; stack-arg byte at
# entry sp+4 (0x20008004) == 0 / == 1 arms.
# Task HV2: the dispatch byte is a caller stack argument
# (entry [sp+4], read at [sp+0x64] after the prologue); the
# candidate render reads it from _frame + 1028, which the
# compiled candidate (push 28, sub sp 0x804) places at
# entry_sp - 0x41c. Dual-slot pokes (the 0x08008a28
# pattern) steer both sides: byte at {0x20008004 orig,
# 0x20007be4 cand}, the [sp+0x60] stack word at
# {0x20008000, 0x20007be0}. The gate byte at 0x04021d67
# (base 0x04021d34 + 0x33) is real memory, one poke.
def _8564_case(label, argb, flag, argw=0):
    return {"label": label,
            "regs": [_S + 0x100, _S + 0x200, _S + 0x300, _S + 0x400],
            "pokes": [(0x04021D67, 1, flag),
                      (0x20008004, 1, argb), (0x20007BE4, 1, argb),
                      (0x20008000, 4, argw), (0x20007BE0, 4, argw)]}


DIRECTED_CASES[0x08008564] = [
    _8564_case("directed HV2: stack arg 0", 0, 0),
    _8564_case("directed HV2: stack arg 0, flag 1", 0, 1,
               argw=0xA5A5A5A5),
    _8564_case("directed HV2: stack arg 1", 1, 0),
    _8564_case("directed HV2: stack arg 1, flag 1", 1, 1,
               argw=0xA5A5A5A5),
    _8564_case("directed HV2: stack arg 2 (reject)", 2, 0),
]
# 0x0800ac70: r0 == 5 with word[0xa2040100] bit0 set.
DIRECTED_CASES[0x0800AC70] = [
    {"label": "directed: mode 5, gate bit set", "regs": [5],
     "pokes": [(0xA2040100, 4, 1)]},
]
# 0x0800b6bc: index/op arms (0xd0/0, 0xa0, op 1, op 2 table
# match at 0x04005fd0, op 2 table scan to the 0xd7 terminator).
DIRECTED_CASES[0x0800B6BC] = [
    {"label": "directed: idx 0xd0 op 0", "regs": [0xD0, 0]},
    {"label": "directed: idx 0xa0 op 0", "regs": [0xA0, 0]},
    {"label": "directed: idx 0xd0 op 1", "regs": [0xD0, 1]},
    {"label": "directed: idx 0xd0 op 2 match", "regs": [0xD0, 2],
     "pokes": [(0x04005FD0, 2, 0xD0)]},
    {"label": "directed: idx 0xd0 op 2 scan", "regs": [0xD0, 2],
     "pokes": [(0x04005FD0, 2, 0x55), (0x04005FD2, 2, 0xD7)]},
]
# 0x0800b84c / 0x0800ba4c: r0 in [0xd2, 0xd6] arm; search-table
# match (halfword at 0x04006f0a == key).
DIRECTED_CASES[0x0800B84C] = [
    {"label": "directed: r0 0xd3", "regs": [0xD3]},
    {"label": "directed: table match 0x50", "regs": [0x50],
     "pokes": [(0x04006F0A, 2, 0x50)]},
]
DIRECTED_CASES[0x0800BA4C] = [
    {"label": "directed: r0 0xd3", "regs": [0xD3]},
    {"label": "directed: table match 0x50", "regs": [0x50],
     "pokes": [(0x04006F0A, 2, 0x50)]},
]
# 0x0800b8c0: gate word at 0xa2030b30 bit22 set enters the
# 0x0800b84c body with r0 == 0x36; plant its table match.
DIRECTED_CASES[0x0800B8C0] = [
    {"label": "directed: gate set, table match 0x36", "regs": [_S + 0x100],
     "pokes": [(0xA2030B30, 4, 0x400000), (0x04006F0A, 2, 0x36)]},
]

for _e in (0x0800616C, 0x0800617C):
    DIRECTED_CASES[_e] = [
        {"label": f"directed: i64 {lo:#x} {hi:#x}", "regs": [lo, hi]}
        for lo, hi in ((0, 0), (1, 0), (0xFFFFFFFF, 0), (0, 1),
                       (0xFFFFFFFF, 0xFFFFFFFF), (0, 0x80000000),
                       (1, 0x80000000), (0x89ABCDEF, 0x01234567),
                       (0xFFFFFFFF, 0x7FFFFFFF), (0x80000000, 0))]


# Task HU directed cases: 0x0800BB28's descriptor family
# (reconstructed from the code; CN's family was recorded only in
# its results notes and never committed). The entry gates on a
# per-(op, pin) descriptor table at 0x04006F00, stride 14: the
# byte at [base + 14*op + pin] is a class byte (>>6: 0 = return
# -2, 1/3 = proceed, 2 = the b . hang at 0x0800bb42, whose block
# is covered by the hanging run's pre-hang hits); the byte at
# [base + 14*op + 8] == 0 selects the 0x0800a644 call chain; the
# byte at [base + 14*op + 0xc] == 1 with the halfword at +0xa in
# [0xD2, 0xD6] selects the byte-clear arm at 0x0800bb7e. Per op:
# a full-path case (pin 1, config registers zeroed so no field
# equals the pin) and an early-exit case (pin 0, fields 0).
_BB28_DESC = 0x04006F00
_BB28_CFG0 = [(0xA2020230, 4, 0), (0xA2020234, 4, 0),
              (0xA2020238, 4, 0)]


def _bb28_case(op, pin, cls, b8, bc, extra=()):
    pokes = [(_BB28_DESC + 14 * op + pin, 1, cls),
             (_BB28_DESC + 14 * op + 8, 1, b8),
             (_BB28_DESC + 14 * op + 0xC, 1, bc)]
    pokes += list(extra) + list(_BB28_CFG0)
    return {"label": f"directed HU: op {op} pin {pin} cls {cls:#x}",
            "regs": [op, pin, 0, 0], "pokes": pokes}


DIRECTED_CASES[0x0800BB28] = (
    [_bb28_case(op, 1, 0x40, 1, 0) for op in range(22)] +
    [_bb28_case(op, 0, 0x40, 1, 0) for op in range(22)] +
    [_bb28_case(0, 1, 0x40, 0, 0),          # the a644 call chain
     _bb28_case(0, 1, 0x40, 1, 1,           # the bb7e byte-clear arm
                extra=[(_BB28_DESC + 0xA, 2, 0xD2)]),
     _bb28_case(0, 0, 0x00, 1, 0),          # class 0: return -2
     _bb28_case(0, 0, 0x80, 1, 0),          # class 2: the b . hang
     _bb28_case(25, 1, 0x40, 1, 0),         # op 22..30 store arm
     _bb28_case(40, 1, 0x40, 1, 0)])        # op > 30: fall through


# Task HV directed cases: the 0x08008a28 preset entry of the
# 0x08008a2a shared body. The body gates on caller stack-arg
# slots (body [sp+0x34] word -> r6 compared against 0x80/0xc0/
# 0x100; [sp+0x38] byte -> r4, ==6 and ==2 arms after & 0xfb;
# [sp+0x3c] byte -> r5 zero/nonzero arms; [sp+0x40] byte == 1
# selects the register-copy arm). The original reads them from
# the real stack at entry_sp + (B - 24); the SIM candidate reads
# its _frame model at entry_sp - 0x818 + (B + 1000) (gcc13 -Os
# prologue: push 20 + subw 2052; _frame at [sp + B + 1000] in
# the compiled candidate — the same dual-slot situation as
# 0x080068e0's ENTRY_POKES). Each case therefore pokes BOTH
# slots with the same value; each side reads only its own, and
# the pokes themselves are identical in both runs. If a future
# build moves the candidate's frame base, this entry's gate
# fails loudly as a coverage loss, not silently.
_ES = STUB_STACK + 0x8000  # entry SP in every stubbed run


def _8a28_case(label, r6=None, r4=None, r5=None, b40=None,
               copy_a=(), copy_b=()):
    pokes = []
    def both(body_off, size, value):
        pokes.append((_ES - 24 + body_off, size, value))
        pokes.append((_ES - 0x818 + body_off + 1000, size, value))
    if r6 is not None:
        both(0x34, 4, r6)
    if r4 is not None:
        both(0x38, 1, r4)
    if r5 is not None:
        both(0x3C, 1, r5)
    if b40 is not None:
        both(0x40, 1, b40)
    for i, off in enumerate((0x44, 0x48, 0x4C, 0x50)):
        if i < len(copy_a):
            both(off, 4, copy_a[i])
    for i, off in enumerate((0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C,
                             0x30)):
        if i < len(copy_b):
            both(off, 4, copy_b[i])
    return {"label": f"directed HV: {label}",
            "regs": [0, 0, 0, 0x11223344], "pokes": pokes}


DIRECTED_CASES[0x08008A28] = [
    _8a28_case("r6 == 0x80", r6=0x80),
    _8a28_case("r6 == 0xc0", r6=0xC0),
    _8a28_case("r6 == 0x100", r6=0x100),
    _8a28_case("r5 == 0", r5=0),
    _8a28_case("byte40 == 1, r5 == 0", r5=0, b40=1,
               copy_a=(0xA5000000, 0xA5000004, 0xA5000008,
                       0xA500000C)),
    _8a28_case("byte40 == 1, r5 != 0", r5=7, b40=1,
               copy_a=(0xA5000000, 0xA5000004, 0xA5000008,
                       0xA500000C)),
    _8a28_case("r4 == 6", r4=6,
               copy_b=(0xB0000000, 0xB0000004, 0xB0000008,
                       0xB000000C, 0xB0000010, 0xB0000014,
                       0xB0000018)),
    _8a28_case("r4 == 2", r4=2,
               copy_b=(0xB0000000, 0xB0000004, 0xB0000008,
                       0xB000000C, 0xB0000010, 0xB0000014,
                       0xB0000018)),
]


# Task HV directed cases: 0x080053bc. Gates, from the code:
# the config byte at 0x0428FCDC == 2 selects the two report
# arms (0x80053d4, 0x8005434); the state struct at 0x04015000
# supplies the limit word [+0xE4], the flag byte [+0x164], and
# the table pointers [+0xE8]/[+0xEC]. The 0x80053f6 hang arm is
# entered only when the 0x08004ce0 callee writes a nonzero byte
# through its arg2 pointer to the caller's out-byte at
# [sp+0x1d] — a callee-write steering case (the original hangs
# and is skipped; its hits still count). The 0x8005512/5518
# odd-pointer arm needs the entry loop with sb == 2 (mod 4),
# the table entry word W == 2 and sl (arg r1) odd.
_53 = 0x04015000
DIRECTED_CASES[0x080053BC] = [
    {"label": "directed HV: config byte 2, count drained",
     "regs": [0x10, 0, 0],
     "pokes": [(0x0428FCDC, 1, 2), (_53 + 0xE4, 4, 0x1000),
               (_53 + 0x164, 1, 1)]},
    {"label": "directed HV: flag byte 0 (init + error -14)",
     "regs": [0x10, 0, 0],
     "pokes": [(_53 + 0xE4, 4, 0x1000), (_53 + 0x164, 1, 0)]},
    {"label": "directed HV: callee writes out-byte (hang arm)",
     "regs": [0x10, 0, 0],
     "plan": {"writes": {(0x08004CE0, 0): [(2, 0, 1, 0xAB)]}}},
    {"label": "directed HV: odd sl copy arm",
     "regs": [0, 0x30000401, 2],
     "pokes": [(_53 + 0xE4, 4, 0x1000), (_53 + 0x164, 1, 1),
               (_53 + 0xEC, 4, 0x30000100), (_53 + 0xE8, 4, 0x30000300),
               (0x30000104, 4, 2), (0x30000114, 4, 0x30000200),
               (0x30000200, 4, 2), (0x30000204, 4, 0xFFFFFFFF),
               (0x30000308, 4, 0x08003175), (0x30000310, 4, 0x08003175)]},
]


# Task HV directed cases: 0x08005780. The session path (flags
# bit31 set, bit30/bit3 clear) reaches the name-read arm at
# 0x8005806 only when (4a9c's return | byte[sp+0x43]) & 0xff ==
# 0: steer the read to 0 and poke the byte 0 at BOTH the
# original's stack slot (entry_sp-45) and the candidate's
# _frame slot (entry_sp-0x830+979; the candidate zeroes that
# byte itself, the poke keeps the original in step — the byte
# is inside the stubbed memset's range, so 0 is also its real
# post-memset value). The 0x2f arm at 0x800586a needs the
# stubbed 0x08004a9c to have written "/"+len into the caller's
# buffer — callee-write steering through arg1. Block
# 0x80058aa is not covered by any case: it is proven
# unreachable (byte[sp+8] is stored 0 at 0x0800588c and no
# in-body instruction or call argument writes that slot
# before the read at 0x080058a0).
DIRECTED_CASES[0x08005780] = [
    {"label": "directed HV: session path, count 5",
     "regs": [0x00000001, 0, 0, 0],
     "pokes": [(0x20007FD3, 1, 0), (0x20007BA3, 1, 0)],
     "plan": {"by_key": {(0x08004A9C, 0): 0, (0x08005E48, 0): 5,
                         (0x080032D4, 0): 0xFFFFFFFF,
                         (0x08004930, 0): 0, (0x08005658, 0): 0}}},
    {"label": "directed HV: slash arm, sl=1 (bl 5954)",
     "regs": [0x00000009, 0, 0, 0],
     "plan": {"writes": {(0x08004A9C, 0): [(1, 0, 1, 0x2F),
                                           (1, 1, 1, 0x01)]},
              "by_key": {(0x08004A9C, 0): 0, (0x08004930, 0): 0,
                         (0x08005658, 0): 0}}},
    {"label": "directed HV: slash arm, dispatch error (r4=0xff)",
     "regs": [0x00000009, 0, 0, 0],
     "plan": {"writes": {(0x08004A9C, 0): [(1, 0, 1, 0x2F),
                                           (1, 1, 1, 0x01)]},
              "by_key": {(0x08004A9C, 0): 0, (0x08004930, 0): 0,
                         (0x08005658, 0): 7}}},
]


# Task HV directed cases: 0x08005658 (sibling of 0x080053bc
# over the same state struct at 0x04015000). The mode-2 arm
# (arg r1 == 2) was never exercised by seeds. The scan loop at
# 0x80056fa walks words at sb = (r0 | bit 27) until one is not
# 0xFFFFFFFF: with r0 = 0x10000 the erased-flash FF run gives
# the 0x8005710 step and the loop exits via 0x8005714 with
# r4 == 0 (uxth r0 == 0 on the mode-2 arm) into the init
# subtree at 0x8005718, whose arms are then selected by the
# struct's flag byte [+0x164], limit [+0xF0] and the function
# pointer at [[+0xE8]+0xC]. The 0x80056a0 hang arm is the
# mode-0 0x08004ce0 out-byte at [sp+7], steered as in 53bc.
_56 = 0x04015000
_56_setup = [(_56 + 0xE4, 4, 0x7FFFFFFF), (_56 + 0xEC, 4, 0x10),
             (_56 + 0xE8, 4, 0x30000300), (0x3000030C, 4, 0x08003175)]
DIRECTED_CASES[0x08005658] = [
    {"label": "directed HV: mode 2, FF scan into init subtree",
     "regs": [0x10000, 2, 0],
     "pokes": _56_setup + [(_56 + 0x164, 1, 1), (_56 + 0xF0, 4, 0x1000)]},
    {"label": "directed HV: mode 2, init subtree limit arm (ret 2)",
     "regs": [0x10000, 2, 0],
     "pokes": _56_setup + [(_56 + 0x164, 1, 1), (_56 + 0xF0, 4, 0)]},
    {"label": "directed HV: mode 2, flag byte 0 (ret -15)",
     "regs": [0x10000, 2, 0],
     "pokes": _56_setup + [(_56 + 0x164, 1, 0), (_56 + 0xF0, 4, 0x1000)]},
    {"label": "directed HV: mode 2, table call returns 0",
     "regs": [0x10000, 2, 0],
     "pokes": _56_setup + [(_56 + 0x164, 1, 1), (_56 + 0xF0, 4, 0x1000)],
     "plan": {"by_target": {0x08003174: 0}}},
    {"label": "directed HV: mode 2 plain (r4 = ~2 exit)",
     "regs": [0x10, 2, 0],
     "pokes": [(_56 + 0xE4, 4, 0x7FFFFFFF), (_56 + 0xEC, 4, 0x10)]},
    {"label": "directed HV: mode 0 hang arm (callee writes out-byte)",
     "regs": [0x10, 0, 0],
     "pokes": [(_56 + 0xE4, 4, 0x1000)],
     "plan": {"writes": {(0x08004CE0, 0): [(2, 0, 1, 0xAB)]}}},
]


# Task HV directed cases: 0x08005564. A descriptor lookup
# (0x08003230) returns a record {word base, halfword count,
# byte flag at +6} in scratch; the arms are selected by the
# record fields and the stubbed readers' returns. The scan
# loop at 0x800562a walks a stack buffer the stubbed
# 0x08004104 would fill — callee-write steering plants 0xFF
# bytes through its arg1 for the all-FF arm.
_55_obj = [(0x30000100, 4, 0x1000), (0x30000104, 2, 3),
           (0x30000106, 1, 0)]
DIRECTED_CASES[0x08005564] = [
    {"label": "directed HV: lookup hit, count>0, flag 0, apply ok",
     "regs": [0x30000400, 0x30000500, 8],
     "pokes": _55_obj,
     "plan": {"by_key": {(0x08004A9C, 0): 0, (0x08008B00, 0): 1,
                         (0x08003230, 0): 0x30000100,
                         (0x08004A00, 0): 0, (0x080053BC, 0): 0}}},
    {"label": "directed HV: count 0, flag 1 (scan via pattern byte)",
     "regs": [0x30000400, 0x30000500, 8],
     "pokes": [(0x30000100, 4, 0x1000), (0x30000104, 2, 0),
               (0x30000106, 1, 1)],
     "plan": {"by_key": {(0x08004A9C, 0): 0, (0x08008B00, 0): 1,
                         (0x08003230, 0): 0x30000100,
                         (0x08004A00, 0): 0}}},
    {"label": "directed HV: lookup miss (ret 0x12)",
     "regs": [0x30000400, 0x30000500, 8],
     "plan": {"by_key": {(0x08004A9C, 0): 0, (0x08008B00, 0): 1,
                         (0x08003230, 0): 0}}},
    {"label": "directed HV: flag 0, apply fails, fill all-FF scan",
     "regs": [0x30000400, 0x30000500, 4],
     "pokes": _55_obj,
     "plan": {"by_key": {(0x08004A9C, 0): 0, (0x08008B00, 0): 1,
                         (0x08003230, 0): 0x30000100,
                         (0x08004A00, 0): 0, (0x080053BC, 0): 3},
              "writes": {(0x08004104, 0): [(1, i, 1, 0xFF)
                                           for i in range(4)]}}},
]


# Task HV directed cases: 0x08003720. Four blocks fell to
# seed variants of the standard seeded cases (the HS per-case
# seed mechanism; configs found by a completing-run scan over
# seeds 777000-777019, recorded in boot-hv/scan-3720.json).
# The remaining arms sit inside an arithmetic-coder init
# whose gates are the fields of the config struct at arg r0;
# the formed cases plant a coherent struct (small symbol
# count in r1, mode sb in {2, 5}, fp = 0 for the 0x80037f4
# arm, zeroed bitstream) in scratch.
DIRECTED_CASES[0x08003720] = [
    {"label": "directed HV: seed variant 777014 (3cbc/3e8a)",
     "regs": [199, 184, 241, 5], "seed": 777014},
    {"label": "directed HV: seed variant 777014 (3e8a)",
     "regs": [1769847617, 3571583268, 805310318, 2520318001],
     "seed": 777014},
    {"label": "directed HV: seed variant 777005 (3ea8)",
     "regs": [805306834, 805307072, 1416949805, 805310320],
     "seed": 777005},
    {"label": "directed HV: seed variant 777012 (3c4e)",
     "regs": [64, 805306628, 805306632, 805306636],
     "seed": 777012},
]
_37_obj = 0x30000100
_37_pokes = [(_37_obj + 0x00, 1, 1), (_37_obj + 0x01, 1, 1),
             (_37_obj + 0x02, 1, 3), (_37_obj + 0x04, 4, 0x1000),
             (_37_obj + 0x0C, 4, 0x30000200),
             (_37_obj + 0x10, 4, 0x30000300),
             (_37_obj + 0x14, 4, 0x20), (_37_obj + 0x18, 4, 0),
             (_37_obj + 0x1C, 4, 0x30000400),
             (_37_obj + 0x20, 4, 0x800),
             (_37_obj + 0x24, 4, 0x40), (_37_obj + 0x28, 4, 0),
             (_37_obj + 0x2C, 4, 1), (_37_obj + 0x30, 4, 0x30000500),
             (_37_obj + 0x34, 4, 0x30000600),
             (_37_obj + 0x38, 4, 0x30000700),
             (_37_obj + 0x3C, 4, 0x30000800)]
_37_stream = [(0x30000400 + 4 * i, 4, 0) for i in range(16)]
_37_table = [(0x30000200 + 2 * i, 2, 0x400 + 16 * i)
             for i in range(32)]
for _mode in (2, 5):
    DIRECTED_CASES[0x08003720].append(
        {"label": f"directed HV: formed struct, mode {_mode}",
         "regs": [_37_obj, 4, 0, 0],
         "pokes": _37_pokes + [(_37_obj + 0x40, 4, _mode)]
         + _37_stream + _37_table})
# F2C ([+0x2C]) == 0 selects the entry clamp arm at 0x800373c
# and the save-back clamp at 0x8003e7a; the bitstream is left
# to the case seed (config found by scan, seed 910000).
_37_pokes_f0 = [(a, s, 0 if a == _37_obj + 0x2C else v)
                for a, s, v in _37_pokes]
DIRECTED_CASES[0x08003720].append(
    {"label": "directed HV: formed struct, F2C=0 clamp arms",
     "regs": [_37_obj, 4, 0, 0], "seed": 910000,
     "pokes": _37_pokes_f0 + [(_37_obj + 0x40, 4, 2)] + _37_table})
DIRECTED_CASES[0x08003720].append(
    {"label": "directed HV: formed struct, F2C=0 count 2 (3af6)",
     "regs": [_37_obj, 2, 0, 0], "seed": 920237,
     "pokes": _37_pokes_f0 + [(_37_obj + 0x40, 4, 2)] + _37_table})


# Task HV directed cases: 0x08004a9c. The body past the
# 0x08003230 lookup needs a planted descriptor (byte +7 == 0)
# and the two in-span-shaped sub-readers (0x0800495a /
# 0x080049b0, stubbed here) returning 0.
#
# The sub-readers' outputs — the [sp+0x20]/[sp+0x24] slots
# and the flag byte at [sp+0x1f], all passed by pointer
# (arg0 = &slot pair member, arg1 = &flag) — CANNOT be
# planted by pokes: on the candidate side those slots are
# _frame+944/+948/+943, inside the first FRAME_PAD bytes the
# SIM candidate zeroes at entry, so a poke lands before the
# run and is wiped by the run itself (HV's first cut poked
# them, at addresses also 8 bytes low, and the candidate read
# zeros while the original read the planted values — its
# descriptor-init stores diverged, HV2 diagnosis). They are
# planted instead by callee-write steering through the
# sub-readers' own pointer arguments, which lands at each
# side's own slot address by construction. (start 0x30000a00,
# end 0x30000a03) gives count 4. The chunk buffer is zeroed
# through 0x08004104's arg1.
_4a_desc = [(0x30000107, 1, 0), (0x30000200, 4, 0x30000B00),
            (0x30000206, 1, 1)]
_4a_writes = {(0x0800495A, 0): [(0, 0, 4, 0x30000A00),
                                (1, 0, 1, 0)],
              (0x080049B0, 0): [(0, 0, 4, 0x30000A03)],
              (0x08004104, 0): [(1, i, 1, 0) for i in range(32)]}
_4a_keys = {(0x08003230, 0): 0x30000100,
            (0x0800495A, 0): 0, (0x080049B0, 0): 0,
            (0x08004104, 0): 0, (0x08003230, 1): 0x30000100,
            (0x08004A00, 0): 0, (0x08004104, 1): 0}
_4a_plan = {"by_key": _4a_keys, "writes": _4a_writes}


def _4a_variant(keys=None, writes=None, pokes=None):
    plan = {"by_key": dict(_4a_keys), "writes": dict(_4a_writes)}
    if keys:
        plan["by_key"].update(keys)
    if writes:
        plan["writes"].update(writes)
    return {"pokes": list(_4a_desc if pokes is None else pokes),
            "plan": plan}


# Task HV2 directed cases: 0x080032fc (arithmetic-coder body,
# leaf). The seeded families agree everywhere but the arms
# sit behind exact struct-field relations (phase selector
# [obj+0x40], range [obj+0x20] vs the 0x1000000 renormalise
# threshold, value [obj+0x24] vs table products, the
# [obj+0x18]==0 arm, the [obj+0x28]|[obj+0x2c]==0 arm).
# Planted struct at S+0x1000, input at S+0x2000, end-pointer
# slot at S+0x3000, halfword model table at S+0x4000, byte
# tables at S+0x5000.
_32_obj = _S + 0x1000
_32_in = _S + 0x2000
_32_end = _S + 0x3000
_32_tab = _S + 0x4000
_32_btab = _S + 0x5000


def _32_case(label, ip=3, rng=0x800, val=0, sb0=0, orr=0,
             cnt=5, sub=0, tabw=0x40004000, inbyte=0xA5,
             shifts=(0, 0, 0), tabmix=None):
    pokes = [(_32_obj + 0x0C, 4, _32_tab),
             (_32_obj + 0x10, 4, _32_btab),
             (_32_obj + 0x14, 4, _32_btab),
             (_32_obj + 0x18, 4, cnt),
             (_32_obj + 0x20, 4, rng),
             (_32_obj + 0x24, 4, val),
             (_32_obj + 0x28, 4, sb0),
             (_32_obj + 0x2C, 4, orr),
             (_32_obj + 0x30, 4, sub),
             (_32_obj + 0x40, 4, ip),
             (_32_obj + 0x00, 1, shifts[0]),
             (_32_obj + 0x01, 1, shifts[1]),
             (_32_obj + 0x02, 1, shifts[2]),
             (_32_end, 4, _32_in + 0x40)]
    pokes += [(_32_tab + 4 * k, 4, tabw) for k in range(64)]
    pokes += [(_32_in + 4 * k, 4, inbyte * 0x01010101)
              for k in range(16)]
    pokes += [(_32_btab + 4 * k, 4, 0x80402010) for k in range(16)]
    for idx, hw in (tabmix or {}).items():
        pokes.append((_32_tab + 2 * idx, 2, hw))
    return {"label": label, "regs": [_32_obj, _32_in, _32_end],
            "pokes": pokes}


DIRECTED_CASES[0x080032FC] = [
    _32_case("directed HV2: ip<=6 small range, orr==0 arm"),
    _32_case("directed HV2: ip<=6 range at threshold",
             rng=0x1000000),
    _32_case("directed HV2: ip<=6 value over product",
             rng=0x12345678, val=0x7FFFFFFF, tabw=0x00010001),
    _32_case("directed HV2: cnt==0 arm ([obj+0x18]==0)",
             rng=0x800, val=0, sb0=1, orr=0, cnt=0),
    _32_case("directed HV2: ip>6 phase, small range",
             ip=7, rng=0x800, cnt=3, sub=0),
    _32_case("directed HV2: ip>6 phase, large range",
             ip=7, rng=0x12345678, val=0x1000, cnt=3, sub=1),
    _32_case("directed HV2: ip<=6 zero input bytes",
             rng=0x800, inbyte=0x00),
    _32_case("directed HV2: ip<=6 ff input bytes",
             rng=0x800, inbyte=0xFF),
    _32_case("directed HV2: ip=6 boundary, shifts",
             ip=6, rng=0xF000000, val=0x80000000,
             shifts=(3, 5, 2)),
    _32_case("directed HV2: ip>6 cnt< sub arm",
             ip=9, rng=0x800, cnt=1, sub=4),
    # Index-controlled phase chain (HV2): sb0/byte2 place the
    # first table index at halfword 3 (see the scan notes in
    # RESULTS-HV); tab[3]=0x800 makes the first product track
    # the range (remainder 0xa5 -> the 0x800347e feed arm),
    # tab[19]=0x100 keeps the 0x80035ec range small, and
    # tab[31]=0x810 makes the 0x800360e product land between
    # value and the renormalise threshold (0x8003628 arm).
    # The next two replicate, with explicit pokes, the
    # seeded struct shift bytes (168, 192, 85) under which
    # the orig-only coverage scan found these arms; with
    # zeroed shift bytes the first table index moves and
    # the phases are not reached.
    _32_case("directed HV2: phase-3532 feed arm (seeded shifts)",
             ip=7, rng=0xFFFFFF, val=0x7FFFFFFF,
             tabw=0xFFFFFFFF, sb0=1, orr=0, cnt=3, sub=0,
             shifts=(168, 192, 85)),
    _32_case("directed HV2: phase-35a4 feed arm (seeded shifts)",
             ip=3, rng=0x1000000, val=0x7FFFFFFF,
             tabw=0x40004000, sb0=1, orr=0, cnt=3, sub=0,
             shifts=(168, 192, 85)),
    _32_case("directed HV2: index-controlled phase chain",
             ip=3, rng=0x100000, val=0x100000,
             sb0=0x08000010, orr=0, cnt=3, sub=0,
             shifts=(0, 0, 31),
             tabmix={3: 0x0800, 19: 0x0100, 31: 0x0810}),
    # Second chain tuning (HV2): a small post-feed range
    # (0x80000) makes the product granularity 0x100, so
    # tab[3]=0x7f0 leaves remainder 0x1000; after the 0x800347e
    # feed the range is 0x100000, tab[19]=0x10 keeps the
    # 0x80035ec entry at 0xfe000, and tab[31]=0x60 puts the
    # 0x800360e product (0xbf8000) between the value and the
    # threshold — the 0x8003628 feed arm. Derived from traced
    # runs of the chain case above.
    _32_case("directed HV2: index-controlled chain, small range",
             ip=3, rng=0x800, val=0x7F0,
             sb0=0x08000010, orr=0, cnt=3, sub=0,
             shifts=(0, 0, 31),
             tabmix={3: 0x07F0, 19: 0x0010, 31: 0x0060}),
]


DIRECTED_CASES[0x08004A9C] = [
    {"label": "directed HV: id 2 full create path",
     "regs": [2, 0x30000600, 0x40], **_4a_variant()},
    {"label": "directed HV: id 8 (stride 0x20)",
     "regs": [8, 0x30000600, 0x40], **_4a_variant()},
    {"label": "directed HV: id 0x10 (stride 2)",
     "regs": [0x10, 0x30000600, 0x40], **_4a_variant()},
    {"label": "directed HV: id 5 (reject 0x14)",
     "regs": [5, 0x30000600, 0x40], **_4a_variant()},
    {"label": "directed HV: flag byte 1 (exit 0xfe)",
     "regs": [2, 0x30000600, 0x40],
     **_4a_variant(writes={(0x0800495A, 0): [(0, 0, 4, 0x30000A00),
                                             (1, 0, 1, 1)]})},
    {"label": "directed HV: count <= 0 (exit 0xff)",
     "regs": [2, 0x30000600, 0x40],
     **_4a_variant(writes={(0x080049B0, 0): [(0, 0, 4, 0x300009FB)]})},
    {"label": "directed HV: second lookup flag arm (0xfe)",
     "regs": [2, 0x30000600, 0x40],
     **_4a_variant(keys={(0x08003230, 1): 0x30000200})},
    {"label": "directed HV: second lookup miss (exit 0x12)",
     "regs": [2, 0x30000600, 0x40],
     **_4a_variant(keys={(0x08003230, 1): 0})},
    {"label": "directed HV: descriptor exists (byte +7)",
     "regs": [2, 0x30000600, 0x40],
     **_4a_variant(pokes=[(0x30000107, 1, 1), (0x30000200, 4, 0x30000B00),
                          (0x30000206, 1, 1)])},
    {"label": "directed HV: sub-reader fails (exit via 4c34)",
     "regs": [2, 0x30000600, 0x40],
     **_4a_variant(keys={(0x0800495A, 0): 1})},
    # The 0x8004bc8 arm: the row scan counts leading 0xFF
    # bytes in the chunk row; the branch into 4bc8 needs the
    # count to reach the row length ([sp+0x14] = stride), i.e.
    # an all-0xFF row — the chunk buffer must carry 0xFF,
    # planted through 0x08004104's arg1 like the zero fill.
    {"label": "directed HV2: ff-filled chunk row (4bc8 arm)",
     "regs": [2, 0x30000600, 0x40],
     **_4a_variant(writes={(0x08004104, 0): [(1, i, 1, 0xFF)
                                             for i in range(32)]})},
]


# Task HV2: 0x08005984 (session command handler, 724 code
# bytes + literal pool + data table inside the 868-byte census
# extent). The parser callee 0x080048c0 is steered to success
# and plants the parsed fields through its own arguments
# (arg2 = the stack parse buffer at sp+0x28, arg0 = the flag
# byte at sp+0x25); the TLV walker reads each command/length
# pair through the stubbed 0x080040a4 copy callee, planted the
# same way (arg1 = the sp+0x26 / sp+0x2c slots). Occurrence
# maps are absolute: the walker pair comes first, handler
# calls follow in execution order. Globals: [0x04015000+0x71c]
# = the stream cursor pointer (planted into scratch),
# [0x04015000+0x72c] a compared word, [0x040160f8+0x52c] the
# state byte. Family derived from orig-only coverage scans
# (scan59*.py) over the true code extent [0x08005984,
# 0x08005c5c); the descent span ends at 0x08005c58, one branch
# short, so cases exiting via the 0x8005c56 tail loop
# identically on both sides in the gate and drop out as
# non-comparable — the block is covered by the scans.
def _59_case(label, ln=4, flag=0, tlvs=(), r4a3e=0, f8=0x100,
             f2c=0, state=0, g72c=0, occ_ret=None, extra=None):
    writes = {(0x080048C0, 0): [(2, 0, 4, 0x1000 + ln),
                                (0, 0, 1, flag), (2, 4, 4, f2c),
                                (2, 8, 4, f8), (2, 0xC, 2, 0),
                                (2, 0xE, 4, 0)]}
    by_key = {(0x080048C0, 0): 0, (0x08004A3E, 0): r4a3e}
    # Handler calls to the copy callee succeed by default
    # (the scan59 configuration); occ_ret / extra override
    # individual occurrences, and occurrences >= 10 keep the
    # identity return the chain cases' tails rely on.
    for o in range(2, 10):
        by_key[(0x080040A4, o)] = 0
    occ = 0
    for cmd, paylen in tlvs:
        writes[(0x080040A4, occ)] = [(1, 0, 2, cmd)]
        by_key[(0x080040A4, occ)] = 0
        occ += 1
        writes[(0x080040A4, occ)] = [(1, 0, 2, paylen)]
        by_key[(0x080040A4, occ)] = 0
        occ += 1
    if occ_ret:
        for o, v in occ_ret.items():
            by_key[(0x080040A4, o)] = v
    if extra:
        for o, (w, v) in extra.items():
            if w is not None:
                writes[(0x080040A4, o)] = w
            by_key[(0x080040A4, o)] = v
    return {"label": label, "regs": [0, 0, 0],
            "plan": {"by_key": by_key, "writes": writes},
            "pokes": [(0x04015000 + 0x71C, 4, 0x30002000),
                      (0x04015000 + 0x72C, 4, g72c),
                      (0x040160F8 + 0x52C, 1, state)]}


DIRECTED_CASES[0x08005984] = [
    _59_case("directed HV2: parse announce (flag 1)", ln=0, flag=1),
    _59_case("directed HV2: cmd 0x11 basic", tlvs=((0x11, 0),)),
    _59_case("directed HV2: cmd 0x11 paylen 2", tlvs=((0x11, 2),)),
    _59_case("directed HV2: cmd 0x12 basic", tlvs=((0x12, 0),)),
    _59_case("directed HV2: cmd 0x13 basic", tlvs=((0x13, 0),)),
    _59_case("directed HV2: cmd 0x13 len 0x1c", ln=0x1C,
             tlvs=((0x13, 0),)),
    _59_case("directed HV2: cmd 0x14 basic", tlvs=((0x14, 0),)),
    _59_case("directed HV2: cmd 0x14 paylen 2", ln=0x1C,
             tlvs=((0x14, 2),)),
    _59_case("directed HV2: cmd 0xf0 basic", tlvs=((0xF0, 0),)),
    _59_case("directed HV2: cmd 0xf0 len 0x1c", ln=0x1C,
             tlvs=((0xF0, 0),)),
    _59_case("directed HV2: cmd 0x13 big payload", ln=0x100,
             tlvs=((0x13, 0x40),)),
    _59_case("directed HV2: cmd 0x10 default", tlvs=((0x10, 0),)),
    _59_case("directed HV2: cmd 0x11 paylen 0xa", ln=0x10,
             tlvs=((0x11, 0xA),)),
    _59_case("directed HV2: cmd 0x11 paylen 0xa, read fails",
             ln=0x10, tlvs=((0x11, 0xA),), occ_ret={2: 1}),
    _59_case("directed HV2: cmd 0x11 paylen 0xa, read ok",
             ln=0x10, tlvs=((0x11, 0xA),), occ_ret={2: 0}),
    _59_case("directed HV2: cmd 0x12 length ok", ln=0x100,
             tlvs=((0x12, 0xC4),), f8=0x10, occ_ret={2: 0, 3: 0}),
    _59_case("directed HV2: cmd 0x12 tail copy fails", ln=0x100,
             tlvs=((0x12, 0xC4),), f8=0x10, occ_ret={2: 0, 3: 1}),
    _59_case("directed HV2: cmd 0x12 first read fails", ln=0x100,
             tlvs=((0x12, 0xC4),), f8=0x10, occ_ret={2: 1}),
    _59_case("directed HV2: cmd 0x12 size cap", tlvs=((0x12, 0),),
             f8=0x140, occ_ret={2: 0}),
    _59_case("directed HV2: cmd 0x14 state set", tlvs=((0x14, 0),),
             state=1),
    _59_case("directed HV2: cmd 0x14 read fails",
             tlvs=((0x14, 0),), occ_ret={2: 1}),
    _59_case("directed HV2: cmd 0x13 write fails",
             tlvs=((0x13, 0),), occ_ret={2: 1}),
    _59_case("directed HV2: cmd 0xf0 write fails",
             tlvs=((0xF0, 0),), occ_ret={2: 1}),
    # The 0xf0 handler zeroes [sp+0x2c] itself, then reads its
    # payload through 0x080040a4; planting the value 1 through
    # that call's arg1 takes the 0x8005bb0 arm.
    _59_case("directed HV2: cmd 0xf0 value 1 (5954 arm)",
             tlvs=((0xF0, 0),), extra={2: ([(1, 0, 4, 1)], 0)}),
    # Two-TLV chains: the first command's handler sets the
    # state the second one (or the finalise) dispatches on.
    _59_case("directed HV2: chain r8 set then cmd 0x11", ln=0x20,
             extra={0: ([(1, 0, 2, 0x11)], 0),
                    1: ([(1, 0, 2, 0xA)], 0),
                    2: (None, 0),
                    3: ([(1, 0, 2, 0x11)], 0),
                    4: ([(1, 0, 2, 0)], 0)},
             r4a3e=1),
    _59_case("directed HV2: chain r4 set then cmd 0x12", ln=0x100,
             f8=0x10,
             extra={0: ([(1, 0, 2, 0x12)], 0),
                    1: ([(1, 0, 2, 0xC4)], 0),
                    2: (None, 0), 3: (None, 0),
                    4: ([(1, 0, 2, 0x12)], 0),
                    5: ([(1, 0, 2, 0)], 0)}),
    # At 0x8005af8 the handler compares [0x04015000+0x72c]
    # against [sp+0x2c] — which by then holds the walker's
    # payload length, not the parse field; its own read call
    # (occurrence 2) replants it to 0, and paylen 4 then
    # satisfies the (cursor << 5) + 4 equality at 0x8005b0a.
    _59_case("directed HV2: cmd 0x14 exact length", ln=0x1C,
             tlvs=((0x14, 4),), extra={2: ([(1, 0, 4, 0)], 0)}),
    # Tight chain: 0x12 success (f8=0 makes the length check
    # paylen == 4) sets r4=1 at 0x8005bcc; 0x11 with a
    # failing 0x08004a3e sets r8=1 at 0x8005bc6; the remaining
    # count then hits zero and the finalise dispatches on
    # both flags (0x8005a10 / 0x8005a12).
    _59_case("directed HV2: chain r4+r8 then finalise", ln=0x16,
             f8=0, r4a3e=1,
             extra={0: ([(1, 0, 2, 0x12)], 0),
                    1: ([(1, 0, 2, 4)], 0),
                    2: (None, 0), 3: (None, 0),
                    4: ([(1, 0, 2, 0x11)], 0),
                    5: ([(1, 0, 2, 0xA)], 0),
                    6: (None, 0)}),
    _59_case("directed HV2: cmd 0x14 cursor mismatch",
             tlvs=((0x14, 2),), ln=0x1C, g72c=1),
    # Second walker pair: the length read fails (0x8005c0a).
    _59_case("directed HV2: second length read fails", ln=0x20,
             extra={0: ([(1, 0, 2, 0xF0)], 0),
                    1: ([(1, 0, 2, 0)], 0),
                    2: (None, 0),
                    3: ([(1, 0, 2, 0x11)], 0),
                    4: ([(1, 0, 2, 0)], 1)}),
    # The 0x13 handler sets [sp+0x14] on success; a second
    # 0x13 then takes the already-set arm (0x8005b36).
    _59_case("directed HV2: cmd 0x13 twice", ln=0x20,
             extra={0: ([(1, 0, 2, 0x13)], 0),
                    1: ([(1, 0, 2, 0)], 0),
                    2: (None, 0),
                    3: ([(1, 0, 2, 0x13)], 0),
                    4: ([(1, 0, 2, 0)], 0)}),
]


# Task HV2: 0x0800c140 (timer-channel configuration; the
# census row is a 16-byte fragment of the true 0x258-byte
# body [0x0800c140, 0x0800c398)). The entry takes a config
# struct in r0 (planted in scratch): +4 = byte-buffer
# pointer, +8 = byte count, +0xc = second buffer pointer,
# +0x10 = second count; the pair (+8, +0x10) selects the
# "kind" byte the tail dispatches on (0, 1 or 2). The mode
# byte at [0x04015000+0x5e8] must be 1 mod 4 to enter. The
# entry's memset callee (0x08008b38) is modelled by planting
# its zero fill through arg0 — without it the descriptor
# keeps stack-pattern bytes and the [sp+0x1c] check can
# never take its zero arm. The ring head/tail bytes at
# [0x04015000+0x5ea/0x5eb] and a planted ring entry cover
# the dequeue arms; the timer status word at 0xa21e0038 is
# poked idle. Block 0x800c272 (the kind dispatch's default
# arm) is unreachable: [sp+5] is written only by the memset
# (0), by 0x800c19c with r3 in {0, 2} (0 via the cbz that
# guards the store, 2 via 0x800c19a) and by 0x800c1c2 with
# r7 = mode & 3 = 1 (the entry gate) — never any other
# value, so the cmp chain at 0x800c266/0x800c26a/0x800c26e
# always branches. Dead-arm landing on that invariant.
def _c140_case(label, mode=1, f0=0, f8=3, f10=5, head=0,
               tail=0, sub=None, r5170=0, r3f3e=1):
    S = STUB_SCRATCH
    pokes = [(0x04015000 + 0x5E8, 1, mode),
             (0x04015000 + 0x5EA, 1, head),
             (0x04015000 + 0x5EB, 1, tail),
             (0xA21E0000 + 0x38, 4, 0),
             (S + 0x1000, 1, f0), (S + 0x1004, 4, S + 0x2000),
             (S + 0x1008, 4, f8), (S + 0x100C, 4, S + 0x2100),
             (S + 0x1010, 4, f10)]
    if sub is not None:
        b1, s8, s10 = sub
        pokes += [(0x04015000 + 0x5EE + head * 4, 4, S + 0x3000),
                  (S + 0x3001, 1, b1), (S + 0x3008, 4, s8),
                  (S + 0x3010, 4, s10)]
    return {"label": label, "regs": [S + 0x1000, 0, 0],
            "plan": {"by_key": {(0x08005170, 0): r5170},
                     "by_target": {0x08003F3E: r3f3e},
                     "writes": {(0x08008B38, 0):
                                [(0, i, 1, 0) for i in range(0x24)]}},
            "pokes": pokes}


DIRECTED_CASES[0x0800C140] = [
    _c140_case("directed HV2: kind 1 (count only)", f8=0, f10=5),
    _c140_case("directed HV2: kind 2 (both counts)", f8=3, f10=5),
    _c140_case("directed HV2: kind 0 (bytes only)", f8=3, f10=0),
    _c140_case("directed HV2: kind 2, tail alloc zero",
               f8=3, f10=5, r3f3e=0),
    _c140_case("directed HV2: kind 1, tail alloc zero",
               f8=0, f10=5, r3f3e=0),
    _c140_case("directed HV2: kind 2, mode 5", mode=5, f8=3, f10=5),
    _c140_case("directed HV2: dequeue other kind", f8=3, f10=5,
               head=0, tail=1, sub=(3, 0, 0)),
    _c140_case("directed HV2: dequeue kind byte 1", f8=3, f10=5,
               head=0, tail=1, sub=(1, 0, 0)),
    _c140_case("directed HV2: dequeue kind byte 2 with buffers",
               f8=3, f10=5, head=0, tail=1,
               sub=(2, STUB_SCRATCH + 0x2200, 4)),
]


# Task HV2: 0x08004d80 / 0x08004d98 — 24-byte lookup
# wrappers: they pass two stack slots to the 0x08004c88
# lookup (arg1 = &slot for the found entry, arg2 = &slot
# for the key), hang in a `b .` loop if the lookup fails,
# else return the found entry's field at +0x14 (d80) /
# +0xc (d98). The found-entry pointer is planted through
# the callee's arg1 (callee-write steering); the entry
# struct sits in scratch. The failure case never returns
# on either side — it contributes the hang block to the
# coverage set and is dropped from comparison, exactly
# like the seeded failure cases.
def _4d_case(label, ret, f_c, f_14, key=0x2000, r1=0, r2=0):
    S = STUB_SCRATCH
    return {"label": label, "regs": [S + key, r1, r2],
            "plan": {"by_key": {(0x08004C88, 0): ret},
                     "writes": {(0x08004C88, 0):
                                [(1, 0, 4, S + 0x1000)]}},
            "pokes": [(S + 0x100C, 4, f_c), (S + 0x1014, 4, f_14)]}


DIRECTED_CASES[0x08004D80] = [
    _4d_case("directed HV2: lookup hit, field +0x14", 0,
             0x11111111, 0x22222222),
    _4d_case("directed HV2: lookup hit, other values", 0,
             0xCAFEBABE, 0x0BADF00D),
    _4d_case("directed HV2: lookup hit, zero fields", 0, 0, 0),
    _4d_case("directed HV2: lookup hit, key variant", 0,
             0x11111111, 0x22222222, key=0x2400),
    _4d_case("directed HV2: lookup hit, saved regs live", 0,
             0x11111111, 0x22222222, r1=0xDEADBEEF, r2=0x12345678),
    _4d_case("directed HV2: lookup hit, high fields", 0,
             0xFFFFFFFF, 0x80000000),
    _4d_case("directed HV2: lookup miss (hang)", 1,
             0x11111111, 0x22222222),
]

DIRECTED_CASES[0x08004D98] = [
    _4d_case("directed HV2: lookup hit, field +0xc", 0,
             0x11111111, 0x22222222),
    _4d_case("directed HV2: lookup hit, other values", 0,
             0xCAFEBABE, 0x0BADF00D),
    _4d_case("directed HV2: lookup hit, zero fields", 0, 0, 0),
    _4d_case("directed HV2: lookup hit, key variant", 0,
             0x11111111, 0x22222222, key=0x2400),
    _4d_case("directed HV2: lookup hit, saved regs live", 0,
             0x11111111, 0x22222222, r1=0xDEADBEEF, r2=0x12345678),
    _4d_case("directed HV2: lookup hit, high fields", 0,
             0xFFFFFFFF, 0x80000000),
    _4d_case("directed HV2: lookup miss (hang)", 1,
             0x11111111, 0x22222222),
]


# Task HV2: 0x08004c54 — calls the 0x08004a9c lookup with
# id 2 and a two-byte buffer at sp+4, then checks the bytes
# the lookup wrote: byte[0] == 0x2f and byte[1] <= 1,
# returning (byte[1] == 1). The buffer contents are planted
# through the callee's arg1 (callee-write steering, the
# mechanism 0x08004a9c's own family uses in reverse).
def _4c54_case(label, ret, b0, b1):
    return {"label": label, "regs": [0, 0, 0],
            "plan": {"by_key": {(0x08004A9C, 0): ret},
                     "writes": {(0x08004A9C, 0):
                                [(1, 0, 1, b0), (1, 1, 1, b1)]}}}


DIRECTED_CASES[0x08004C54] = [
    _4c54_case("directed HV2: match, byte1 = 1 (true)", 0, 0x2F, 1),
    _4c54_case("directed HV2: match, byte1 = 0 (false)", 0, 0x2F, 0),
    _4c54_case("directed HV2: byte1 out of range", 0, 0x2F, 2),
    _4c54_case("directed HV2: byte0 mismatch", 0, 0x2E, 1),
    _4c54_case("directed HV2: lookup fails", 1, 0x2F, 1),
]


# Task HV2: 0x08004ce0 — address-range classifier over a
# table at 0x04021a74 ([+0xc] = key array, [+0x10] = count).
# On a lookup miss the original reads the entry values of
# r8/sb (the found-entry base/size registers, written only
# on a hit at 0x8004d32/0x8004d36); the SIM render starts
# them at zero, so seeded cases whose original exits via
# the stale range make the candidate scan the huge seeded
# count into the instruction cap (traced: case 2 completes
# in 41 instructions on the original via r8/sb = seeded
# 0x30000154/0xb62f195a, candidate caps). Directed cases
# therefore fix r8 = sb = 0 (the render's own start), plant
# a small table, and steer the lookup per occurrence. With
# the seeded family removed the directed rounds alone PASS
# with full 16/16 coverage; the row stays asm because the
# standard gate's seeded family cannot present the entry
# values of r8/sb to the candidate (entry-register
# observability — see RESULTS-HV).
def _4ce0_case(label, addr, m1, count, keys, hits):
    S = STUB_SCRATCH
    pokes = [(0x04021A80, 4, S + 0x2000), (0x04021A84, 4, count),
             (S + 0x310C, 4, 0x08000000), (S + 0x3114, 4, 0x1000)]
    for i, k in enumerate(keys):
        pokes.append((S + 0x2000 + 4 * i, 4, k))
    by_key = {}
    writes = {}
    for occ, ret in hits.items():
        by_key[(0x08004C88, occ)] = ret
        if ret == 0:
            writes[(0x08004C88, occ)] = [(1, 0, 4, S + 0x3100)]
    return {"label": label, "regs": [addr, m1, S + 0x3000],
            "plan": {"by_key": by_key, "writes": writes},
            "pokes": pokes}


DIRECTED_CASES[0x08004CE0] = [
    _4ce0_case("directed HV2: end-overflow reject", 0x100,
               0xFFFFFFF0, 0, (), {}),
    _4ce0_case("directed HV2: empty table", 0x08001000, 3, 0,
               (), {}),
    _4ce0_case("directed HV2: scan all miss", 0x08001000, 3, 2,
               (0xAAAA0001, 0xAAAA0002), {0: 1, 1: 1}),
    _4ce0_case("directed HV2: hit, addr in range", 0x08000800,
               3, 1, (0xAAAA0001,), {0: 0}),
    _4ce0_case("directed HV2: hit, addr below range",
               0x07000000, 3, 1, (0xAAAA0001,), {0: 0}),
    _4ce0_case("directed HV2: hit, end in range", 0x07FFF000,
               0x1FFF, 1, (0xAAAA0001,), {0: 0}),
    _4ce0_case("directed HV2: hit second entry", 0x08000800, 3,
               2, (0xAAAA0001, 0xAAAA0002), {0: 1, 1: 0}),
]


# Task HV2: 0x0800a40c — the second length is a caller
# stack halfword (entry [sp+0x20] after the 32-byte push),
# used as the byte count of the final copy to the caller's
# buffer. The render models it at _frame + 1024, which the
# compiled candidate (push 28, sub sp 0x804) places at
# entry_sp - 0x420 = 0x20007be0; the original's slot is
# entry_sp = 0x20008000 — different seeded pages, so seeded
# cases present different counts to the two sides (traced:
# case 0 completes on the original, candidate caps).
# Dual-slot pokes steer the directed cases; with the seeded
# family removed the directed rounds alone PASS (see
# RESULTS-HV), but the row stays asm on the same
# entry-state observability ceiling as 0x08004ce0.
def _a40c_case(label, count, hw):
    S = STUB_SCRATCH
    return {"label": label,
            "regs": [0, S + 0x2000, S + 0x3000, count],
            "pokes": [(0x20008000, 2, hw), (0x20007BE0, 2, hw),
                      (S + 0x2000, 1, 0x11), (S + 0x2001, 1, 0x22),
                      (S + 0x2002, 1, 0x33), (S + 0x2003, 1, 0x44),
                      (S + 0x2004, 1, 0x55), (S + 0x2005, 1, 0x66)]}


DIRECTED_CASES[0x0800A40C] = [
    _a40c_case("directed HV2: zero counts", 0, 0),
    _a40c_case("directed HV2: one word, tail 3", 4, 3),
    _a40c_case("directed HV2: six bytes, tail 2", 6, 2),
    _a40c_case("directed HV2: one byte, tail 0", 1, 0),
    _a40c_case("directed HV2: three bytes, tail 5", 3, 5),
    _a40c_case("directed HV2: two words, tail 1", 8, 1),
    _a40c_case("directed HV2: five bytes, tail 4", 5, 4),
]


if __name__ == "__main__":
    sys.exit(main())

