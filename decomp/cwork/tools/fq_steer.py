#!/usr/bin/env python3
"""fq_steer — Task FQ steering for coverage-partial winners.

For a record whose verify_band adjudication is a semantic PASS
with a few unexercised blocks: search a directed input grid
(argument-register small values x scratch pointers) for cases
that complete on the original AND hit each uncovered block,
then strict-compare orig vs cand on every found case (the
semantic_check_vma observable set: return + callee-saved
registers, SP, non-stack memory). Emits a verify_band-format
adjudication: "confirmed C-semantic" only if the 128-case
extended check PASSes, every block is covered by the standard
case set plus the steered cases, and every steered case
compares equal. No models, no relaxations.

Usage: fq_steer.py --merged results.json --addr 0x...
       --out adjudication-fq-steer.json
Run with the decomp-tools venv python.

Task JR (JH item U3 closure): the extended check and the
steered strict compares originally ran on the Python
runner (ae2.semantic_check_vma / ae2._run_vma)
unconditionally — Python adjudication, banned outside
declared ground-truth harnesses (maintainer directive
2026-12-25, Task GV). Now the extended check routes
through the ae2run daemon (semantic_check_vma_rs) in
daemon mode, and strict_compare — which needs the raw
per-case register/memory state no daemon job exposes —
refuses in daemon mode with a clear error. Both Python
paths remain available in declared ground-truth mode
(AE2RUN_CHAIN=0 with AE2RUN_GROUND_TRUTH=1).
"""
import argparse
import importlib.util
import itertools
import json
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
_spec_vb = importlib.util.spec_from_file_location(
    "verify_band", HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec_vb)
_spec_vb.loader.exec_module(vb)

IMAGE = cprobe.IMAGE
FLASH_OF_RAW0 = cprobe.FLASH_OF_RAW0
SCRATCH = ae2.VMA_SCRATCH


def strict_compare(orig, cand, addr, regs, scratch, case,
                   returns_value):
    # Task JR (JH item U3): this compare executes the
    # Python runner (ae2._run_vma) on both sides. No
    # daemon job returns the raw run state it compares,
    # so in daemon mode it refuses — the steered
    # adjudication is never produced by Python. Declared
    # ground-truth mode (vb._rs_enabled() False) keeps it.
    if vb._rs_enabled():
        raise RuntimeError(
            "fq_steer.strict_compare: refused -- this "
            "compare runs the Python runner (ae2._run_vma) "
            "and would adjudicate the steered cases; "
            "Python adjudication is banned in daemon mode "
            "(maintainer directive 2026-12-25, Task GV; "
            "Task JR closure of JH item U3). Declared "
            "ground-truth harnesses set AE2RUN_CHAIN=0 with "
            "AE2RUN_GROUND_TRUTH=1.")
    o, oerr, _ = ae2._run_vma(orig, addr, regs, scratch, case)
    if o is None:
        return None  # original does not complete: not a case
    c, cerr, _ = ae2._run_vma(cand, addr, regs, scratch, case)
    if c is None:
        return f"candidate {cerr} where original completed"
    cmp_regs = ([0] if returns_value else []) + list(range(4, 12))
    diffs = [i for i in cmp_regs if o[0][i] != c[0][i]]
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    if diffs:
        return f"r{diffs[0]} differs (orig 0x{o[0][diffs[0]]:08X} " \
               f"cand 0x{c[0][diffs[0]]:08X})"
    if o[1] != c[1]:
        return "sp differs"
    if o_mem != c_mem:
        keys = [k for k in o_mem if o_mem.get(k) != c_mem.get(k)]
        return f"memory writes differ ({keys[:2]})"
    return ""  # compares equal


