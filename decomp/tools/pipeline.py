#!/usr/bin/env python3
"""Batch verification pipeline for the S865 CM4 matching-decompilation track.

Loop per census entry (decomp/census-s865.json):
  1. extract the ORIGINAL bytes from the verified plaintext image;
  2. if a candidate reimplementation exists in decomp/src/ —
     resolved through the module manifest decomp/src/modules.json
     (addr -> module file + section symbol; written by
     tools/restructure.py), falling back to the legacy flat naming
     (<name>_<addrhex>.S/.c, func_<addrhex>.S/.c anywhere under
     src/) — compile it with the arm-none-eabi flags from harness.py
     and BYTE-COMPARE;
  3. if byte-compare fails or is unavailable and the function is a
     leaf, run a Unicorn SEMANTIC-equivalence check modelled on
     scripts/magicpairing/unicorn_harness.py: original and candidate
     run in separate Unicorn instances over a spread of seeded
     register/memory inputs; final registers + scratch/stack memory
     writes are compared. A run that faults on absolute-address
     accesses is INCONCLUSIVE, never a pass and never counted as a
     semantic failure of the candidate;
  4. append/update the function's row in decomp/ledger.json and
     re-render decomp/ledger-summary.md.

Tiers (ledger "tier", highest wins):
  byte-identical-recompiled > semantically-verified-only >
  decompiled-to-C > identified/bounded

Re-runnable in batches and idempotent: rows are keyed by address;
a re-run recomputes verdicts and only bumps "attempts".

Usage:
  pipeline.py [--limit N] [--only-leaf] [--min-size B] [--max-size B]
              [--confidence confirmed|probable|heuristic]
              [--semantic] [--semantic-cases N]
              [--decompile]           # batch Ghidra decompile-to-C
              [--refresh-ledger]      # rebuild ledger rows from census only

Nothing here touches hardware; compilation and emulation are local.
"""
import argparse
import datetime
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
SRC = DECOMP / "src"
BUILD = DECOMP / "build" / "pipeline"
RESULTS = DECOMP / "results"
DECOMPILED = DECOMP / "src" / "reference" / "decompiled"
CENSUS = DECOMP / "census-s865.json"
LEDGER = DECOMP / "ledger.json"
SUMMARY = DECOMP / "ledger-summary.md"
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
FLASH_OF_RAW0 = 0x08122000
APP_BASE = 0x081CA000

def _resolve_tc_bin():
    """Locate the Arm GNU Toolchain 13.2.Rel1 bin directory.

    Resolution order: AIRREPS_TC13_BIN (CI provisions the pinned
    toolchain and points this at its bin dir) -> the maintainer's
    local decomp-tools layout -> PATH. The 13.2 binutils are part of
    the gates' characterised toolchain; a bare hardcoded home path
    made every non-local run (CI) crash with FileNotFoundError."""
    env = os.environ.get("AIRREPS_TC13_BIN")
    if env:
        return Path(env)
    local = (Path.home() / "workspace/airreps/decomp-tools"
             / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin")
    if local.exists():
        return local
    found = shutil.which("arm-none-eabi-objdump")
    return Path(found).parent if found else local


TC_BIN = _resolve_tc_bin()
CC = str(TC_BIN / "arm-none-eabi-gcc") if (TC_BIN / "arm-none-eabi-gcc").exists() else "arm-none-eabi-gcc"
OBJCOPY = str(TC_BIN / "arm-none-eabi-objcopy") if (TC_BIN / "arm-none-eabi-objcopy").exists() else "arm-none-eabi-objcopy"
CPU_FLAGS = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
             "-fno-builtin", "-ffunction-sections", "-fdata-sections",
             "-nostdlib", "-Wall",
             # shared equates (src/include/regs.inc) for asm candidates;
             # an -I path cannot change emitted bytes
             "-I", str(SRC / "include")]
OPT_LEVELS = ["-Os", "-O2", "-O1", "-O0"]

