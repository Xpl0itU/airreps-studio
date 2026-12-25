#!/usr/bin/env python3
"""GM iteration 1 (cover) — A/B parity + benchmark.

Parity: for every ground-truth record, run the daemon cover
job over the same 128 coverage cases and compare per-case
(completed, hit set) and the aggregate (covered, uncovered,
completed) against the Python _run_cov ground truth exactly.
Then variant parity on 3 records: lo / pokes / call_model
shapes (verify_dn and formed-chain joint-steering call
shapes) against direct Python _run_cov calls.

Benchmark (--bench): 6 records x 3 repeats, Python
block_coverage vs block_coverage_rs, medians.

Outputs: decomp/tools/gm/cover-parity.json
Run with the decomp-tools venv python.
"""
import json
import random
import statistics
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import verify_band as vb  # noqa: E402
import ae2run_cover as rc  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

import os as _os
# Gate harness (Task GV): the Python runners are the
# ground-truth reference for this harness's comparisons,
# so it self-declares ground-truth mode -- the only mode
# in which the chain modules will run Python (adjudication
# on them is banned; see verify_band._rs_enabled).
_os.environ.setdefault("AE2RUN_CHAIN", "0")
_os.environ.setdefault("AE2RUN_GROUND_TRUTH", "1")


GT = json.loads((HERE / "cover-groundtruth.json").read_text())


def scratch_for(addr, idx, zero_ram):
    rng = random.Random(idx * 7919 + addr)
    return b"\x00" * 0x10000 if zero_ram else \
        bytes(rng.randrange(256) for _ in range(4096)) + \
        b"\x00" * (0x10000 - 4096)


def parity():
    img = cprobe.IMAGE.read_bytes()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    bad = []
    total_cases = 0
    for addr_s, rec in sorted(GT.items()):
        addr = int(addr_s, 16)
        size = rec["size"]
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + size]
        cases = []
        for idx, (regs, zero_ram) in enumerate(vb.coverage_cases(addr)):
            cases.append({"regs": regs, "zero_ram": zero_ram,
                          "seed": idx,
                          "scratch_seed": idx * 7919 + addr})
        got = rc.cover_batch(orig, addr, cases)
        exp = rec["per_case"]
        assert len(got) == len(exp), addr_s
        for idx, ((done, hits), e) in enumerate(zip(got, exp)):
            total_cases += 1
            if done != e["completed"] or hits != set(e["hits"]):
                bad.append({"addr": addr_s, "case": idx,
                            "py_completed": e["completed"],
                            "rs_completed": done,
                            "py_hits": e["hits"],
                            "rs_hits": sorted(hits)})
        fn = gen_band.Func(addr, size, md)
        cov, unc, comp = rc.block_coverage_rs(fn, orig)
        if cov != rec["covered"] or unc != rec["uncovered"] or \
                comp != rec["completed"]:
            bad.append({"addr": addr_s, "case": "aggregate",
                        "py": [rec["covered"], rec["uncovered"],
                               rec["completed"]],
                        "rs": [cov, unc, comp]})
        print(f"{addr_s}: parity {'OK' if not bad else 'FAIL'} "
              f"(blocks {len(rec['covered'])}/{rec['blocks_total']})",
              flush=True)
    print(f"records {len(GT)}, cases {total_cases}, "
          f"mismatches {len(bad)}")
    return bad, total_cases


def variant_parity():
    img = cprobe.IMAGE.read_bytes()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    bad = []
    checked = 0
    picks = sorted(GT)[:3]
    for addr_s in picks:
        addr = int(addr_s, 16)
        size = GT[addr_s]["size"]
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + size]
        fn = gen_band.Func(addr, size, md)
        callees = sorted(fn.ext_calls)
        cm = {}
        if callees:
            cm[callees[0]] = [0, 1, {"ret": 7,
                                     "writes": [[0, 0, b"\xaa\xbb"]],
                                     "abs_writes": []}]
        cm["indirect"] = [3]
        variants = [
            ("lo", {"lo": addr - 0x40}),
            ("pokes", {"pokes": {vb.VMA_SCRATCH + 0x200:
                                 b"\x01\x02\x03\x04",
                                 0x04000100: b"\x05\x06\x07\x08"}}),
            ("call_model", {"call_model": cm}),
        ]
        for vname, kw in variants:
            for idx, (regs, zero_ram) in enumerate(
                    vb.coverage_cases(addr)[:16]):
                scratch = scratch_for(addr, idx, zero_ram)
                hit = set()
                done_py = vb._run_cov(orig, addr, regs, scratch,
                                      idx, zero_ram, hit, **kw)
                done_rs, hits_rs = rc.run_cov_rs(
                    orig, addr, regs, scratch, idx, zero_ram, **kw)
                checked += 1
                if bool(done_py) != done_rs or hit != hits_rs:
                    bad.append({"addr": addr_s, "variant": vname,
                                "case": idx,
                                "py": [bool(done_py), sorted(hit)],
                                "rs": [done_rs, sorted(hits_rs)]})
        print(f"{addr_s}: variant parity done", flush=True)
    print(f"variant cases {checked}, mismatches {len(bad)}")
    return bad, checked


def bench():
    img = cprobe.IMAGE.read_bytes()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    rows = []
    for addr_s in sorted(GT)[:6]:
        addr = int(addr_s, 16)
        size = GT[addr_s]["size"]
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + size]
        fn = gen_band.Func(addr, size, md)
        py_t, rs_t = [], []
        for _ in range(3):
            t0 = time.perf_counter()
            vb.block_coverage(fn, orig)
            py_t.append(time.perf_counter() - t0)
            t0 = time.perf_counter()
            rc.block_coverage_rs(fn, orig)
            rs_t.append(time.perf_counter() - t0)
        rows.append({"addr": addr_s, "size": size,
                     "python_s": statistics.median(py_t),
                     "rust_s": statistics.median(rs_t),
                     "speedup": statistics.median(py_t) /
                     statistics.median(rs_t)})
        print(f"{addr_s}: py {rows[-1]['python_s']:.1f}s "
              f"rs {rows[-1]['rust_s']:.2f}s "
              f"{rows[-1]['speedup']:.1f}x", flush=True)
    return rows


if __name__ == "__main__":
    out = {}
    if "--bench" in sys.argv:
        out["bench"] = bench()
    else:
        bad, n = parity()
        vbad, vn = variant_parity()
        out = {"records": len(GT), "cases": n, "mismatches": bad,
               "variant_cases": vn, "variant_mismatches": vbad}
    (HERE / "cover-parity.json").write_text(json.dumps(out, indent=1))
    print(json.dumps({k: (len(v) if isinstance(v, list) else v)
                      for k, v in out.items()}, indent=1))