def directed_grid():
    """(regs) candidates: scratch-pointer base with one or two
    argument registers swept over small values."""
    base = [SCRATCH + 0x100 + 4 * k for k in range(4)] + [0] * 9
    vals = [0, 1, 2, 3, 4, 5, 6, 7, 8, 12, 16, 32]
    seen = set()
    for r in range(4):
        for v in vals:
            regs = list(base)
            regs[r] = v
            t = tuple(regs)
            if t not in seen:
                seen.add(t)
                yield regs
    for ra, rb in itertools.combinations(range(4), 2):
        for va, vb_ in itertools.product(vals, repeat=2):
            regs = list(base)
            regs[ra] = va
            regs[rb] = vb_
            t = tuple(regs)
            if t not in seen:
                seen.add(t)
                yield regs
    # zero-base variant (all argument regs small/zero)
    for r in range(4):
        for v in vals:
            regs = [0] * 13
            regs[r] = v
            t = tuple(regs)
            if t not in seen:
                seen.add(t)
                yield regs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--merged", required=True)
    ap.add_argument("--addr", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    merged = json.loads((DECOMP / args.merged).read_text())
    rec = merged["functions"][args.addr]
    addr = int(args.addr, 16)
    size = rec["size"]
    img = IMAGE.read_bytes()
    orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
    src = Path(rec["source"])
    if not src.is_absolute():
        src = DECOMP / src
    cname, opt = rec["semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    symbol = rec["symbol"]
    fp_rec = bool(rec.get("fp_hard"))
    obj = cprobe.compile_obj(
        cfg, src, opt, f"steer_{symbol}_{cname}",
        flags=(["-mfloat-abi=hard" if f == "-mfloat-abi=soft"
                else f for f in cprobe.CPU_FLAGS]
               if fp_rec else None))
    cand = cprobe.section_bytes(cfg, obj, symbol,
                                f"steer_{symbol}_{cname}_x")
    if rec.get("leaf", True):
        # Task GH: the section_bytes build carries no
        # relocations — every ext_ call in it is a
        # branch-to-self placeholder and the candidate loops
        # there (RESULTS-GH §1). When the object carries
        # undefined symbols, steer against the same object
        # linked at the real VMA (cprobe.linked_bytes).
        try:
            if cprobe.undefined_symbols(cfg, obj):
                cand = cprobe.linked_bytes(
                    cfg, obj, symbol, addr,
                    f"steer_{symbol}_{cname}")
        except RuntimeError:
            pass
    rv = rec.get("returns_value", True)
    if vb._rs_enabled():
        # Task JR (JH item U3): the extended check runs in
        # the ae2run daemon; the Python twin below is the
        # ground-truth reference for declared harnesses.
        sys.path.insert(0, str(DECOMP / "tools" / "gl"))
        from ae2run_client import semantic_check_vma_rs
        verdict, detail = semantic_check_vma_rs(
            orig, cand, addr, cases=128, returns_value=rv,
            observe_s0=fp_rec)
    else:
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128, returns_value=rv,
            observe_s0=fp_rec)
    fn = gen_band.Func(addr, size, md)
    covered, uncovered, completed = vb.block_coverage(fn, orig)
    total = len(fn.blocks)
    steered = {}
    failures = []
    if verdict == "PASS" and uncovered:
        want = set(uncovered)
        scratch = bytes(4096) + b"\x00" * (0x10000 - 4096)
        import random
        rng = random.Random(addr ^ 0x57EE0)
        scratch = bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        for gi, regs in enumerate(directed_grid()):
            if not want:
                break
            hit = set()
            done = vb._run_cov(orig, addr, regs, scratch, 10000 + gi,
                               False, hit)
            if not done:
                continue
            got = [b for b in want
                   if any(b <= h < fn.blocks[b][-1].address +
                          fn.blocks[b][-1].size for h in hit)]
            if not got:
                continue
            cmp_res = strict_compare(orig, cand, addr, regs,
                                     scratch, 10000 + gi, rv)
            if cmp_res is None:
                continue
            if cmp_res:
                failures.append((got, cmp_res))
                continue
            for b in got:
                steered[b] = {"regs": [hex(x) for x in regs[:4]],
                              "case": 10000 + gi}
                want.discard(b)
        uncovered = sorted(want)
    adj = {"address": args.addr, "symbol": symbol,
           "extended_verdict": verdict,
           "extended_detail": detail,
           "blocks_total": total,
           "blocks_covered": total - len(uncovered),
           "blocks_uncovered": [f"0x{b:08x}" for b in uncovered],
           "coverage_cases_completed": completed,
           "steered_blocks": {f"0x{b:08x}": v
                              for b, v in steered.items()},
           "steer_failures": failures}
    if verdict == "PASS" and not uncovered and not failures:
        adj["adjudication"] = (
            "confirmed C-semantic (FQ steering: directed cases "
            "covered the remaining blocks, all strict-compared "
            "equal)")
    elif verdict == "PASS":
        adj["adjudication"] = (
            "DOWNGRADED to asm: semantic PASS but "
            f"{len(uncovered)}/{total} basic blocks unexercised "
            "after FQ steering")
    else:
        adj["adjudication"] = (
            f"DOWNGRADED to asm: extended differential {verdict}")
    outp = DECOMP / args.out
    out = {}
    if outp.exists():
        out = json.loads(outp.read_text()).get("adjudications", {})
    out[args.addr] = adj
    outp.write_text(json.dumps({"adjudications": out}, indent=1))
    print(f"{args.addr}: {adj['adjudication']} "
          f"(blocks {adj['blocks_covered']}/{total}, "
          f"steered {len(steered)})", flush=True)


if __name__ == "__main__":
    main()
