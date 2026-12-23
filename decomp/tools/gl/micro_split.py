#!/usr/bin/env python3
"""GL micro-split: where does one _run_vma call's ~130 ms go?
setup (Uc create + maps + image/RAM writes) vs emu_start vs snapshot,
plus a cProfile of one 128-case semantic_check_vma.
Run with the decomp-tools venv python."""
import cProfile
import io
import json
import pstats
import statistics
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import ae2_probe as ae2  # noqa: E402

ADDR = 0x081CB500
SIZE = 16
img = cprobe.IMAGE.read_bytes()
orig = img[ADDR - cprobe.FLASH_OF_RAW0: ADDR - cprobe.FLASH_OF_RAW0 + SIZE]
regs = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13]
scratch = bytes(4096) + b"\x00" * (0x10000 - 4096)


def med(fn, n=9):
    ts = []
    for _ in range(n):
        t0 = time.perf_counter()
        fn()
        ts.append(time.perf_counter() - t0)
    return statistics.median(ts)


out = {}
# full run (this function returns quickly; cap not the limit)
out["run_vma_full_s"] = med(lambda: ae2._run_vma(orig, ADDR, regs, scratch, 0))
# cap=0: full setup, emu_start returns at once, no snapshot
out["run_vma_cap0_setup_s"] = med(
    lambda: ae2._run_vma(orig, ADDR, regs, scratch, 0, cap=0))
# raw unicorn setup pieces
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS  # noqa: E402


def setup_only():
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(cprobe.FLASH_OF_RAW0, img)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_map(wbase, wsize)
        uc.mem_write(wbase, ae2._seeded_window(wbase, wsize, 0))
    uc.mem_map(ae2.VMA_STACK, 0x10000)
    uc.mem_map(ae2.VMA_SCRATCH, 0x10000)
    uc.mem_write(ae2.VMA_SCRATCH, scratch)
    uc.mem_map(ae2.VMA_SENTINEL, ae2.PAGE)
    return uc


out["raw_setup_s"] = med(setup_only)
uc = setup_only()
t0 = time.perf_counter()
for _ in range(9):
    uc.mem_read(ae2.VMA_SCRATCH, 0x10000)
    uc.mem_read(ae2.VMA_STACK + 0x4000, 0x4000)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_read(wbase, wsize)
out["snapshot_reads_s"] = (time.perf_counter() - t0) / 9

# a bigger function for emu-cost contrast: 0x081ca000 is reset (208 B) —
# use a mid-size promoted record instead: take 0x08263328 if present.
print(json.dumps(out, indent=1))

# cProfile of one full verify differential
pr = cProfile.Profile()
pr.enable()
ae2.semantic_check_vma(orig, orig, ADDR, cases=128)
pr.disable()
s = io.StringIO()
pstats.Stats(pr, stream=s).sort_stats("cumulative").print_stats(18)
print(s.getvalue()[:3500])