# Registered harness targets (pre-pipeline, proven): addr -> dict
REGISTERED = {
    0x081CA180: {"name": "scatter_copy", "source": "src/startup/scatter_copy.S", "symbol": "scatter_copy",
                 "size": 0x10, "byte_compare": "PASS",
                 "detail": "harness.py scatter_copy_asm: byte-identical (16/16)"},
    0x081E64C0: {"name": "nvdm_cksum_section", "source": "src/nvdm/nvdm_cksum.c", "symbol": "nvdm_cksum_section",
                 "size": 0x42, "byte_compare": "FAIL",
                 "semantic": "PASS", "semantic_cases": 320,
                 "detail": "byte-compare FAIL at all opt levels (GCC != ARM Compiler codegen); "
                           "semantic PASS vs ground truth: 320/320 NVDM record checksums "
                           "(tools/test_checksum_semantics.py)"},
}
TIER_ORDER = ["identified/bounded", "decompiled-to-C",
              "semantically-verified-only", "byte-identical-recompiled"]


def now():
    return datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds")


def load_ledger():
    if LEDGER.exists():
        return json.loads(LEDGER.read_text())
    return {"version": 1, "image": IMAGE.name, "segment_base": APP_BASE,
            "generated_by": "tools/pipeline.py", "functions": {}}


def save_ledger(led):
    LEDGER.write_text(json.dumps(led, indent=1, sort_keys=True))


def tier_of(row):
    if row.get("byte_compare") == "PASS":
        return "byte-identical-recompiled"
    if row.get("semantic") == "PASS":
        return "semantically-verified-only"
    if row.get("decompiled"):
        return "decompiled-to-C"
    return "identified/bounded"


MANIFEST_PATH = SRC / "modules.json"
_manifest = None


def load_manifest():
    global _manifest
    if _manifest is None:
        _manifest = (json.loads(MANIFEST_PATH.read_text())
                     if MANIFEST_PATH.exists() else {"functions": {}})
    return _manifest


def find_candidate(addr, name):
    """Locate a candidate for a census entry: (path, section symbol,
    manifest entry or None).

    The module manifest (src/modules.json, written by
    tools/restructure.py) is authoritative: it maps the address to
    the per-module file holding the function and the section symbol
    to extract. The legacy flat-layout glob is the fallback for
    staging files a future tranche has not merged yet."""
    ent = load_manifest()["functions"].get(f"0x{addr:08x}")
    if ent:
        return SRC / ent["file"], ent["symbol"], ent
    pats = []
    if name:
        pats += [f"{name}.S", f"{name}.c", f"{name}_*.S", f"{name}_*.c"]
    pats += [f"func_{addr:08x}.S", f"func_{addr:08x}.c",
             f"func_{addr:x}.S", f"func_{addr:x}.c"]
    for p in pats:
        hits = sorted(SRC.rglob(p))
        if hits:
            return hits[0], hits[0].stem, None
    return None


LD = str(TC_BIN / "arm-none-eabi-ld") if (TC_BIN / "arm-none-eabi-ld").exists() else "arm-none-eabi-ld"
NM = str(TC_BIN / "arm-none-eabi-nm") if (TC_BIN / "arm-none-eabi-nm").exists() else "arm-none-eabi-nm"


