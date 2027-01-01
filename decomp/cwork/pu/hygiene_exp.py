#!/usr/bin/env python3
"""PU-P1-W3 hygiene experiments on the chain's Python Unicorn (venv 2.1.4).

(b) TB-cache: fresh-instance pattern (harness) vs instance-reuse pattern,
    plus ctl_remove_cache control.
(c) Exec-page store tax: store-heavy Thumb loop, data region mapped
    UC_PROT_ALL vs UC_PROT_READ|UC_PROT_WRITE, interleaved, medians.
Run: decomp-tools venv python hygiene_exp.py
"""
import statistics
import struct
import time

from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                     UC_PROT_ALL, UC_PROT_READ, UC_PROT_WRITE, UC_PROT_EXEC)
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_SP, UC_ARM_REG_LR

CODE = 0x10000000
SENT = 0x0000FFF0
DATA = 0x20000000

MOVS_R0_1 = struct.pack("<HH", 0x2001, 0x4770)  # movs r0,#1 ; bx lr
MOVS_R0_2 = struct.pack("<HH", 0x2002, 0x4770)  # movs r0,#2 ; bx lr


def fresh_uc(code):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(CODE, 0x10000)
    uc.mem_write(CODE, code)
    uc.reg_write(UC_ARM_REG_LR, SENT | 1)
    return uc


def run(uc):
    uc.emu_start(CODE | 1, SENT, count=100)
    return uc.reg_read(UC_ARM_REG_R0)


def exp_b():
    out = {}
    # Pattern A: harness pattern — fresh instance, write before first run.
    out["fresh_r0"] = run(fresh_uc(MOVS_R0_1))
    # Pattern B: reuse — execute, host-write new code into translated range, re-run.
    uc = fresh_uc(MOVS_R0_1)
    first = run(uc)
    uc.mem_write(CODE, MOVS_R0_2)
    second = run(uc)
    out["reuse_first_r0"] = first
    out["reuse_second_r0_after_host_write"] = second
    out["stale_reproduced"] = (second == 1)
    # Control: same reuse + ctl_remove_cache over the written range.
    uc = fresh_uc(MOVS_R0_1)
    run(uc)
    uc.mem_write(CODE, MOVS_R0_2)
    uc.ctl_remove_cache(CODE, CODE + 4)
    out["reuse_second_r0_after_remove_cache"] = run(uc)
    return out


# store loop: str r3,[r1] ; subs r0,#1 ; bne loop ; bx lr
STORE_LOOP = struct.pack("<HHHH", 0x600B, 0x3801, 0xD1FD, 0x4770)
ITERS = 5_000_000


def bench(prot, reps=5):
    times = []
    for _ in range(reps):
        uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        uc.mem_map(CODE, 0x10000)  # code region: EXEC in both arms
        uc.mem_write(CODE, STORE_LOOP)
        uc.mem_map(DATA, 0x10000, prot)
        uc.reg_write(UC_ARM_REG_R0, ITERS)
        uc.reg_write(UC_ARM_REG_R1, DATA)
        uc.reg_write(UC_ARM_REG_SP, DATA + 0x8000)
        uc.reg_write(UC_ARM_REG_LR, SENT | 1)
        t0 = time.perf_counter()
        uc.emu_start(CODE | 1, SENT, count=ITERS * 3 + 10)
        times.append(time.perf_counter() - t0)
        assert uc.reg_read(UC_ARM_REG_R0) == 0
    return statistics.median(times), times


def exp_c():
    series = {"ALL": [], "RW": []}
    for _ in range(7):
        for name, prot in (("ALL", UC_PROT_ALL),
                           ("RW", UC_PROT_READ | UC_PROT_WRITE)):
            m, _ = bench(prot, reps=1)
            series[name].append(m)
    return {k: (statistics.median(v), min(v), v) for k, v in series.items()}


# walking-store loop: str r3,[r1] ; adds r1,#4 ; subs r0,#1 ; bne ; bx lr
# (each store touches a fresh word; 300k stores span 1.2 MB of data region)
WALK_LOOP = struct.pack("<HHHHH", 0x600B, 0x3104, 0x3801, 0xD1FC, 0x4770)
WALK_ITERS = 2_000_000


def bench_walk(prot):
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    uc.mem_map(CODE, 0x10000)
    uc.mem_write(CODE, WALK_LOOP)
    uc.mem_map(DATA, 0x800000, prot)
    uc.reg_write(UC_ARM_REG_R0, WALK_ITERS)
    uc.reg_write(UC_ARM_REG_R1, DATA)
    uc.reg_write(UC_ARM_REG_LR, SENT | 1)
    t0 = time.perf_counter()
    uc.emu_start(CODE | 1, SENT, count=WALK_ITERS * 4 + 10)
    dt = time.perf_counter() - t0
    assert uc.reg_read(UC_ARM_REG_R0) == 0
    return dt


def exp_c2():
    series = {"ALL": [], "RW": []}
    for _ in range(7):
        series["ALL"].append(bench_walk(UC_PROT_ALL))
        series["RW"].append(bench_walk(UC_PROT_READ | UC_PROT_WRITE))
    return {k: (statistics.median(v), min(v), v) for k, v in series.items()}


if __name__ == "__main__":
    import unicorn
    print("uc_version:", unicorn.uc_version(), "binding:", unicorn.__version__)
    print("B:", exp_b())
    c = exp_c()
    for k, (med, mn, all_t) in c.items():
        print(f"C1 same-addr {k}: median {med:.4f}s min {mn:.4f}s runs {[round(t,4) for t in all_t]}")
    print(f"C1 ratio ALL/RW: median {c['ALL'][0]/c['RW'][0]:.2f}x min {c['ALL'][1]/c['RW'][1]:.2f}x")
    c2 = exp_c2()
    for k, (med, mn, all_t) in c2.items():
        print(f"C2 walking {k}: median {med:.4f}s min {mn:.4f}s runs {[round(t,4) for t in all_t]}")
    print(f"C2 ratio ALL/RW: median {c2['ALL'][0]/c2['RW'][0]:.2f}x min {c2['ALL'][1]/c2['RW'][1]:.2f}x")
