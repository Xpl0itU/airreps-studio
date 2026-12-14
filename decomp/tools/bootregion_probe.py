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


def cfg_blocks(code: bytes, addr: int):
    """Basic blocks of the span by recursive-descent decode
    (control-flow only, so literal pools are never decoded as
    code). Returns ({block_start: block_end}, complete_flag);
    complete_flag is False when a TBB/TBH or an undecodable
    instruction truncates the descent."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    end = addr + len(code)
    insns = {}
    complete = True
    work = [addr]
    seen = set()
    branches = {"b", "beq", "bne", "bcs", "bhs", "bcc", "blo", "bmi",
                "bpl", "bvs", "bvc", "bhi", "bls", "bge", "blt",
                "bgt", "ble"}
    while work:
        a = work.pop()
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
            if m in ("tbb", "tbh"):
                complete = False
                break
            if m == "bx" or (m == "pop" and "pc" in i.op_str) or \
                    (m.startswith("ldr") and i.op_str.startswith("pc,")):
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
                 hit=None):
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
    for off in range(0, REGION_SPAN, PAGE):
        ensure(REGION_BASE + off, b"\x00" * PAGE)
    uc.mem_write(REGION_BASE, region[:REGION_SPAN])
    uc.mem_write(addr, code)
    for off in range(0, 0x10000, PAGE):
        ensure(STUB_STACK + off)
    ensure(STUB_SCRATCH)
    for off in range(0, 0x10000, PAGE):
        ensure(STUB_SCRATCH + off)
    ensure(STUB_SENTINEL, b"\x70\x47" * (PAGE // 2))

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

    def chook(uc_, address, size, _):
        if span_lo <= address < span_hi:
            if hit is not None:
                hit.add(address)
            return
        if STUB_SENTINEL <= address < STUB_SENTINEL + PAGE:
            return
        target = address & ~1
        lr = uc_.reg_read(UC_ARM_REG_LR)
        o = occ.get(target, 0)
        occ[target] = o + 1
        if plan is not None and (target in callees or
                                 is_call_exit(lr, target)):
            v = None
            if (target, o) in plan.get("by_key", {}):
                v = plan["by_key"][(target, o)]
            elif target in plan.get("by_target", {}):
                v = plan["by_target"][target]
            else:
                v = plan.get("default")
            if v is not None:
                uc_.reg_write(UC_ARM_REG_R0, v & 0xFFFFFFFF)
        uc_.reg_write(UC_ARM_REG_PC, lr)

    if hit is None:
        # No coverage collection: only out-of-span transfers need
        # the hook, so hook the two ranges outside the span and
        # let in-span execution run unhooked (per-instruction
        # Python hooks are the runner's dominant cost).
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
    try:
        uc.emu_start(addr | 1, STUB_SENTINEL, count=60000)
    except UcError as e:
        if uc.reg_read(UC_ARM_REG_PC) != STUB_SENTINEL:
            return None, f"fault: {e}"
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
    sweep = [0, 1, 2, 3, 5, 8, 16, 32, 64, 127, 128, 255]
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


def _stub_compare(o, c, returns_value):
    cmp_regs = ([0] if returns_value else []) + list(range(4, 12))
    diffs = [i for i in cmp_regs if o[0][i] != c[0][i]]
    if diffs:
        return f"r{diffs[0]} differs"
    if o[1] != c[1]:
        return "sp differs"
    if o[2] != c[2]:
        keys = [k for k in o[2] if o[2].get(k) != c[2].get(k)]
        return f"memory writes differ (pages {[hex(k) for k in keys[:2]]})"
    return None


def semantic_check_nonleaf(orig: bytes, cand: bytes, addr: int,
                           region: bytes, callees=(),
                           returns_value: bool = True):
    """(verdict, detail, coverage) for a non-leaf under the stubbed
    runner. PASS requires differential agreement under the identity
    plan and every contributing steered plan, AND full block
    coverage of the original over the union of runs."""
    callees = frozenset(callees)
    blocks, complete = cfg_blocks(orig, addr)
    cases = _stub_cases(addr)
    hit = set()
    compared = skipped = 0
    stack_diffs = 0
    caveat_deltas = set()

    def diff_run(plan, case_list, collect_hit):
        nonlocal compared, skipped, stack_diffs
        comp = skip = 0
        for regs, seed in case_list:
            o, oerr = _run_stubbed(orig, addr, region, regs, seed,
                                   callees, plan,
                                   hit if collect_hit else None)
            if o is None:
                skip += 1
                continue
            c, cerr = _run_stubbed(cand, addr, region, regs, seed,
                                   callees, plan)
            if c is None:
                return ("INCONCLUSIVE",
                        f"candidate {cerr} where original completed")
            comp += 1
            why = _stub_compare(o, c, returns_value)
            if why:
                # Frame-address caveat (the CM4 programme's
                # verify_band case): the ONLY divergence is r0
                # holding a stack-window address on both sides —
                # the function's own frame address echoed through
                # the callee abstraction. Accepted only if the
                # orig-cand delta is a single constant across every
                # case (checked by the caller).
                if returns_value and why.startswith("r0 differs") and \
                        all(o[0][i] == c[0][i] for i in range(4, 12)) and \
                        o[1] == c[1] and o[2] == c[2] and \
                        STUB_STACK <= o[0][0] < STUB_STACK + 0x10000 and \
                        STUB_STACK <= c[0][0] < STUB_STACK + 0x10000:
                    caveat_deltas.add(o[0][0] - c[0][0])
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
                                 callees, plan, h2)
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
                                     callees, plan, h2)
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
           "cfg_complete": complete,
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
    stack_note = ("stack bytes also identical" if stack_diffs == 0 else
                  f"frame-private stack bytes differed in {stack_diffs} "
                  "case(s) (not gated, band model)")
    steer_note = (f"; steering contributed via {len(contributing)} "
                  "plan(s)" if contributing else "")
    caveat_note = ""
    if caveat_deltas:
        d = next(iter(caveat_deltas))
        caveat_note = (f"; frame-address caveat: r0 is the function's "
                       f"own frame address on both sides, constant "
                       f"orig-cand delta {d:#x} (verify_band model)")
    return "PASS", (f"{compared} seeded cases ({skipped} skipped): "
                    f"AAPCS registers + non-stack memory identical "
                    f"(call-stubbed model{steer_note}); full block "
                    f"coverage {len(covered)}/{len(blocks)}; "
                    f"{stack_note}{caveat_note}"), cov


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
                fn.get("returns_value", True))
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


if __name__ == "__main__":
    sys.exit(main())
