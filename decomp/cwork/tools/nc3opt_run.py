#!/usr/bin/env python3
"""nc3opt_run — Task NC3-OPT: MZ-basis instruction counts
for the 5 positive-delta audio records of RESULTS-NC3A §5
(0x0828d724, 0x0828dbe8, 0x0828be3c, 0x082115cc,
0x082111b0), before/after any .rs-only optimisation
attempt.

Machinery identical to nc3a_run (iu_driver.py, IU_COUNT=1,
in-worktree x86-64-v2 ae2run daemon, mj_run.analyse);
only the output directory differs (cwork/nc3opt/), so the
NC3-A rows file is never touched. A record's row is
re-measured on every invocation (no done-skip): the
current tree state is what gets counted.

Usage:
  nc3opt_run.py --only 0xADDR[,0xADDR...] [--tag NAME]

Rows append to cwork/nc3opt/nc3opt-rows.jsonl with the
--tag value recorded (default "baseline").
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import nc3a_run  # noqa: E402

OUT = nc3a_run.DECOMP / "cwork" / "nc3opt"
# CAP/ROWS redirect to cwork/nc3opt/; CSRC stays at the
# nc3a default because do_record passes the C source to
# the driver by a hardcoded cwork/nc3a/csrc/ relative
# path (recovered copies there are untracked scratch).
nc3a_run.CAP = OUT / "cap"
nc3a_run.ROWS = OUT / "nc3opt-rows.jsonl"

POP = ("0x0828d724", "0x0828dbe8", "0x0828be3c",
       "0x082115cc", "0x082111b0")


def main():
    args = sys.argv[1:]
    only = POP
    if "--only" in args:
        only = tuple(args[args.index("--only") + 1].split(","))
    tag = "baseline"
    if "--tag" in args:
        tag = args[args.index("--tag") + 1]
    OUT.mkdir(parents=True, exist_ok=True)
    nc3a_run.CSRC.mkdir(parents=True, exist_ok=True)
    nc3a_run.CAP.mkdir(parents=True, exist_ok=True)
    sel = {r["address"]: r for r in nc3a_run.load_selection()}
    for addr in only:
        rec = sel[addr]
        t0 = time.time()
        try:
            row = nc3a_run.do_record(rec)
        except Exception as e:
            row = {"address": addr, "status": "error",
                   "error": str(e)[:500]}
        row["tag"] = tag
        row["secs"] = round(time.time() - t0, 1)
        with nc3a_run.ROWS.open("a") as f:
            f.write(json.dumps(row) + "\n")
        print(f"{addr} [{tag}] {row['status']} "
              f"C={row.get('c_insns')} RS={row.get('rs_insns')} "
              f"ratio={row.get('ratio')} "
              f"cases={row.get('cases_intersection')} "
              f"{row['secs']}s", flush=True)


if __name__ == "__main__":
    main()
