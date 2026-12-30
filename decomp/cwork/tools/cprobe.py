#!/usr/bin/env python3
"""cprobe — C-candidate compiler probe for the C-conversion programme.

For each function in a sample/tranche manifest (JSON), this tool:

  1. extracts the ORIGINAL bytes from the verified plaintext image;
  2. compiles the candidate C source with each configured compiler
     (GCC 13.2.1, GCC 15.2.1, system clang, LLVM-ET-Arm clang when
     installed) at each optimisation level (-Os, -O2, -O1, -O0);
  3. extracts the function's bytes two ways:
       - object mode (leaves): the .text.<symbol> section of the .o;
       - VMA mode (non-leaves): link the object at the function's
         real flash VMA with every undefined symbol required to be
         named ext_<addr8> and bound to that address (the route
         tools/pipeline.py:compile_candidate_vma and
         tools/verify_ultra_native.py proved), then take the section;
  4. byte-compares against the original and, on failure, classifies
     the mismatch (length-only / encoding-class / structural);
  5. optionally runs the Unicorn semantic-equivalence check (same
     model as tools/pipeline.py: original vs candidate over seeded
     register/memory inputs) for the C-semantic tier;
  6. emits a JSON verdict per function x compiler x opt level and a
     tier assignment: C-byte / C-semantic / asm (unchanged leaf).

Nothing here weakens the gate: a function is reported C-byte only
on an exact byte compare of the full span (code + literal pool),
C-semantic only on a semantic PASS (INCONCLUSIVE never counts).

Usage:
  cprobe.py --manifest cwork/sample/sample.json [--compilers gcc13]
            [--semantic] [--out cwork/results.json]

Manifest format: {"functions": [{"address": "0x........",
  "symbol": "<C symbol>", "source": "<path, abs or relative to
  decomp/>", "size": <original byte length>, "leaf": true|false}]}
"""
import argparse
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import name_registry  # noqa: E402  (Task IT shared binding resolver)

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
BUILD = CWORK / "build" / "cprobe"
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
FLASH_OF_RAW0 = 0x08122000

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
    "clang-sys": {
        "cc": "clang", "kind": "clang",
        "extra": ["--target=arm-none-eabi"],
        "ld": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-ld"),
        "objcopy": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objcopy"),
        "nm": "llvm-nm",
    },
    "llvm-et": {
        "cc": str(DT / "llvm-et-arm-19.1.5/bin/clang"), "kind": "clang",
        "extra": ["--target=arm-none-eabi"],
        "ld": str(DT / "llvm-et-arm-19.1.5/bin/ld.lld"),
        "objcopy": str(DT / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi/bin/arm-none-eabi-objcopy"),
        "nm": str(DT / "llvm-et-arm-19.1.5/bin/llvm-nm"),
    },
}
CPU_FLAGS = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
             "-fno-builtin", "-ffunction-sections", "-fdata-sections",
             "-nostdlib", "-Wall"]
OPT_LEVELS = ["-Os", "-O2", "-O1", "-O0"]


def run(cmd, **kw):
    r = subprocess.run(cmd, capture_output=True, text=True, **kw)
    if r.returncode != 0:
        raise RuntimeError((r.stderr or r.stdout).strip().splitlines()[-1]
                           if (r.stderr or r.stdout).strip() else "tool failed")
    return r


def compile_obj(cfg, src: Path, opt: str, tag: str,
                flags=None) -> Path:
    BUILD.mkdir(parents=True, exist_ok=True)
    obj = BUILD / f"{tag}_{opt[1:]}.o"
    # Task NY (worktree-only experiment hook, NOT part of
    # the standing recipe): env overrides for C recipe
    # exploration. Unset = the standing recipe exactly.
    _ny_extra = os.environ.get("NY_C_EXTRA", "").split()
    _ny_opt = os.environ.get("NY_C_OPT") or opt
    cmd = [cfg["cc"], *cfg.get("extra", []),
           *(CPU_FLAGS if flags is None else flags),
           *_ny_extra, _ny_opt, "-c",
           str(src), "-o", str(obj)]
    run(cmd)
    return obj


