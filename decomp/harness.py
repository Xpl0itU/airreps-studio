#!/usr/bin/env python3
"""Byte-matching harness for the AB157x decompilation track.

For a named target it:
  1. extracts the ORIGINAL bytes from the unpacked firmware image,
  2. compiles a candidate reimplementation (C or assembly) with
     arm-none-eabi-gcc and extracts the function's machine code,
  3. compares byte-for-byte and reports MATCH or the differing offsets.

Rule of the track (the maintainer's): every reimplementation must
byte-match the original 100% until the project deliberately starts
modifying code. A FAIL here is a normal, reportable result — it tells us
the candidate's code generation differs from the original toolchain's.

Usage:
    python3 harness.py [--image PATH] [target ...]
With no target arguments, all registered targets are built at every
registered optimisation level. Results are written to decomp/build/results/
(generated output, gitignored — never committed).
"""
import argparse
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SRC = HERE / "src"
BUILD = HERE / "build"
RESULTS = HERE / "build" / "results"
DEFAULT_IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"

# unpacked/raw offset 0 == flash 0x08122000 (builder BASE, see
# docs/firmware-analysis.md). flash -> raw is a pure translation.
FLASH_OF_RAW0 = 0x08122000

CC = "arm-none-eabi-gcc"
OBJCOPY = "arm-none-eabi-objcopy"
CPU_FLAGS = ["-mcpu=cortex-m4", "-mthumb", "-mfloat-abi=soft",
             "-fno-builtin", "-ffunction-sections", "-fdata-sections",
             "-nostdlib", "-Wall"]

# name -> (flash address, length in bytes, source file relative to
# src/ in the restructured module tree, function symbol)
TARGETS = {
    "scatter_copy": (0x081CA180, 0x10, "startup/scatter_copy.c", "scatter_copy"),
    "scatter_copy_asm": (0x081CA180, 0x10, "startup/scatter_copy.S", "scatter_copy"),
    "nvdm_cksum_section": (0x081E64C0, 0x42, "nvdm/nvdm_cksum.c", "nvdm_cksum_section"),
}
OPT_LEVELS = ["-Os", "-O2", "-O1", "-O0"]


def extract_original(image: bytes, flash: int, length: int) -> bytes:
    off = flash - FLASH_OF_RAW0
    return image[off:off + length]


def build_candidate(source: str, symbol: str, opt: str) -> bytes:
    src = SRC / source
    obj = BUILD / f"{src.stem}_{opt[1:]}.o"
    elfbin = BUILD / f"{src.stem}_{opt[1:]}.bin"
    BUILD.mkdir(exist_ok=True)
    if src.suffix == ".S":
        cmd = [CC, *CPU_FLAGS, "-c", str(src), "-o", str(obj)]
    else:
        cmd = [CC, *CPU_FLAGS, opt, "-c", str(src), "-o", str(obj)]
    subprocess.run(cmd, check=True, capture_output=True, text=True)
    # With -ffunction-sections the function lands in .text.<symbol>;
    # assembly sources here declare that section explicitly too.
    subprocess.run([OBJCOPY, "-O", "binary", f"--only-section=.text.{symbol}",
                    str(obj), str(elfbin)], check=True, capture_output=True, text=True)
    return elfbin.read_bytes()


def diff_report(orig: bytes, cand: bytes) -> tuple[bool, str]:
    if orig == cand:
        return True, "MATCH (byte-identical)"
    lines = [f"orig ({len(orig)} B): {orig.hex()}",
             f"cand ({len(cand)} B): {cand.hex()}"]
    n = min(len(orig), len(cand))
    diffs = [i for i in range(n) if orig[i] != cand[i]]
    if len(orig) != len(cand):
        lines.append(f"length differs: orig {len(orig)} vs cand {len(cand)}")
    if diffs:
        lines.append(f"first diff at +0x{diffs[0]:X}; "
                     f"{len(diffs)}/{n} compared bytes differ")
    else:
        lines.append("common prefix identical; length differs only")
    return False, "\n".join(lines)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    ap.add_argument("targets", nargs="*", default=list(TARGETS))
    args = ap.parse_args()
    image = args.image.read_bytes()
    RESULTS.mkdir(exist_ok=True)
    any_fail = False
    for name in args.targets:
        flash, length, source, symbol = TARGETS[name]
        orig = extract_original(image, flash, length)
        opts = ["-Os"] if source.endswith(".S") else OPT_LEVELS
        for opt in opts:
            try:
                cand = build_candidate(source, symbol, opt)
            except subprocess.CalledProcessError as e:
                print(f"[{name} {opt}] BUILD FAILED\n{e.stderr}")
                any_fail = True
                continue
            ok, report = diff_report(orig, cand)
            verdict = "PASS" if ok else "FAIL"
            print(f"[{name} {opt}] {verdict}: {report.splitlines()[-1]}")
            (RESULTS / f"{name}_{opt[1:]}.txt").write_text(
                f"target {name} @ flash 0x{flash:08X}, {length} bytes, "
                f"source {source}, opt {opt}\n{verdict}\n{report}\n")
            any_fail |= not ok
    return 1 if any_fail else 0


if __name__ == "__main__":
    sys.exit(main())
