#!/usr/bin/env python3
"""Batch Ghidra decompile-to-C export for census functions.

Builds an address list (default: the byte-identical tranche plus a
spread of larger leaf and non-leaf functions), imports the app
segment into a reusable Ghidra project under decomp-tools/tmp (no
auto-analysis — DecompileList.java creates functions on demand, which
keeps this fast and avoids full-segment analysis), and writes
decompiled/<addr>.c per function. Re-runnable; existing .c files are
kept unless --force. (Since the Task Q restructure the exports live
in decompiled/<module>/<addr>.c — existence checks below search
recursively; a NEW export still lands flat and is then filed into
its module dir per decomp/MODULES.md.)

Usage: ghidra_decompile.py [--limit N] [--force] [--addresses FILE]
"""
import argparse
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
TOOLS = Path.home() / "workspace/airreps/decomp-tools"
GHIDRA = TOOLS / "ghidra_11.4.2_PUBLIC/support/analyzeHeadless"
PROJ = TOOLS / "tmp/ghidra-proj"
DECOMPILED = DECOMP / "src" / "reference" / "decompiled"
SEGMENT_BIN = DECOMP / "build/app_segment.bin"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--limit", type=int, default=24)
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--addresses", type=Path)
    args = ap.parse_args()

    if args.addresses:
        addrs = [int(l, 16) for l in args.addresses.read_text().split() if l.strip()]
    else:
        census = json.loads((DECOMP / "census-s865.json").read_text())
        funcs = {f["address"]: f for f in census["functions"]}
        led = json.loads((DECOMP / "ledger.json").read_text())
        picked = []
        # byte-identical tranche members first (readable C for verified code)
        for key, row in sorted(led["functions"].items()):
            if row.get("byte_compare") == "PASS" and row["address"] in funcs:
                picked.append(row["address"])
        picked = picked[:: max(1, len(picked) // 12)][:12]
        # then a spread of larger functions: leaf and non-leaf, 100..600 B
        big = [f for f in census["functions"] if 100 <= f["size"] <= 600]
        big.sort(key=lambda f: -f["size"])
        for f in big[:: max(1, len(big) // 12)][:12]:
            if f["address"] not in picked:
                picked.append(f["address"])
        addrs = picked[:args.limit]

    todo = [a for a in addrs if args.force or not any(DECOMPILED.rglob(f"{a:08x}.c"))]
    if not todo:
        print("nothing to do (all requested .c files exist)")
        return 0
    DECOMPILED.mkdir(exist_ok=True)
    lst = DECOMP / "build/decompile_addrs.txt"
    lst.write_text("\n".join(f"0x{a:08x}" for a in todo) + "\n")
    env = dict(os.environ,
               JAVA_HOME=str(TOOLS / "jdk-21.0.13.1+2-jre"),
               TMPDIR=str(TOOLS / "tmp"))
    proj_exists = (PROJ / "s865decomp.gpr").exists()
    cmd = [str(GHIDRA), str(PROJ), "s865decomp"]
    if proj_exists:
        cmd += ["-process", SEGMENT_BIN.name, "-noanalysis"]
    else:
        cmd += ["-import", str(SEGMENT_BIN), "-processor", "ARM:LE:32:Cortex",
                "-loader", "BinaryLoader", "-loader-baseAddr", "0x081CA000",
                "-noanalysis"]
    cmd += ["-scriptPath", str(HERE / "ghidra_scripts"),
            "-postScript", "DecompileList.java", str(lst), str(DECOMPILED)]
    print("running:", " ".join(cmd))
    r = subprocess.run(cmd, env=env, capture_output=True, text=True)
    tail = (r.stdout + r.stderr).strip().splitlines()[-5:]
    print("\n".join(tail))
    idx = DECOMPILED / "index.txt"
    if idx.exists():
        print(idx.read_text())
    return 0 if any(any(DECOMPILED.rglob(f"{a:08x}.c")) for a in todo) else 1


if __name__ == "__main__":
    sys.exit(main())