# ---------------------------------------------------------- Task DZ tripwire
#
# Root cause of the func_082b506c case-104 FAIL (RESULTS-DZ §1):
# with -ffunction-sections, GCC may emit an out-of-line clone of
# a render helper (e.g. sh_lsl.constprop.0) as its OWN .text.*
# section and call it from the candidate body. The extraction
# paths below return only .text.<symbol>, so the clone's body is
# dropped while its call sites remain; in the harness the call
# lands just past the candidate blob and the callee-abstraction
# hook silently replaces it with a no-op (registers unchanged),
# corrupting the executed candidate. The gen_band helpers are
# now always_inline (the fix), and these checks make the hazard
# loud if it ever recurs: a candidate whose extracted section
# branches or relocates into any OTHER section defined by its
# own object is a tooling error, never a silent wrong verdict.

def _readelf(cfg):
    nm = cfg["nm"]
    if nm.endswith("nm"):
        cand = nm[:-2] + "readelf"
        if Path(cand).exists() or shutil.which(cand):
            return cand
    for name in ("llvm-readelf", "arm-none-eabi-readelf"):
        w = shutil.which(name)
        if w:
            return w
    raise RuntimeError("no readelf available for the Task DZ "
                       "orphan-section tripwire")


def _check_obj_orphans(cfg, obj: Path, symbol: str):
    """Object-mode check: .text.<symbol>'s relocations must not
    reference any other text symbol defined by the same object
    (undefined ext_* symbols are the designed callee surface)."""
    r = subprocess.run([cfg["nm"], str(obj)], capture_output=True,
                       text=True)
    defined = set()
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[-2] in ("t", "T"):
            defined.add(parts[-1])
    defined.discard(symbol)
    if not defined:
        return
    r = subprocess.run([_readelf(cfg), "-r", "-W", str(obj)],
                       capture_output=True, text=True)
    cur = None
    for line in r.stdout.splitlines():
        m = re.search(r"Relocation section '([^']+)'", line)
        if m:
            cur = m.group(1)
            continue
        if cur and (cur.endswith(f".text.{symbol}")
                    or cur in (".rel.text", ".rela.text")):
            parts = line.split()
            if len(parts) >= 5 and parts[4] in defined:
                raise RuntimeError(
                    f"candidate {symbol} calls into orphan section "
                    f"symbol {parts[4]} (out-of-line helper clone "
                    f"dropped by extraction — Task DZ tripwire)")


def _check_vma_orphans(cfg, elf: Path, symbol: str, addr: int,
                       data: bytes):
    """VMA-mode check: no branch/call in the extracted bytes may
    target any other PROGBITS .text.* section the linker placed
    (orphan helper clones land immediately after the function)."""
    r = subprocess.run([_readelf(cfg), "-S", "-W", str(elf)],
                       capture_output=True, text=True)
    orphans = []
    for line in r.stdout.splitlines():
        m = re.search(r"\]\s+(\.text\.\S+)\s+PROGBITS\s+"
                      r"([0-9a-f]+)\s+[0-9a-f]+\s+([0-9a-f]+)", line)
        if m and m.group(1) != f".text.{symbol}":
            lo = int(m.group(2), 16)
            orphans.append((m.group(1), lo, lo + int(m.group(3), 16)))
    if not orphans:
        return
    from capstone import (Cs, CS_ARCH_ARM, CS_MODE_THUMB,
                          CS_MODE_MCLASS, CS_GRP_JUMP, CS_GRP_CALL)
    from capstone.arm import ARM_OP_IMM
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    for insn in md.disasm(data, addr):
        if not (set(insn.groups) & {CS_GRP_JUMP, CS_GRP_CALL}):
            continue
        for op in insn.operands:
            if op.type == ARM_OP_IMM:
                for name, lo, hi in orphans:
                    if lo <= op.imm < hi:
                        raise RuntimeError(
                            f"candidate {symbol} branches into "
                            f"orphan section {name} at "
                            f"0x{op.imm:08x} (out-of-line helper "
                            f"clone dropped by extraction — "
                            f"Task DZ tripwire)")


