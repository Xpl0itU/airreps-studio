#!/usr/bin/env python3
"""fx_diag — Task FX: for every FX raw record that ended
with a fail_detail, attach the FW fragment diagnostics
(fw_readjudicate.exit_diag on the all-zero formed case
under the fixed candidate build, and span_shape: does the
span contain a restoring return, which r4-r11 does it
write). The assemble step uses these to give mid-function
slices the fragment exit-state diagnosis instead of a
divergence verdict (FW §shape 4). Updates the shard raw
files in place, checkpointed per record.
Usage: fx_diag.py [--shard k]
Run with the decomp-tools venv python."""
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


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--shard", type=int, default=None)
    args = ap.parse_args()
    fv = json.loads((HERE.parent / "adjudication-fv.json")
                    .read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    img = cprobe.IMAGE.read_bytes()
    shards = [args.shard] if args.shard is not None else [0, 1, 2]
    for k in shards:
        p = HERE.parent / f"adjudication-fx-raw-{k}.json"
        if not p.exists():
            continue
        raw = json.loads(p.read_text())
        todo = [a for a, r in sorted(raw.items())
                if "error" not in r and r.get("fail_detail")
                and "fw_diag" not in r]
        print(f"shard {k}: {len(todo)} records to diagnose",
              flush=True)
        for addr_s in todo:
            addr = int(addr_s, 16)
            prior = dict(fv[addr_s])
            if not prior.get("probe_semantic_build"):
                prior["probe_semantic_build"] = "gcc13@-Os"
            size = led[addr_s]["size"]
            sc = prior.get("size_correction")
            if sc:
                size = sc.get("adjudicated_span") or size
            try:
                raw[addr_s]["fw_diag"] = fwr.exit_diag(
                    addr, size, img, prior)
                raw[addr_s]["fw_span"] = fwr.span_shape(
                    addr, size)
            except Exception as e:
                raw[addr_s]["fw_diag_error"] = \
                    f"{type(e).__name__}: {e}"
            p.write_text(json.dumps(raw, indent=1))
            print(f"{addr_s}: diag done", flush=True)
    print("fx_diag done")


if __name__ == "__main__":
    main()
