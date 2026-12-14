#!/usr/bin/env python3
"""boot_ce_a644 — dedicated proof driver for 0x0800A644 (Task CE).

The 22-case TBB dispatch defeats the generic block model
(cfg_blocks cannot resolve TBB), so this driver proves it
directly under bootregion_probe's call-stubbing runner (the
function is a leaf; the stub model degenerates to the plain
differential at the real VMA):

  * byte tier via the standard ladder (bootregion_probe.probe);
  * semantic tier: directed cases sweeping the selector r0 over
    0..40 under several seed variants of the MMIO/RAM contents,
    plus the runner's standard case families; coverage is
    measured as hit coverage of the 22 extracted TBB case-entry
    addresses plus the default entry (0x0800A73A) — the honest
    coverage unit for a jump-table dispatch.

Emits a results fragment JSON in the probe's result shape.
Run with the decomp-tools venv python.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import bootregion_probe as bp  # noqa: E402

ADDR = 0x0800A644
SIZE = 280
CASE_ENTRIES = [0x800A662, 0x800A66E, 0x800A67A, 0x800A686, 0x800A692,
                0x800A69A, 0x800A6A6, 0x800A6AE, 0x800A6B6, 0x800A6BE,
                0x800A6C6, 0x800A6D2, 0x800A6DA, 0x800A6E6, 0x800A6F2,
                0x800A6FA, 0x800A706, 0x800A70E, 0x800A716, 0x800A71E,
                0x800A726, 0x800A72E]
DEFAULT_ENTRY = 0x800A73A


def main():
    baseline = bp.BASELINE.read_bytes()
    orig = baseline[ADDR - 0x08000000: ADDR - 0x08000000 + SIZE]
    fn = {"address": f"{ADDR:#x}", "symbol": "boot_0800a644",
          "source": "cwork/boot-ce/boot_0800a644.c", "size": SIZE,
          "leaf": True}
    res = bp.probe(fn, ["gcc13", "gcc15", "llvm-et"], False, baseline)
    out = {"address": fn["address"], "symbol": fn["symbol"],
           "size": SIZE, "leaf": True, "compilers": res["compilers"]}
    if res["tier"] == "C-byte":
        out["tier"] = "C-byte"
        out["byte_pass"] = res["byte_pass"]
        print(json.dumps(out, indent=1))
        return 0
    # semantic: rebuild the gcc13 -Os candidate in VMA mode
    cfg = bp.COMPILERS["gcc13"]
    obj = bp.compile_obj(cfg, DECOMP / fn["source"], "-Os",
                         "boot_0800a644_gcc13")
    cand = bp.vma_bytes(cfg, obj, "boot_0800a644", ADDR,
                        "boot_0800a644_gcc13")
    hit = set()
    compared = skipped = 0
    cases = []
    for seed in (1, 2, 3):
        for sel in range(0, 41):
            regs = [sel] + [0] * 12
            cases.append((regs, seed * 1000 + sel))
    cases += bp._stub_cases(ADDR)
    verdict, detail = None, None
    for regs, seed in cases:
        o, _ = bp._run_stubbed(orig, ADDR, baseline, regs, seed,
                               frozenset(), None, hit)
        if o is None:
            skipped += 1
            continue
        c, cerr = bp._run_stubbed(cand, ADDR, baseline, regs, seed,
                                  frozenset(), None)
        if c is None:
            verdict, detail = "INCONCLUSIVE", \
                f"candidate {cerr} where original completed"
            break
        compared += 1
        why = bp._stub_compare(o, c, True)
        if why:
            verdict, detail = "FAIL", \
                f"selector {regs[0]}: {why} (orig r0=0x{o[0][0]:08X} " \
                f"cand r0=0x{c[0][0]:08X})"
            break
    cov_entries = [e for e in CASE_ENTRIES if e in hit]
    cov = {"case_entries_total": len(CASE_ENTRIES),
           "case_entries_hit": len(cov_entries),
           "default_hit": DEFAULT_ENTRY in hit}
    if verdict is None:
        if len(cov_entries) == len(CASE_ENTRIES) and cov["default_hit"]:
            verdict = "PASS"
            detail = (f"{compared} cases ({skipped} skipped): selector "
                      f"sweep 0..40 x3 seeds + standard families; "
                      f"AAPCS registers + non-stack memory identical; "
                      f"coverage 22/22 TBB case entries + default path")
        else:
            verdict = "INCONCLUSIVE"
            detail = (f"differential agrees on {compared} cases but "
                      f"case-entry coverage is "
                      f"{len(cov_entries)}/22, default hit: "
                      f"{cov['default_hit']}")
    out["tier"] = "C-semantic" if verdict == "PASS" else "asm"
    out["semantic"] = {"verdict": verdict, "detail": detail,
                       "candidate": "gcc13@-Os", "coverage": cov}
    print(json.dumps(out, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