def section_bytes(cfg, obj: Path, symbol: str, tag: str) -> bytes:
    out = BUILD / f"{tag}.bin"
    run([cfg["objcopy"], "-O", "binary", f"--only-section=.text.{symbol}",
         str(obj), str(out)])
    data = out.read_bytes()
    if not data:
        # AE2 fix: objcopy silently emits an empty file when the
        # section does not exist (wrong symbol name in the source);
        # that is a tooling error, not a 0-byte candidate.
        raise RuntimeError(f"section .text.{symbol} empty/not found in object")
    _check_obj_orphans(cfg, obj, symbol)
    return data


def vma_bytes(cfg, obj: Path, symbol: str, addr: int, span: int, tag: str) -> bytes:
    """Link at the real VMA; undefined symbols must resolve
    through name_registry.binding_for (the legacy ext_<addr8>
    form, or a registered clean callee name — Task IT)."""
    r = subprocess.run([cfg["nm"], "-u", str(obj)], capture_output=True, text=True)
    assigns = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if not parts:
            continue
        sym = parts[-1]
        b = name_registry.binding_for(sym, addr, symbol)
        if b is None:
            raise RuntimeError(f"undefined symbol {sym} is not an ext_<addr> binding or a registered clean name")
        assigns.append(b)
    script = BUILD / f"{tag}_vma.ld"
    script.write_text("\n".join(assigns) + "\nSECTIONS {\n"
                      f"  .text.{symbol} {addr:#x} : {{ *(.text.{symbol}) }}\n"
                      "  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }\n}\n")
    elf = BUILD / f"{tag}_vma.elf"
    run([cfg["ld"], "-T", str(script), "-o", str(elf), str(obj)])
    out = BUILD / f"{tag}_vma.bin"
    run([cfg["objcopy"], "-O", "binary", f"--only-section=.text.{symbol}",
         str(elf), str(out)])
    data = out.read_bytes()
    # AE2 fix: a length mismatch is a byte-compare FAIL with a
    # classification, not a tool error — return the bytes and let
    # the caller record cand_len + class.
    _check_vma_orphans(cfg, elf, symbol, addr, data)
    return data


def linked_bytes(cfg, obj: Path, symbol: str, addr: int, tag: str) -> bytes:
    """Task GH: link obj with .text.<symbol> placed at the real
    VMA, binding ext_<addr> undefined symbols to their addresses
    and a func_<own addr> undefined symbol (a recursive self-call
    render) to the entry. section_bytes extraction applies NO
    relocations, so a candidate carrying any of these references
    keeps the assembler's placeholders — an ext_ call becomes a
    branch to its own address and the candidate never returns
    (the GH conviction, RESULTS-GH §1; the same defect FW fixed
    inside the formed chain as VMA_LINK). Any other undefined
    symbol is a tooling error, never a silent verdict."""
    r = subprocess.run([cfg["nm"], "-u", str(obj)],
                       capture_output=True, text=True)
    assigns = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if not parts:
            continue
        sym = parts[-1]
        # Task IT: shared resolver with ft_formed._link_extract
        # (ext_<addr> / func_ self-call / registered clean
        # callee names).
        b = name_registry.binding_for(sym, addr, symbol)
        if b is not None:
            assigns.append(b)
        else:
            raise RuntimeError(
                f"undefined symbol {sym} is not an ext_<addr> "
                f"binding, a registered clean name, or the "
                f"record's own func_ self-call")
    script = BUILD / f"{tag}_lnk.ld"
    script.write_text("\n".join(assigns) + "\nSECTIONS {\n"
                      f"  .text.{symbol} {addr:#x} : "
                      f"{{ *(.text.{symbol}) }}\n"
                      "  /DISCARD/ : { *(.ARM.attributes) "
                      "*(.comment) *(.note*) }\n}\n")
    elf = BUILD / f"{tag}_lnk.elf"
    run([cfg["ld"], "-T", str(script), "-o", str(elf), str(obj)])
    out = BUILD / f"{tag}_lnk.bin"
    run([cfg["objcopy"], "-O", "binary",
         f"--only-section=.text.{symbol}", str(elf), str(out)])
    data = out.read_bytes()
    if not data:
        raise RuntimeError(
            f"section .text.{symbol} empty after linked build")
    _check_vma_orphans(cfg, elf, symbol, addr, data)
    return data


