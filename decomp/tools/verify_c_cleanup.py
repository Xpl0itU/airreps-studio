#!/usr/bin/env python3
"""Semantic-equivalence gate for restructured readable-C bodies.

For a src/reference/decompiled/<...>/<addr>.c whose body was rewritten from the
Ghidra export into source-shaped C (Task Q), this tool:
  1. extracts the cleaned function body (the file's post-header
     code, which must be self-contained: no func_0x callees, no
     absolute globals — files that need either are NOT eligible and
     keep their Ghidra shape, see the structure notes in them);
  2. compiles it with the pipeline toolchain;
  3. runs the pipeline's Unicorn semantic check of the compiled
     candidate against the ORIGINAL bytes from the image.

A rewrite is adopted only on semantic PASS. INCONCLUSIVE (the
original faults on synthetic inputs — e.g. it dereferences an
absolute address) never counts as a pass, exactly as in
tools/pipeline.py.

Usage: verify_c_cleanup.py <addr> [<addr> ...] | --all-cleaned
The set of restructured files is recorded in CLEANED below; --all
re-verifies every one of them.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
sys.path.insert(0, str(HERE))
import pipeline as P  # noqa: E402

# addr -> cleaned file (relative to decomp/), filled in by the
# Task Q cleanup; the tool is the standing gate for the set.
# Two Task Q attempts are deliberately NOT in the set (rewrites
# reverted, Ghidra shape kept — see the structure notes in those
# files): 0x0826B9D4 (semantic check INCONCLUSIVE — the original
# faults on every synthetic input family, so no proof is possible)
# and 0x082A35E4 (semantic FAIL — the original leaves r0 = arg1+3,
# which the void-typed rewrite does not reproduce).
CLEANED = {
    0x081CA180: "src/reference/decompiled/startup/081ca180.c",
    0x081E4488: "src/reference/decompiled/unassigned/081e4488.c",
    0x081FAE8C: "src/reference/decompiled/unassigned/081fae8c.c",
    0x08235C6C: "src/reference/decompiled/unassigned/08235c6c.c",
    0x082423F8: "src/reference/decompiled/unassigned/082423f8.c",
    0x0828329A: "src/reference/decompiled/unassigned/0828329a.c",
    0x082961D6: "src/reference/decompiled/unassigned/082961d6.c",
    0x082D55D0: "src/reference/decompiled/bt/lc/082d55d0.c",
    0x0833D9D2: "src/reference/decompiled/bt/lc/0833d9d2.c",
}

BUILD = DECOMP / "build" / "c-cleanup"


def extract_code(path: Path) -> str:
    """The file's code after its header comment block(s): everything
    from the first #include or function signature onward."""
    txt = path.read_text()
    m = re.search(r"(?m)^(#include|[\w].*\(.*\)\s*$)", txt)
    if not m:
        raise RuntimeError(f"no code found in {path}")
    return txt[m.start():]


def check(addr: int) -> tuple[str, str]:
    rel = CLEANED[addr]
    path = DECOMP / rel
    code = extract_code(path)
    BUILD.mkdir(parents=True, exist_ok=True)
    src = BUILD / f"cleaned_{addr:08x}.c"
    src.write_text(code)
    # symbol = the function name defined in the cleaned body
    m = re.search(r"(?m)^[\w\s\*]+?\b(\w+)\s*\([^;]*\)\s*\{", code)
    symbol = m.group(1)
    census = {f["address"]: f for f in
              json.loads((DECOMP / "census-s865.json").read_text())["functions"]}
    size = P.REGISTERED.get(addr, {}).get("size", census[addr]["size"])
    image = P.IMAGE.read_bytes()
    orig = image[addr - P.FLASH_OF_RAW0: addr - P.FLASH_OF_RAW0 + size]
    for opt in P.OPT_LEVELS:
        obj = BUILD / f"cleaned_{addr:08x}_{opt[1:]}.o"
        out = BUILD / f"cleaned_{addr:08x}_{opt[1:]}.bin"
        r = subprocess.run([P.CC, *P.CPU_FLAGS, opt, "-c", str(src), "-o", str(obj)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            return "BUILD-FAIL", r.stderr.strip().splitlines()[-1]
        r = subprocess.run([P.OBJCOPY, "-O", "binary", f"--only-section=.text.{symbol}",
                            str(obj), str(out)], capture_output=True, text=True)
        if r.returncode != 0:
            return "BUILD-FAIL", f"objcopy: {r.stderr.strip()}"
        cand = out.read_bytes()
        verdict, detail = P.semantic_check(orig, cand, addr)
        if verdict == "PASS":
            return "PASS", f"{opt}: {detail}"
        last = (verdict, f"{opt}: {detail}")
    return last


def main() -> int:
    args = sys.argv[1:]
    addrs = sorted(CLEANED) if args == ["--all-cleaned"] else [int(a, 16) for a in args]
    rc = 0
    for addr in addrs:
        verdict, detail = check(addr)
        print(f"0x{addr:08X} {CLEANED[addr]}: {verdict} — {detail}")
        if verdict != "PASS":
            rc = 1
    return rc


if __name__ == "__main__":
    sys.exit(main())
