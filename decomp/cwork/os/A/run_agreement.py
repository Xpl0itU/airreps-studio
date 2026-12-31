#!/usr/bin/env python3
"""Task OS Phase 1 worker A: admission-sample mirror-vs-runner agreement.

Reproduces gv_admit leg 1 (decomp/tools/gl/gv_admit.py) exactly,
per sample record:
    py = ae2.semantic_check_vma(orig, cand, addr, cases=128,
                                returns_value=rv, observe_s0=fp)
    rs = ae2run_client.semantic_check_vma_rs(same args)
requiring py == rs (verdict+detail tuple), but records both
tuples instead of failing on the first mismatch.

Usage:
  AE2RUN_CHAIN=0 AE2RUN_GROUND_TRUTH=1 AE2RUN_HOST_OFF=1 \
  AE2RUN_BIN=<daemon> \
  python run_agreement.py --root <worktree> --daemon <ae2run> \
      --label <run-label> --out <result.json>

--root selects the worktree whose mirror (cwork/tools/ae2_probe.py)
and parity module are used. AE2RUN_BIN must name the same daemon
as --daemon; it is set in the environment before this process
starts so ae2run_client picks it up at import time (and is also
assigned to ae2run_client.BIN here, exactly as gv_admit does).
"""
import argparse
import json
import os
import sys
from pathlib import Path

# Same environment gv_admit forces before any chain module is
# imported.
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
os.environ["AE2RUN_HOST_OFF"] = "1"

ap = argparse.ArgumentParser()
ap.add_argument("--root", required=True)
ap.add_argument("--daemon", required=True)
ap.add_argument("--label", required=True)
ap.add_argument("--out", required=True)
args = ap.parse_args()

ROOT = Path(args.root).resolve()
DECOMP = ROOT / "decomp"
CWORK = DECOMP / "cwork"
GL = DECOMP / "tools" / "gl"

# sys.path exactly like gv_admit: cwork/tools, decomp/tools,
# tools/gl, tools/gm.
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(GL))
sys.path.insert(0, str(DECOMP / "tools" / "gm"))

os.environ["AE2RUN_BIN"] = args.daemon


def main():
    import ae2run_client
    ae2run_client.BIN = Path(args.daemon).resolve()

    import parity as P
    import ae2_probe as ae2
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = P.build_sample(2)
    records = []
    result = {
        "label": args.label,
        "root": str(ROOT),
        "daemon": args.daemon,
        "sample_size": len(sample),
        "records": records,
    }
    for rec in sample:
        entry = {"address": rec["address"], "cls": rec.get("cls"),
                 "py": None, "rs": None, "equal": None,
                 "error": None}
        try:
            addr = int(rec["address"], 16)
            orig, cand, rv, fp = P.build_cand(rec, md)
            py = ae2.semantic_check_vma(orig, cand, addr, cases=128,
                                        returns_value=rv,
                                        observe_s0=fp)
            rs = ae2run_client.semantic_check_vma_rs(
                orig, cand, addr, cases=128, returns_value=rv,
                observe_s0=fp)
            entry["py"] = [py[0], py[1]]
            entry["rs"] = [rs[0], rs[1]]
            entry["equal"] = (tuple(py) == tuple(rs))
        except Exception as e:
            entry["error"] = f"{type(e).__name__}: {e}"
        records.append(entry)
        print(f"{args.label} {entry['address']} "
              f"py={entry['py']} rs={entry['rs']} "
              f"equal={entry['equal']} error={entry['error']}",
              flush=True)
    result["agree"] = sum(1 for r in records if r["equal"] is True)
    result["disagree"] = sum(1 for r in records if r["equal"] is False)
    result["errors"] = sum(1 for r in records if r["error"])
    Path(args.out).write_text(json.dumps(result, indent=1))
    print(f"{args.label}: agree={result['agree']} "
          f"disagree={result['disagree']} errors={result['errors']} "
          f"of {len(records)}")


if __name__ == "__main__":
    main()
