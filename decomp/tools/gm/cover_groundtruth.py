#!/usr/bin/env python3
"""GM iteration 1 (cover) — Python ground truth + baseline timing.

For each sampled record: run verify_band._run_cov per coverage
case with a fresh hit set (per-case completed + hits), then
verify_band.block_coverage itself (aggregate + wall time).
Asserts the per-case union reproduces the aggregate exactly.

Sample: records with recorded coverage outcomes in past
verify_band adjudications (full-coverage and downgraded
classes) + a ledger size spread. Sizes from decomp/ledger.json.

Output: decomp/tools/gm/cover-groundtruth.json
Run with the decomp-tools venv python.
"""
import json
import random
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import verify_band as vb  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

import os as _os
# Gate harness (Task GV): the Python runners are the
# ground-truth reference for this harness's comparisons,
# so it self-declares ground-truth mode -- the only mode
# in which the chain modules will run Python (adjudication
# on them is banned; see verify_band._rs_enabled).
_os.environ.setdefault("AE2RUN_CHAIN", "0")
_os.environ.setdefault("AE2RUN_GROUND_TRUTH", "1")



def pick_sample():
    led = json.loads((DECOMP / "ledger.json").read_text())
    by_addr = {}
    for f in ("adjudication-band2.json", "adjudication-band3.json"):
        d = json.loads((CWORK / f).read_text())
        for a, adj in d.get("adjudications", {}).items():
            if adj.get("blocks_total", 0) >= 3:
                by_addr[a] = adj
    full = [a for a, adj in by_addr.items()
            if not adj.get("blocks_uncovered")]
    down = [a for a, adj in by_addr.items()
            if adj.get("blocks_uncovered")]
    rng = random.Random(0x6D)
    rng.shuffle(full)
    rng.shuffle(down)
    picked = {}
    for a in full[:16]:
        picked[a] = "recorded-full"
    for a in down[:16]:
        picked[a] = "recorded-downgrade"
    # ledger size spread among in-C records not already picked
    inc = [(a, r["size"]) for a, r in led.items()
           if isinstance(r.get("c_conversion"), dict)
           and r["c_conversion"].get("form", "").startswith("C")
           and a not in picked and r.get("size", 0) >= 32]
    inc.sort(key=lambda t: t[1])
    step = max(1, len(inc) // 12)
    for a, _ in inc[::step][:12]:
        picked[a] = "ledger-spread"
    out = []
    for a, cls in picked.items():
        r = led.get(a)
        if r is None or not r.get("size"):
            continue
        out.append({"addr": a, "size": r["size"], "class": cls})
    return out


def main():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    sample = pick_sample()
    print(f"sample: {len(sample)} records", flush=True)
    results = {}
    for rec in sample:
        addr = int(rec["addr"], 16)
        size = rec["size"]
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + size]
        fn = gen_band.Func(addr, size, md)
        per_case = []
        for idx, (regs, zero_ram) in enumerate(vb.coverage_cases(addr)):
            rng = random.Random(idx * 7919 + addr)
            scratch = b"\x00" * 0x10000 if zero_ram else \
                bytes(rng.randrange(256) for _ in range(4096)) + \
                b"\x00" * (0x10000 - 4096)
            hit = set()
            done = vb._run_cov(orig, addr, regs, scratch, idx,
                               zero_ram, hit)
            per_case.append({"completed": bool(done),
                             "hits": sorted(hit)})
        t0 = time.perf_counter()
        covered, uncovered, completed = vb.block_coverage(fn, orig)
        py_s = time.perf_counter() - t0
        # aggregate consistency: union of per-case hits must
        # reproduce block_coverage's classification
        union = set()
        comp2 = 0
        for pc in per_case:
            union.update(pc["hits"])
            comp2 += pc["completed"]
        cov2, unc2 = [], []
        for baddr, blk in sorted(fn.blocks.items()):
            bend = blk[-1].address + blk[-1].size
            (cov2 if any(baddr <= h < bend for h in union)
             else unc2).append(baddr)
        assert cov2 == covered and unc2 == uncovered and \
            comp2 == completed, (rec["addr"], "aggregate mismatch")
        results[rec["addr"]] = {
            "size": size, "class": rec["class"],
            "blocks_total": len(fn.blocks),
            "per_case": per_case,
            "covered": covered, "uncovered": uncovered,
            "completed": completed, "python_seconds": py_s}
        print(f"{rec['addr']} size={size} blocks={len(fn.blocks)} "
              f"covered={len(covered)} completed={completed} "
              f"py={py_s:.1f}s", flush=True)
    out = HERE / "cover-groundtruth.json"
    out.write_text(json.dumps(results, indent=1))
    tot = sum(r["python_seconds"] for r in results.values())
    print(f"wrote {out}: {len(results)} records, "
          f"total python cover time {tot:.0f}s")


if __name__ == "__main__":
    main()
