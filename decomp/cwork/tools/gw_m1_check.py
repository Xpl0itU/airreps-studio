#!/usr/bin/env python3
"""gw_m1_check — Task GW (M1) semantics check for the
per-callsite call_model contract, Python reference vs the
ae2run daemon (binary pinned by AE2RUN_BIN).

A tiny assembled function calls one callee from two
callsites and gates on the return after each call
(site1 wants 0x42, site2 wants 0x24):

    push {lr}
    bl callee        @ site1
    cmp r0, #0x42
    bne fail
    bl callee        @ site2
    cmp r0, #0x24
    bne fail
    movs r0, #7      @ success block
    pop {pc}
fail:
    movs r0, #3
    pop {pc}

Under the per-site model {site1: [0x42], site2: [0x24]}
execution reaches the success block (r0=7, full block
coverage). Under the per-target model {callee: [0x42]}
the second gate fails (r0=3, success block unhit) — the
exact ambiguity GI §5 named M1. Checks:

  1. Python _run_vma direct snapshots: r0 == 7 under the
     site model, r0 == 3 under the target model.
  2. semantic_check_vma (Python) == semantic_check_vma_rs
     (daemon) — verdict AND detail — under the site model,
     the target model, and no model (backwards compat).
  3. verify_band._run_cov (Python) == run_cov_rs (daemon)
     hit sets under both models; the success block is hit
     under the site model and missed under the target
     model, on BOTH backends.

An old-contract daemon fails check 2/3 loudly (site keys
misparse), so this doubles as the serving-binary probe.
Run with the decomp-tools venv python, AE2RUN_BIN set to
the binary under test.
"""
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))

ADDR = 0x082FC18C
CALLEE = 0x08300000
TC = (DECOMP.parent.parent / "decomp-tools" /
      "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
      "bin")

SRC = """
    .thumb
    .syntax unified
    .global f
f:
    push {lr}
    bl callee
    cmp r0, #0x42
    bne fail
    bl callee
    cmp r0, #0x24
    bne fail
    movs r0, #7
    pop {pc}
fail:
    movs r0, #3
    pop {pc}
    .equ callee, 0x08300000
"""


def build_fn():
    d = Path(tempfile.mkdtemp(prefix="gw-m1-"))
    (d / "f.s").write_text(SRC)
    subprocess.run([str(TC / "arm-none-eabi-as"), "-o",
                    str(d / "f.o"), str(d / "f.s")], check=True)
    subprocess.run([str(TC / "arm-none-eabi-ld"),
                    f"-Ttext={ADDR:#x}", "-o", str(d / "f.elf"),
                    str(d / "f.o")], check=True)
    subprocess.run([str(TC / "arm-none-eabi-objcopy"), "-O",
                    "binary", str(d / "f.elf"), str(d / "f.bin")],
                   check=True)
    dump = subprocess.run([str(TC / "arm-none-eabi-objdump"),
                           "-d", str(d / "f.elf")],
                          check=True, capture_output=True,
                          text=True).stdout
    sites = []
    succ = None
    for line in dump.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(?:[0-9a-f]{4}\s+)+"
                     r"bl\s+([0-9a-fx]+)", line)
        if m and int(m.group(2), 16) == CALLEE:
            sites.append(int(m.group(1), 16))
        m2 = re.match(r"\s*([0-9a-f]+):\s+(?:[0-9a-f]{4}\s+)+"
                      r"movs\s+r0, #7", line)
        if m2:
            succ = int(m2.group(1), 16)
    code = (d / "f.bin").read_bytes()
    assert len(sites) == 2, sites
    assert succ is not None
    return code, sites, succ


