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
