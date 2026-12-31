#!/usr/bin/env python3
"""NX-OI tail-observation: run stock function bytes through the
composed daemon's cover job with trace on, over the standing
128 coverage cases; report arrivals at the record's tail
target(s) from the out-of-span trace (addr, LR, PC-after, SP).
An arrival entry with addr == tail target proves stock
execution reached the tail branch to that target."""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "gl"))
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import verify_band as vb
from ae2run_client import run_job
import ft_formed as ft

def main():
    addr_s, targets_s = sys.argv[1], sys.argv[2]
    addr = int(addr_s, 16)
    targets = [int(t, 16) for t in targets_s.split(",")]
    img = ft.IMAGE.read_bytes()
    size = int(sys.argv[3])
    code = img[addr - ft.FLASH: addr - ft.FLASH + size]
    cases = []
    for idx, (regs, zero_ram) in enumerate(vb.coverage_cases(addr)):
        cases.append({"regs": [int(r) for r in regs], "zero_ram": bool(zero_ram), "seed": idx, "trace": True})
    job = {"kind": "cover", "id": 1, "code": code.hex(), "addr": addr, "cases": cases}
    r = run_job(job)
    hits_at = {t: [] for t in targets}
    arrivals = {}
    for i, res in enumerate(r["results"]):
        for tr in res.get("out", []):
            a = tr[0] if isinstance(tr, (list, tuple)) else tr.get("addr")
            arrivals[a] = arrivals.get(a, 0) + 1
            if a in hits_at:
                hits_at[a].append(i)
    out = {"entry": addr_s, "span": size, "cases": len(cases),
           "tail_targets": {f"{t:#010x}": {"arrivals": len(v), "first_cases": v[:5]} for t, v in hits_at.items()},
           "all_out_of_span_arrivals": {f"{a:#010x}": n for a, n in sorted(arrivals.items())}}
    print(json.dumps(out, indent=1))
if __name__ == "__main__":
    main()