def main():
    import ae2_probe as ae2
    import verify_band as vb
    from ae2run_client import semantic_check_vma_rs
    from ae2run_cover import run_cov_rs

    code, sites, succ = build_fn()
    s1, s2 = sites
    print(f"function {len(code)} bytes at {ADDR:#x}; "
          f"callsites {s1:#x}, {s2:#x}; success @{succ:#x}")
    m_site = {f"site:0x{s1:08x}": [0x42],
              f"site:0x{s2:08x}": [0x24]}
    m_tgt = {CALLEE: [0x42]}
    regs0 = [0] * 13
    scratch = b"\x00" * 0x10000
    fails = []

    # 1. Python direct snapshots
    for name, model, want in (("site", m_site, 7),
                              ("target", m_tgt, 3)):
        o, err, _ = ae2._run_vma(code, ADDR, regs0, scratch, 0,
                                 zero_ram=True, call_model=model)
        got = None if o is None else o[0][0]
        ok = got == want
        print(f"[1] python _run_vma {name}: r0={got} "
              f"(want {want}) {'OK' if ok else 'MISMATCH'}")
        if not ok:
            fails.append(f"python-direct-{name}")

    # 2. semantic agreement, three models
    for name, model in (("site", m_site), ("target", m_tgt),
                        ("none", None)):
        pv, pd = ae2.semantic_check_vma(code, code, ADDR, cases=8,
                                        call_model=model)
        rv, rd = semantic_check_vma_rs(code, code, ADDR, cases=8,
                                       call_model=model)
        ok = (pv, pd) == (rv, rd)
        print(f"[2] semantic {name}: py={pv} rs={rv} "
              f"detail-equal={pd == rd} "
              f"{'OK' if ok else 'MISMATCH'}")
        if not ok:
            print(f"    py detail: {pd}")
            print(f"    rs detail: {rd}")
            fails.append(f"semantic-{name}")

    # 3. coverage agreement + behavioural split
    for name, model in (("site", m_site), ("target", m_tgt)):
        hit = set()
        done = vb._run_cov(code, ADDR, regs0, scratch, 0, True,
                           hit, call_model=model)
        rdone, rhit = run_cov_rs(code, ADDR, regs0, scratch, 0,
                                 True, call_model=model)
        ok = hit == rhit and done == rdone
        print(f"[3] cover {name}: py hits={len(hit)} "
              f"rs hits={len(rhit)} equal={hit == rhit} "
              f"done py={done} rs={rdone} "
              f"success-hit py={succ in hit} rs={succ in rhit} "
              f"{'OK' if ok else 'MISMATCH'}")
        if not ok:
            fails.append(f"cover-{name}")
        if name == "site" and succ not in hit:
            fails.append("cover-site-success-missing")
        if name == "target" and succ in hit:
            fails.append("cover-target-success-present")

    # 4. Translation: a recompiled candidate whose
    # callsites sit at DIFFERENT addresses than the
    # original's. Under the site model + translation the
    # pair must PASS on both backends; with translation
    # off it must FAIL (the mismatched-environment shape
    # GW's first pool run convicted).
    import ft_formed as ft
    cand = build_c_cand()
    regs = [0] * 13
    scratch = b"\x00" * 0x10000
    for name, chain0, want in (
            ("daemon, translate on", False, "pass"),
            ("python, translate on", True, "pass"),
            ("daemon, translate OFF (control)", False,
             "fail")):
        ft.M1_TRANSLATE = "OFF" not in name
        if chain0:
            os.environ["AE2RUN_CHAIN"] = "0"
            os.environ["AE2RUN_GROUND_TRUTH"] = "1"
        else:
            os.environ.pop("AE2RUN_CHAIN", None)
        st, det = ft.run_case(code, cand, ADDR, regs, scratch,
                              None, 0, call_model=m_site)
        ok = st == want
        print(f"[4] pair {name}: status={st} (want {want}) "
              f"{'OK' if ok else 'MISMATCH'}")
        if not ok:
            print(f"    detail: {det}")
            fails.append(f"translate-{name}")
    ft.M1_TRANSLATE = True
    os.environ.pop("AE2RUN_CHAIN", None)

    # 5. Translation unit check, incl. the cache
    # regression GW's second pool run convicted: two
    # different models over the same (orig, cand) pair,
    # translated back to back, must each map their own
    # site keys (an earlier build cached the first
    # translation and replayed it for every later case).
    o_sites = ft._span_callsites(code, ADDR)[CALLEE]
    c_sites = ft._span_callsites(cand, ADDR)[CALLEE]
    m_a = {f"site:0x{o_sites[0]:08x}": [0x42],
           f"site:0x{o_sites[1]:08x}": [0x24]}
    m_b = {f"site:0x{o_sites[0]:08x}": [0x24]}
    t_a = ft._translate_model(m_a, code, cand, ADDR)
    t_b = ft._translate_model(m_b, code, cand, ADDR)
    want_a = {f"site:0x{c_sites[0]:08x}": [0x42],
              f"site:0x{c_sites[1]:08x}": [0x24]}
    want_b = {f"site:0x{c_sites[0]:08x}": [0x24]}
    ok = t_a == want_a and t_b == want_b
    print(f"[5] translate unit + cache regression: "
          f"{'OK' if ok else 'MISMATCH'}")
    if not ok:
        print(f"    t_a={t_a} want {want_a}")
        print(f"    t_b={t_b} want {want_b}")
        fails.append("translate-unit")

    print("RESULT:", "FAIL " + ",".join(fails) if fails
          else "ALL OK")
    return 1 if fails else 0


C_SRC = """
extern unsigned callee(void);
unsigned f(void) {
    if (callee() != 0x42) return 3;
    if (callee() != 0x24) return 3;
    return 7;
}
"""


def build_c_cand():
    d = Path(tempfile.mkdtemp(prefix="gw-m1-c-"))
    (d / "f.c").write_text(C_SRC)
    gcc = TC / "arm-none-eabi-gcc"
    subprocess.run([str(gcc), "-mcpu=cortex-m4", "-mthumb",
                    "-O0", "-c", "-o", str(d / "f.o"),
                    str(d / "f.c")], check=True)
    subprocess.run([str(TC / "arm-none-eabi-ld"),
                    f"-Ttext={ADDR:#x}",
                    f"--defsym", f"callee={CALLEE:#x}",
                    "-o", str(d / "f.elf"), str(d / "f.o")],
                   check=True)
    subprocess.run([str(TC / "arm-none-eabi-objcopy"), "-O",
                    "binary", "--only-section=.text",
                    str(d / "f.elf"), str(d / "f.bin")],
                   check=True)
    return (d / "f.bin").read_bytes()


if __name__ == "__main__":
    sys.exit(main())
