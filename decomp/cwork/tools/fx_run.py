#!/usr/bin/env python3
"""fx_run — Task FX: formed-input adjudication of the 2,552
FV no-comparable band-4 rows, at stratum scale. Reuses
ft_formed.adjudicate with the Task FW candidate-build fixes
ENABLED (importing fw_readjudicate sets them: trap-flag
suppression, 2-mod-4 literal-pool prefix surgery, VMA link
build). Priors are the FV payload entries themselves (the
gen_band candidate of record FV probed; the two
candidate-invalid rows whose probe_semantic_build is null
get the standard gcc13@-Os build string and are compiled
by the fixed machinery).

Sharded + checkpointed per record:
  fx_run.py --shard k --of n
writes adjudication-fx-raw-<k>.json after every record.
Run with the decomp-tools venv python; TMPDIR must be the
workspace (FS /tmp incident)."""
import argparse
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402  (sets FW fixes)

ft = fwr.ft
MD = fwr.MD


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--addrs", default=None)
    args = ap.parse_args()
    fv = json.loads((HERE.parent / "adjudication-fv.json")
                    .read_text())
    pop = sorted(a for a, e in fv.items()
                 if "no-comparable" in (e.get("verdict") or ""))
    mine = [a for i, a in enumerate(pop)
            if i % args.of == args.shard]
    if args.addrs:
        only = set(args.addrs.split(","))
        mine = [a for a in mine if a in only]
    outp = HERE.parent / f"adjudication-fx-raw-{args.shard}.json"
    raw = {}
    if outp.exists():
        raw = json.loads(outp.read_text())
    img = cprobe.IMAGE.read_bytes()
    for addr_s in mine:
        if addr_s in raw:
            continue
        prior = dict(fv[addr_s])
        if not prior.get("probe_semantic_build"):
            prior["probe_semantic_build"] = "gcc13@-Os"
        try:
            rec = ft.adjudicate(addr_s, prior, img, MD)
        except Exception as e:
            rec = {"address": addr_s,
                   "error": f"{type(e).__name__}: {e}"}
        raw[addr_s] = rec
        st = ("ERR " + rec["error"][:70] if "error" in rec else
              f"comparable={rec['comparable']} "
              f"cov={rec['blocks_covered']}/{rec['blocks_total']} "
              f"fail={rec['fail_detail']}")
        print(f"{addr_s}: {st}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    print(f"shard {args.shard}: done, {len(raw)} records")


if __name__ == "__main__":
    main()
