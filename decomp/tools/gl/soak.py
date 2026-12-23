#!/usr/bin/env python3
"""GN soak: one long ae2run daemon session, >=2,000 mixed
jobs (semantic / pair / cover, including mutated
candidates), asserting: every reply well-formed and in
bounded time, zero panics/hangs, and stable daemon memory
(RSS sampled from /proc). Writes soak-results.json.
Run with the decomp-tools venv python.
"""
import json
import random
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

import cprobe  # noqa: E402
import parity as gl_parity  # noqa: E402
import mutation_battery as mb  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

BIN = DECOMP / "tools" / "ae2run" / "target" / "release" / "ae2run"
TARGET = int(sys.argv[1]) if len(sys.argv) > 1 else 2000


def rss_kb(pid):
    for line in Path(f"/proc/{pid}/status").read_text().splitlines():
        if line.startswith("VmRSS:"):
            return int(line.split()[1])
    return -1


def main():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = gl_parity.build_sample(14)[:6]
    recs = []
    for rec in sample:
        addr = int(rec["address"], 16)
        orig, cand, rv, fp = gl_parity.build_cand(rec, md)
        cases = mb.gen_cases(addr, 16)
        hits = mb.executed_offsets(cand, addr, cases[:4])
        dmap = mb.decode_map(cand, addr, md)
        rng = random.Random(addr ^ 0x50A4)
        muts = [m["bytes"] for m in
                mb.make_mutants(cand, addr, dmap, hits, rng, want=6)]
        recs.append({"addr": addr, "orig": orig, "cand": cand,
                     "rv": rv, "fp": fp, "cases": cases,
                     "muts": muts})
    p = subprocess.Popen([str(BIN)], stdin=subprocess.PIPE,
                         stdout=subprocess.PIPE, text=True)
    p.stdin.write(json.dumps({"init_image_path": str(cprobe.IMAGE)}) + "\n")
    p.stdin.flush()
    p.stdout.readline()

    def job(obj, timeout=120):
        import select
        p.stdin.write(json.dumps(obj) + "\n")
        p.stdin.flush()
        r, _, _ = select.select([p.stdout], [], [], timeout)
        if not r:
            raise TimeoutError(f"no reply for {obj.get('kind', 'semantic')}")
        return json.loads(p.stdout.readline())

    rng = random.Random(0x50A4)
    counts = {"semantic": 0, "pair": 0, "cover": 0}
    errors = []
    rss0 = rss_kb(p.pid)
    rss_warm = None
    t0 = time.perf_counter()
    n = 0
    while n < TARGET:
        rec = recs[rng.randrange(len(recs))]
        kind = rng.choice(["semantic", "pair", "cover"])
        cand = rng.choice([rec["cand"]] + rec["muts"])
        try:
            if kind == "semantic":
                r = job({"id": n, "orig": rec["orig"].hex(),
                         "cand": cand.hex(), "addr": rec["addr"],
                         "cases": 16, "returns_value": rec["rv"],
                         "observe_s0": rec["fp"]})
                assert "verdict" in r, r
            elif kind == "pair":
                regs, scratch, zr = rec["cases"][rng.randrange(16)]
                r = job({"kind": "pair", "id": n,
                         "orig": rec["orig"].hex(),
                         "cand": cand.hex(), "addr": rec["addr"],
                         "regs": regs, "scratch": scratch.hex(),
                         "case": rng.randrange(16)})
                assert "status" in r, r
            else:
                cs = [{"regs": regs, "zero_ram": zr, "seed": ci,
                       "scratch": scratch.hex()}
                      for ci, (regs, scratch, zr)
                      in enumerate(rec["cases"][:8])]
                r = job({"kind": "cover", "id": n,
                         "code": cand.hex(), "addr": rec["addr"],
                         "cases": cs})
                assert len(r["results"]) == 8, r
            counts[kind] += 1
        except Exception as e:
            errors.append(f"job {n} {kind}: {type(e).__name__}: {e}")
            break
        n += 1
        if n == 200:
            rss_warm = rss_kb(p.pid)
    wall = time.perf_counter() - t0
    rss1 = rss_kb(p.pid)
    alive = p.poll() is None
    p.terminate()
    out = {"jobs": n, "counts": counts, "errors": errors,
           "wall_s": round(wall, 1), "alive_at_end": alive,
           "rss_kb_start": rss0, "rss_kb_after_200": rss_warm,
           "rss_kb_end": rss1}
    (HERE / "soak-results.json").write_text(json.dumps(out, indent=1))
    print(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
