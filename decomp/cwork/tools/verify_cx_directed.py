#!/usr/bin/env python3
"""verify_cx_directed — Task CX directed re-run for 0x0825c4bc.

Batch 1 (Task CV) left exactly one block unexercised: 0x0825c4d0,
the return-3 block taken iff (a0 | a1) == 0. verify_band's coverage
families never set a0 == a1 == 0 (its directed sweep zeroes one
register at a time against scratch pointers in the others). This
script re-runs the adjudication with directed cases added:

  * 128-case VMA differential (ae2.semantic_check_vma, unchanged);
  * a directed differential over a0 == a1 == 0 variants (both zero,
    other registers swept over scratch pointers / small values /
    full-range values) comparing AAPCS-observable state;
  * block coverage over verify_band.coverage_cases PLUS the
    directed (0, 0, ...) cases.

Promotion rule (unchanged discipline): C-semantic only if the
128-case differential PASSes, the directed differential PASSes,
and block coverage is full. Output: adjudication-cx-0825c4bc.json.
Run with the decomp-tools venv python from decomp/.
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
import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)
_spec2 = importlib.util.spec_from_file_location("verify_band",
                                                HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec2)
_spec2.loader.exec_module(vb)

ADDR_S = "0x0825c4bc"
ADDR = int(ADDR_S, 16)
SIZE = 24
SYMBOL = "fn_0825c4bc"
SRC = DECOMP / "cwork/residue/fn_0825c4bc__0825c4bc.c"


def directed_cases():
    """(regs, zero_ram) with a0 == a1 == 0 in every case."""
    cases = []
    base = [ae2.VMA_SCRATCH + 0x100 + 4 * k for k in range(13)]
    cases.append(([0, 0] + base[2:], False))
    cases.append(([0] * 13, False))
    cases.append(([0] * 13, True))
    rng = random.Random(ADDR ^ 0xD12EC7)
    for _ in range(13):
        regs = [0, 0] + [rng.choice([0, 1, 7, 0xFFFFFFFF,
                                      ae2.VMA_SCRATCH + rng.randrange(0, 0x800) * 4])
                          for _ in range(11)]
        cases.append((regs, False))
    return cases


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    orig = img[ADDR - cprobe.FLASH_OF_RAW0: ADDR - cprobe.FLASH_OF_RAW0 + SIZE]
    cfg = dict(cprobe.COMPILERS["gcc13"])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    obj = cprobe.compile_obj(cfg, SRC, "-Os", f"cxdir_{SYMBOL}_gcc13")
    cand = cprobe.section_bytes(cfg, obj, SYMBOL, f"cxdir_{SYMBOL}_gcc13_x")

    verdict, detail = ae2.semantic_check_vma(orig, cand, ADDR, cases=128,
                                             returns_value=True)

    # directed differential on the a0 == a1 == 0 path
    dir_compared = 0
    dir_fail = None
    for idx, (regs, zero_ram) in enumerate(directed_cases()):
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(random.Random(idx * 31 + ADDR).randrange(256)
                  for _ in range(4096)) + b"\x00" * (0x10000 - 4096)
        o, oerr, _ = ae2._run_vma(orig, ADDR, regs, scratch, 1000 + idx,
                                  zero_ram=zero_ram)
        if o is None:
            dir_fail = f"directed case {idx}: original did not complete ({oerr})"
            break
        c, cerr, _ = ae2._run_vma(cand, ADDR, regs, scratch, 1000 + idx,
                                  zero_ram=zero_ram)
        if c is None:
            dir_fail = f"directed case {idx}: candidate did not complete ({cerr})"
            break
        dir_compared += 1
        o_mem = {k: v for k, v in o[2].items() if k != "stack"}
        c_mem = {k: v for k, v in c[2].items() if k != "stack"}
        cmp_regs = [0] + list(range(4, 12))
        if [i for i in cmp_regs if o[0][i] != c[0][i]] or o[1] != c[1] \
                or o_mem != c_mem:
            dir_fail = (f"directed case {idx}: observable state differs "
                        f"(orig r0=0x{o[0][0]:08X} cand r0=0x{c[0][0]:08X})")
            break
    dir_verdict = "PASS" if dir_fail is None and dir_compared >= 6 \
        else ("FAIL" if dir_fail else "INCONCLUSIVE")

    # coverage: verify_band families + directed cases
    orig_cov = vb.coverage_cases

    def cov_with_directed(addr):
        return orig_cov(addr) + directed_cases()
    vb.coverage_cases = cov_with_directed
    fn = gen_band.Func(ADDR, SIZE, md)
    covered, uncovered, completed = vb.block_coverage(fn, orig)
    vb.coverage_cases = orig_cov

    if verdict == "PASS" and dir_verdict == "PASS" and not uncovered:
        adj_text = "confirmed C-semantic"
    elif verdict != "PASS":
        adj_text = f"STAYS asm: extended differential {verdict}"
    elif dir_verdict != "PASS":
        adj_text = f"STAYS asm: directed differential {dir_verdict}: {dir_fail}"
    else:
        adj_text = ("STAYS asm: differentials PASS but blocks still "
                    f"unexercised: {[f'0x{b:08x}' for b in uncovered]}")
    adj = {"address": ADDR_S, "symbol": SYMBOL,
           "extended_verdict": verdict, "extended_detail": detail,
           "directed_verdict": dir_verdict,
           "directed_detail": dir_fail or
           f"{dir_compared} directed a0==a1==0 cases: registers + "
           "non-stack memory writes identical",
           "blocks_total": len(fn.blocks),
           "blocks_covered": len(covered),
           "blocks_uncovered": [f"0x{b:08x}" for b in uncovered],
           "coverage_cases_completed": completed,
           "adjudication": adj_text}
    out = {"adjudications": {ADDR_S: adj}}
    (DECOMP / "cwork/adjudication-cx-0825c4bc.json").write_text(
        json.dumps(out, indent=1))
    print(json.dumps(adj, indent=1))


if __name__ == "__main__":
    main()
