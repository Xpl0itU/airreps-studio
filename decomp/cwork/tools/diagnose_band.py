#!/usr/bin/env python3
"""diagnose_band — per-case divergence detail for band-2 failures.

Rebuilds the winning candidate for one function and replays
ae2_probe.semantic_check_vma's exact case generation, reporting
every differing register and the exact differing memory offsets
(not just the window name).

Usage: diagnose_band.py 0x082954dc [cases]
Run with the decomp-tools venv python.
"""
import importlib.util
import json
import random
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)

IMAGE = cprobe.IMAGE
FLASH_OF_RAW0 = cprobe.FLASH_OF_RAW0
VMA_SCRATCH = ae2.VMA_SCRATCH


def gen_cases(addr, cases):
    rng_master = random.Random(addr)
    out = []
    for case in range(cases):
        rng = random.Random(rng_master.randrange(1 << 30) + case)
        zero_ram = (case % 4 == 3)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = VMA_SCRATCH + 0x100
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
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x1000))
        out.append((regs, scratch, zero_ram))
    return out


def main():
    addr = int(sys.argv[1], 16)
    cases = int(sys.argv[2]) if len(sys.argv) > 2 else 32
    mpath = sys.argv[3] if len(sys.argv) > 3 else \
        "cwork/results-band2.json"
    merged = json.loads((DECOMP / mpath).read_text())["functions"]
    rec = merged[f"0x{addr:08x}"]
    img = IMAGE.read_bytes()
    size = rec["size"]
    orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
    src = Path(rec["source"])
    if not src.is_absolute():
        src = DECOMP / src
    cname, opt = rec["semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    symbol = rec["symbol"]
    obj = cprobe.compile_obj(cfg, src, opt, f"diag_{symbol}_{cname}")
    if rec["leaf"]:
        cand = cprobe.section_bytes(cfg, obj, symbol,
                                    f"diag_{symbol}_{cname}_x")
    else:
        cand = cprobe.vma_bytes(cfg, obj, symbol, addr, size,
                                f"diag_{symbol}_{cname}_x")
    print(f"{rec['address']} {symbol} size={size} leaf={rec['leaf']} "
          f"build={rec['semantic_build']} backend={rec['backend']}")
    nfail = 0
    for case, (regs, scratch, zero_ram) in enumerate(
            gen_cases(addr, cases)):
        o, oerr, _ = ae2._run_vma(orig, addr, regs, scratch, case,
                                  zero_ram=zero_ram)
        if o is None:
            print(f" case {case}: orig skipped ({oerr})")
            continue
        c, cerr, _ = ae2._run_vma(cand, addr, regs, scratch, case,
                                  zero_ram=zero_ram)
        if c is None:
            print(f" case {case}: cand skipped ({cerr})")
            nfail += 1
            continue
        oregs, osp, omem = o
        cregs, csp, cmem = c
        diffs = []
        for i in range(13):
            if oregs[i] != cregs[i]:
                diffs.append(f"r{i}: {oregs[i]:#010x} vs {cregs[i]:#010x}")
        if osp != csp:
            diffs.append(f"sp: {osp:#x} vs {csp:#x}")
        for key in sorted(set(omem) | set(cmem)):
            ob, cb = omem.get(key, b""), cmem.get(key, b"")
            if ob != cb:
                offs = [i for i in range(min(len(ob), len(cb)))
                        if ob[i] != cb[i]][:6]
                base = {"win_00000000": 0, "win_04000000": 0x04000000,
                        "win_10000000": 0x10000000,
                        "win_14000000": 0x14000000,
                        "win_20000000": 0x20000000}.get(key)
                det = []
                for i in offs:
                    a = f"{base + i:#010x}" if base is not None else \
                        f"off {i:#x}"
                    det.append(f"{a}: {ob[i]:#04x} vs {cb[i]:#04x}")
                diffs.append(f"mem {key}: " + ", ".join(det))
        if diffs:
            nfail += 1
            print(f" case {case} (fam {case % 3}, zero_ram={zero_ram}):")
            for d in diffs:
                print(f"    {d}")
    print(f"failing cases: {nfail}/{cases}")


if __name__ == "__main__":
    main()