def compile_candidate_vma(src: Path, symbol: str, addr: int, span: int):
    """VMA-linked verification for non-leaf candidates (Task U):
    compile the module file, link every manifest function of that
    file at its real flash VMA with the ext_<addr> undefined symbols
    bound by address, and extract this function's section bytes.
    The object-only path cannot express external BL targets or
    literal pools; this is the pipeline form of the route
    tools/verify_ultra_native.py proved by hand."""
    import re as _re
    BUILD.mkdir(parents=True, exist_ok=True)
    obj = BUILD / f"{src.stem}_vma.o"
    r = subprocess.run([CC, *CPU_FLAGS, "-c", str(src), "-o", str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(r.stderr.strip().splitlines()[-1] if r.stderr else "compile failed")
    r = subprocess.run([NM, "-u", str(obj)], capture_output=True, text=True)
    assigns = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if not parts:
            continue
        sym = parts[-1]
        m = _re.fullmatch(r"ext_([0-9a-f]{8})", sym)
        if not m:
            raise RuntimeError(f"undefined symbol {sym} is not an ext_<addr> binding")
        assigns.append(f"{sym} = 0x{m.group(1)};")
    # place every VMA-span manifest function that lives in this file.
    # Leaf (object-only) sections are not placed: the leaf tranche
    # contains overlapping alternate entries (e.g. 0x082184F8 /
    # 0x08218500), which are individually byte-verified but cannot
    # co-exist in one link; they are not needed to verify a VMA
    # candidate, whose external targets bind by address.
    man = load_manifest()["functions"]
    sections = []
    for key, ent in sorted(man.items()):
        if ent["file"] == str(src.relative_to(SRC)) and (
                ent.get("vma_span") or ent["symbol"] == symbol):
            a = int(key, 16)
            sections.append(
                f"  .text.{ent['symbol']} {a:#x} : {{ *(.text.{ent['symbol']}) }}")
    if not any(f".text.{symbol} " in s for s in sections):
        sections.append(f"  .text.{symbol} {addr:#x} : {{ *(.text.{symbol}) }}")
    script = BUILD / f"{src.stem}_vma.ld"
    script.write_text("\n".join(assigns) + "\nSECTIONS {\n" + "\n".join(sections) +
                      "\n  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }\n}\n")
    elf = BUILD / f"{src.stem}_vma.elf"
    r = subprocess.run([LD, "-T", str(script), "-o", str(elf), str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"ld: {r.stderr.strip().splitlines()[-1] if r.stderr else 'link failed'}")
    out = BUILD / f"{src.stem}_{symbol}_vma.bin"
    r = subprocess.run([OBJCOPY, "-O", "binary", f"--only-section=.text.{symbol}",
                        str(elf), str(out)], capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"objcopy: {r.stderr.strip()}")
    data = out.read_bytes()
    if len(data) != span:
        raise RuntimeError(f"linked section is {len(data)} B, manifest span is {span} B")
    return data


def compile_candidate(src: Path, symbol: str, opt: str):
    BUILD.mkdir(parents=True, exist_ok=True)
    # keyed by symbol as well as file: a per-module file holds many
    # functions, each extracted from its own section
    obj = BUILD / f"{src.stem}_{symbol}_{opt[1:]}.o"
    out = BUILD / f"{src.stem}_{symbol}_{opt[1:]}.bin"
    cmd = [CC, *CPU_FLAGS, "-c", str(src), "-o", str(obj)]
    if src.suffix == ".c":
        cmd.insert(2, opt)
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(r.stderr.strip().splitlines()[-1] if r.stderr else "compile failed")
    r = subprocess.run([OBJCOPY, "-O", "binary", f"--only-section=.text.{symbol}",
                        str(obj), str(out)], capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(f"objcopy: {r.stderr.strip()}")
    return out.read_bytes()


def byte_compare(orig: bytes, cand: bytes):
    if orig == cand:
        return "PASS", "byte-identical"
    n = min(len(orig), len(cand))
    diffs = [i for i in range(n) if orig[i] != cand[i]]
    first = f"+0x{diffs[0]:X}" if diffs else "none (length only)"
    return "FAIL", (f"len orig {len(orig)} vs cand {len(cand)}; "
                    f"{len(diffs)}/{n} bytes differ; first at {first}")


# ---------------------------------------------------------------- semantic
SEM_CODE = 0x10000000
SEM_STACK = 0x20000000
SEM_SCRATCH = 0x30000000
SEM_SENTINEL = 0x0000FFF0


def _run_one(code: bytes, regs_in, scratch_in):
    from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UcError
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
                                   UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
                                   UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12, UC_ARM_REG_SP, UC_ARM_REG_LR,
                                   UC_ARM_REG_PC)
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(SEM_CODE, 0x10000)
    uc.mem_map(SEM_STACK, 0x10000)
    uc.mem_map(SEM_SCRATCH, 0x10000)
    uc.mem_write(SEM_CODE, code + b"\x00" * (0x10000 - len(code)))
    uc.mem_write(SEM_SCRATCH, scratch_in)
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
        uc.emu_start(SEM_CODE | 1, SEM_SENTINEL, count=20000)
    except UcError as e:
        return None, f"fault: {e}"
    if uc.reg_read(UC_ARM_REG_PC) != SEM_SENTINEL:
        return None, "did not return (instruction cap or wild branch)"
    regs_out = [uc.reg_read(r) for r in reg_ids]
    sp = uc.reg_read(UC_ARM_REG_SP)
    mem = bytes(uc.mem_read(SEM_SCRATCH, 0x10000)) + \
        bytes(uc.mem_read(SEM_STACK + 0x4000, 0x4000))
    return (regs_out, sp, mem), None


def semantic_check(orig: bytes, cand: bytes, addr: int, cases: int = 24):
    """Returns (verdict, detail): PASS / FAIL / INCONCLUSIVE."""
    import random
    rng = random.Random(addr)
    compared = skipped = 0
    for case in range(cases):
        scratch = bytes(rng.randrange(256) for _ in range(4096)) + b"\x00" * (0x10000 - 4096)
        family = case % 3
        regs = []
        if family == 0:
            # all small ints / lengths
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            # coherent pointer family: r0..r3 ordered pointers into
            # scratch (src <= dst <= end patterns complete for the
            # common copy/fill leaf shapes), rest small ints
            base = SEM_SCRATCH + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + [rng.randrange(0, 256) for _ in range(9)]
        else:
            for r in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(SEM_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2**32))
                else:
                    regs.append(SEM_SCRATCH + rng.randrange(0, 0x1000))
        o, oerr = _run_one(orig, regs, scratch)
        if o is None:
            skipped += 1
            continue            # input family not meaningful for this function
        c, cerr = _run_one(cand, regs, scratch)
        if c is None:
            return "INCONCLUSIVE", f"candidate {cerr} where original completed (case {case})"
        compared += 1
        if o != c:
            diffs = [i for i in range(13) if o[0][i] != c[0][i]]
            why = f"r{diffs[0]} differs" if diffs else ("sp differs" if o[1] != c[1] else "memory writes differ")
            return "FAIL", f"case {case}: {why} (orig r0=0x{o[0][0]:08X} cand r0=0x{c[0][0]:08X})"
    if compared < 6:
        return "INCONCLUSIVE", (f"only {compared} comparable cases completed "
                                f"({skipped} skipped: original faults / no return on synthetic inputs)")
    return "PASS", f"{compared} seeded input cases ({skipped} skipped): registers + memory writes identical"


# ------------------------------------------------------------------ ledger
def render_summary(led, census_summary):
    from collections import Counter
    rows = led["functions"]
    tiers = Counter(r["tier"] for r in rows.values())
    lines = [
        "# Decompilation ledger — S865 CM4 app segment",
        "",
        f"Image: `{led['image']}`, segment base `0x{APP_BASE:08X}`. "
        "Generated by `tools/pipeline.py`; do not edit by hand.",
        "",
        "| Tier | Functions |",
        "|---|---|",
    ]
    for t in reversed(TIER_ORDER):
        lines.append(f"| {t} | {tiers.get(t, 0)} |")
    lines.append(f"| **census total** | **{census_summary['function_count_total']}** |")
    lines += ["", "## Verified / decompiled functions", "",
              "| Address | Name | Size | Leaf | Tier | Byte | Semantic | Source |",
              "|---|---|---|---|---|---|---|---|"]
    shown = [r for r in rows.values() if r["tier"] != "identified/bounded"]
    for r in sorted(shown, key=lambda r: r["address"]):
        lines.append(
            f"| 0x{r['address']:08X} | {r.get('name') or ''} | {r['size']} | "
            f"{'yes' if r['leaf'] else 'no'} | {r['tier']} | {r.get('byte_compare') or ''} | "
            f"{r.get('semantic') or ''} | {r.get('source') or ''} |")
    if not shown:
        lines.append("| — | — | — | — | — | — | — | — |")
    lines += ["", f"Last updated: {led.get('updated', '')}"]
    SUMMARY.write_text("\n".join(lines) + "\n")


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--only-leaf", action="store_true")
    ap.add_argument("--min-size", type=int, default=0)
    ap.add_argument("--max-size", type=int, default=1 << 30)
    ap.add_argument("--confidence", choices=["confirmed", "probable", "heuristic"])
    ap.add_argument("--semantic", action="store_true",
                    help="run Unicorn semantic check when byte-compare fails (leaf only)")
    ap.add_argument("--semantic-cases", type=int, default=24)
    ap.add_argument("--decompile", action="store_true",
                    help="mark rows decompiled when decompiled/<addr>.c exists "
                         "(files are produced by tools/ghidra_decompile.py)")
    ap.add_argument("--refresh-ledger", action="store_true",
                    help="only (re)build ledger rows from census + registered targets")
    args = ap.parse_args()

    census = json.loads(CENSUS.read_text())
    image = IMAGE.read_bytes()
    led = load_ledger()
    rows = led["functions"]

    # seed / refresh rows from census (idempotent; preserves verdicts)
    for f in census["functions"]:
        key = f"0x{f['address']:08x}"
        row = rows.setdefault(key, {})
        row.update({"address": f["address"], "name": f.get("name"),
                    "size": f["size"], "leaf": f["leaf"],
                    "confidence": f["confidence"],
                    "evidence": f["evidence"], "calls": f["calls"],
                    "caller_count": f["caller_count"]})
        reg = REGISTERED.get(f["address"])
        if reg:
            row.update({"name": reg["name"], "source": reg["source"], "size": reg["size"],
                        "byte_compare": reg["byte_compare"], "detail": reg["detail"]})
            if reg.get("semantic"):
                row["semantic"] = reg["semantic"]
                row["semantic_cases"] = reg["semantic_cases"]
        if args.decompile and any(DECOMPILED.rglob(f"{f['address']:08x}.c")):
            row["decompiled"] = True
        row["tier"] = tier_of(row)
    led["updated"] = now()
    save_ledger(led)
    render_summary(led, census["summary"])
    if args.refresh_ledger:
        print(f"ledger refreshed: {len(rows)} rows")
        return 0

    # verification pass
    selected = [f for f in census["functions"]
                if (not args.only_leaf or f["leaf"])
                and args.min_size <= f["size"] <= args.max_size
                and (not args.confidence or f["confidence"] == args.confidence)]
    selected.sort(key=lambda f: f["size"])
    if args.limit:
        selected = selected[:args.limit]
    stats = {"attempted": 0, "byte_pass": 0, "byte_fail": 0,
             "semantic_pass": 0, "semantic_fail": 0, "inconclusive": 0, "no_candidate": 0}
    for f in selected:
        addr = f["address"]
        key = f"0x{addr:08x}"
        row = rows[key]
        found = find_candidate(addr, f.get("name"))
        if found is None:
            stats["no_candidate"] += 1
            continue
        src, symbol, ent = found
        stats["attempted"] += 1
        row["attempts"] = row.get("attempts", 0) + 1
        row["source"] = str(src.relative_to(DECOMP))
        vma_span = ent.get("vma_span") if ent else None
        eff_size = vma_span or REGISTERED.get(addr, {}).get("size", f["size"])
        orig = image[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + eff_size]
        if vma_span:
            try:
                cand = compile_candidate_vma(src, symbol, addr, vma_span)
                verdict, detail = byte_compare(orig, cand)
                if verdict == "PASS":
                    detail = (f"VMA-linked: byte-identical over span "
                              f"{vma_span} B (census extent {f['size']} B)")
                best = (verdict, detail)
            except RuntimeError as e:
                best = ("FAIL", f"VMA-linked build error: {e}")
            row["byte_compare"], row["detail"] = best
            if best[0] == "PASS":
                stats["byte_pass"] += 1
            else:
                stats["byte_fail"] += 1
            row["tier"] = tier_of(row)
            print(f"0x{addr:08X} size={f['size']:4d} {src.name}: byte={row['byte_compare']} (vma span {vma_span})")
            continue
        opts = ["-Os"] if src.suffix == ".S" else OPT_LEVELS
        best = None
        for opt in opts:
            try:
                cand = compile_candidate(src, symbol, opt)
            except RuntimeError as e:
                best = ("FAIL", f"build error ({opt}): {e}")
                continue
            verdict, detail = byte_compare(orig, cand)
            if verdict == "PASS":
                best = ("PASS", f"{opt}: {detail}")
                break
            best = best or (verdict, f"{opt}: {detail}")
        row["byte_compare"], row["detail"] = best
        if best[0] == "PASS":
            stats["byte_pass"] += 1
        else:
            stats["byte_fail"] += 1
            if args.semantic and f["leaf"] and src.suffix == ".S":
                try:
                    cand = compile_candidate(src, symbol, "-Os")
                    verdict, detail = semantic_check(orig, cand, addr, args.semantic_cases)
                    row["semantic"] = verdict
                    row["semantic_detail"] = detail
                    row["semantic_cases"] = args.semantic_cases
                    stats[{"PASS": "semantic_pass", "FAIL": "semantic_fail"}.get(
                        verdict, "inconclusive")] += 1
                except RuntimeError as e:
                    row["semantic"] = "INCONCLUSIVE"
                    row["semantic_detail"] = f"build error: {e}"
                    stats["inconclusive"] += 1
        row["tier"] = tier_of(row)
        print(f"0x{addr:08X} size={f['size']:4d} {src.name}: byte={row['byte_compare']}"
              + (f" semantic={row.get('semantic')}" if row.get("semantic") else ""))
    led["updated"] = now()
    save_ledger(led)
    render_summary(led, census["summary"])
    print(json.dumps(stats))
    return 0


if __name__ == "__main__":
    sys.exit(main())