def undefined_symbols(cfg, obj: Path):
    """nm -u symbol names of an object (the relocation surface
    section_bytes cannot resolve)."""
    r = subprocess.run([cfg["nm"], "-u", str(obj)],
                       capture_output=True, text=True)
    return [ln.split()[-1] for ln in r.stdout.splitlines()
            if ln.split()]


def classify(orig: bytes, cand: bytes) -> str:
    if orig == cand:
        return "identical"
    if len(orig) != len(cand):
        return f"length differs (orig {len(orig)} vs cand {len(cand)})"
    n = len(orig)
    diffs = [i for i in range(n) if orig[i] != cand[i]]
    # encoding-class: same length, differences confined to low bytes of
    # halfwords (16-bit vs 32-bit encodings of the same instruction)
    if len(diffs) <= max(2, n // 8):
        return f"encoding-class ({len(diffs)}/{n} bytes differ)"
    return f"structural ({len(diffs)}/{n} bytes differ)"


def probe(fn, compiler_names, semantic: bool):
    addr = int(fn["address"], 16)
    size = fn["size"]
    src = Path(fn["source"])
    if not src.is_absolute():
        src = DECOMP / src
    img = IMAGE.read_bytes()
    orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
    result = {"address": fn["address"], "symbol": fn["symbol"],
              "size": size, "leaf": fn.get("leaf", True), "compilers": {}}
    for cname in compiler_names:
        cfg = COMPILERS[cname]
        if not Path(cfg["cc"]).exists() and cfg["cc"] not in ("clang",):
            result["compilers"][cname] = {"error": f"compiler not found: {cfg['cc']}"}
            continue
        per = {}
        for opt in OPT_LEVELS:
            tag = f"{fn['symbol']}_{cname}"
            try:
                obj = compile_obj(cfg, src, opt, tag)
                if fn.get("leaf", True):
                    cand = section_bytes(cfg, obj, fn["symbol"], tag + f"_{opt[1:]}")
                else:
                    cand = vma_bytes(cfg, obj, fn["symbol"], addr, size, tag + f"_{opt[1:]}")
                verdict = "PASS" if cand == orig else "FAIL"
                per[opt] = {"byte_compare": verdict,
                            "cand_len": len(cand),
                            "class": classify(orig, cand)}
            except RuntimeError as e:
                per[opt] = {"error": str(e)[:200]}
        result["compilers"][cname] = per
    # tier: C-byte if any compiler/opt byte-matches; semantic is filled
    # by the caller's Unicorn pass (tools/pipeline.py model) — here we
    # only record that the candidate is eligible for it.
    result["tier"] = ("C-byte" if any(
        p.get("byte_compare") == "PASS"
        for c in result["compilers"].values() if isinstance(c, dict)
        for p in c.values() if isinstance(p, dict)) else "unproven")
    return result


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--compilers", default="gcc13,gcc15,clang-sys,llvm-et")
    ap.add_argument("--semantic", action="store_true",
                    help="(reserved) run Unicorn semantic check for non-matching candidates")
    ap.add_argument("--out")
    args = ap.parse_args()
    man = json.loads(Path(args.manifest).read_text())
    names = [c.strip() for c in args.compilers.split(",") if c.strip()]
    results = [probe(fn, names, args.semantic) for fn in man["functions"]]
    summary = {"c_byte": sum(1 for r in results if r["tier"] == "C-byte"),
               "total": len(results)}
    doc = {"summary": summary, "results": results}
    text = json.dumps(doc, indent=1)
    if args.out:
        Path(args.out).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
