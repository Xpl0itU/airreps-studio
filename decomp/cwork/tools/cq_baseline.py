#!/usr/bin/env python3
"""cq_baseline — baseline-uncovered sets for functions the
verify_band adjudication does not cover (ladder-asm tier), so
the CQ recovery worker starts from the same accounting as the
adjudicated population: block coverage of the original over
verify_band's coverage case set (imported, not re-implemented).

Usage: cq_baseline.py <results.json> <out.json> [addr ...]
Without addresses, processes every function in the results file
whose tier is not C-semantic (those get their baseline from the
adjudication record instead)."""
import importlib.util
import json
import sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


vb = load("vb", DECOMP / "cwork" / "tools" / "verify_band.py")
gb = load("gb", DECOMP / "cwork" / "tools" / "gen_band.py")


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    results_p, out_p = sys.argv[1], sys.argv[2]
    only = sys.argv[3:]
    merged = json.loads((DECOMP / results_p).read_text())
    img = Path(vb.IMAGE).read_bytes()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    out = {}
    if Path(out_p).exists():
        out = json.loads(Path(out_p).read_text())
    for addr_s, rec in sorted(merged["functions"].items()):
        if only and addr_s not in only:
            continue
        if not only and rec.get("tier") == "C-semantic":
            continue
        if addr_s in out:
            continue
        addr = int(addr_s, 16)
        size = rec["size"]
        orig = img[addr - vb.cprobe.FLASH_OF_RAW0:
                   addr - vb.cprobe.FLASH_OF_RAW0 + size]
        fn = gb.Func(addr, size, md)
        _cov, unc, _done = vb.block_coverage(fn, orig)
        out[addr_s] = [f"{b:#x}" for b in unc]
        print(addr_s, "baseline uncovered:", len(unc), "of",
              len(fn.blocks), flush=True)
        Path(out_p).write_text(json.dumps(out, indent=1))
    print("done", len(out))


if __name__ == "__main__":
    main()
