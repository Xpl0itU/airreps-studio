#!/usr/bin/env python3
"""fz_run — Task FZ: re-adjudicate the coverage-partial
pool (1,074 records: FX 963 + FV 91 + FY 20) on the formed
chain with the steering vocabulary widened to JOINT values
(ft_formed JOINT_STEERING): the predicates of the branches
gating each uncovered block are read off the function's
own compare instructions and solved jointly over the
derived structure's scalar fields / globals / nested
fields / scalar args, with callee-return variation via
the ae2 call_model where an arm sits behind a call's
return value.

Configuration per record matches the machinery its
sub-pool was adjudicated under, plus joint steering:
  * FX / FV records: Task FW build fixes only (via
    fw_readjudicate's ft instance);
  * FY records: FW fixes + FRAME_RELATIVIZE +
    ENTRY_APSR = 0 (the Task FY machinery), and the FY
    ENTRY_REGS declarations (only 0x0833f2ac of the pool
    is one of the seven; the set is consulted per address).
Priors are each record's own latest payload entry (FX
records from adjudication-fx.json, FV from
adjudication-fv.json, FY from adjudication-fy.json — the
FY entry for 0x0833f2ac points at the ENTRY_REGS-
regenerated candidate of record).

Sharded + checkpointed per record:
  fz_run.py --shard k --of n
writes adjudication-fz-raw-<k>.json after every record.
Run with the decomp-tools venv python; TMPDIR must be
the workspace (FS /tmp incident)."""
import argparse
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band as gb  # noqa: E402  (the instance ae2
# consults for ENTRY_REGS)
import fw_readjudicate as fwr  # noqa: E402  (sets FW fixes)

ft = fwr.ft
MD = fwr.MD
ft.JOINT_STEERING = True

FY_ENTRY_LR = ["0x0824274c", "0x0833ef0c", "0x0833f2ac",
               "0x08346f84", "0x08347138", "0x083472a4",
               "0x08362428"]


def population():
    """-> {addr: (subpool, prior)} — every record whose
    current verdict is a coverage-partial PASS."""
    out = {}
    for sub, fn in (("fx", "adjudication-fx.json"),
                    ("fv", "adjudication-fv.json"),
                    ("fy", "adjudication-fy.json")):
        d = json.loads((HERE.parent / fn).read_text())
        for a, e in d.items():
            if "coverage-partial" in (e.get("verdict") or ""):
                out[a] = (sub, e)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--out-name", default=None)
    args = ap.parse_args()
    pop = population()
    mine = [a for i, a in enumerate(sorted(pop))
            if i % args.of == args.shard]
    if args.addrs:
        only = set(args.addrs.split(","))
        mine = [a for a in mine if a in only]
    outp = HERE.parent / (args.out_name or
                          f"adjudication-fz-raw-{args.shard}.json")
    raw = {}
    if outp.exists():
        raw = json.loads(outp.read_text())
    img = cprobe.IMAGE.read_bytes()
    gb.ENTRY_REGS.clear()
    gb.ENTRY_REGS.update(int(a, 16) for a in FY_ENTRY_LR)
    for addr_s in mine:
        if addr_s in raw:
            continue
        sub, prior0 = pop[addr_s]
        prior = dict(prior0)
        if not prior.get("probe_semantic_build"):
            prior["probe_semantic_build"] = "gcc13@-Os"
        if sub == "fy":
            ft.FRAME_RELATIVIZE = True
            ft.ENTRY_APSR = 0
        else:
            ft.FRAME_RELATIVIZE = False
            ft.ENTRY_APSR = None
        try:
            rec = ft.adjudicate(addr_s, prior, img, MD)
            rec["fz_subpool"] = sub
            rec["fz_config"] = {
                "frame_relativize": bool(ft.FRAME_RELATIVIZE),
                "entry_apsr": ft.ENTRY_APSR,
                "joint_steering": True}
        except Exception as e:
            rec = {"address": addr_s,
                   "error": f"{type(e).__name__}: {e}",
                   "fz_subpool": sub}
        raw[addr_s] = rec
        st = ("ERR " + rec["error"][:70] if "error" in rec else
              f"comparable={rec['comparable']} "
              f"cov={rec['blocks_covered']}/{rec['blocks_total']} "
              f"joint={rec['joint_tries']} "
              f"fail={rec['fail_detail']}")
        print(f"{addr_s} [{sub}]: {st}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    print(f"shard {args.shard}: done, {len(raw)} records")


if __name__ == "__main__":
    main()
