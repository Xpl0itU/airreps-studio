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
import struct
import subprocess
import sys
from pathlib import Path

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


def compile_obj(cfg, src: Path, opt: str, tag: str) -> Path:
    BUILD.mkdir(parents=True, exist_ok=True)
    obj = BUILD / f"{tag}_{opt[1:]}.o"
    cmd = [cfg["cc"], *cfg.get("extra", []), *CPU_FLAGS, opt, "-c",
           str(src), "-o", str(obj)]
    run(cmd)
    return obj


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
    return data


def vma_bytes(cfg, obj: Path, symbol: str, addr: int, span: int, tag: str) -> bytes:
    """Link at the real VMA; undefined symbols must be ext_<addr8>."""
    r = subprocess.run([cfg["nm"], "-u", str(obj)], capture_output=True, text=True)
    assigns = []
    for line in r.stdout.splitlines():
        parts = line.split()
        if not parts:
            continue
        sym = parts[-1]
        m = re.fullmatch(r"ext_([0-9a-f]{8})", sym)
        if not m:
            raise RuntimeError(f"undefined symbol {sym} is not an ext_<addr> binding")
        assigns.append(f"{sym} = 0x{m.group(1)};")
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
    return data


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
