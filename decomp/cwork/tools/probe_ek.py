#!/usr/bin/env python3
"""probe_ek — Task EK/EO driver: ae2_probe ladder retargeted per model.

Model selected by LADDER_MODEL env (default s705 = Task EK behaviour;
s605 = Task EO). Patches the S865-hardcoded image globals in
cprobe/ae2_probe to the model image and FLASH_OF_RAW0 (segment base
0x081CA000 minus census raw_offset: s705 0xA8000 -> 0x08122000, s605
0xBE000 -> 0x0810C000; both verified against the scatter_copy bytes
at 0x081CA180). Clears the S865-specific SYMBOL/SPAN/RETURNS override
tables so no S865 verdict machinery leaks into adjudication.
Sharded + checkpointed: each shard writes its own results file
after every function.

Usage: probe_ek.py --manifest <json> --out <json> --shard i --of N
Run with the decomp-tools venv python.
"""
import argparse
import importlib.util
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402

_FW = Path.home() / "workspace/airreps/firmware"
MODELS = {
    "s705": (_FW / "unpacked_V310.1.705.59_fota.bin.raw", 0x08122000),
    "s605": (_FW / "unpacked_V310.1.605.27_host-stock_fota.bin.raw",
             0x0810C000),
}
MODEL = os.environ.get("LADDER_MODEL", "s705")
IMAGE_PATH, FLASH = MODELS[MODEL]
cprobe.IMAGE = IMAGE_PATH
cprobe.FLASH_OF_RAW0 = FLASH  # before ae2 exec: it binds cprobe's value

_spec = importlib.util.spec_from_file_location("ae2_probe", HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)
ae2.IMAGE = IMAGE_PATH
ae2.FLASH_OF_RAW0 = FLASH
# Memory bound (EK): the stock lru_cache(maxsize=64) on
# _seeded_window can pin ~64 x 12 MB of seeded RAM windows per
# process; parallel shards OOM-killed repeatedly. The function is
# pure, so a smaller cache changes memory only, never verdicts.
import functools as _ft
ae2._seeded_window = _ft.lru_cache(maxsize=16)(ae2._seeded_window.__wrapped__)
ae2.SYMBOL_OVERRIDES = {}
ae2.SPAN_OVERRIDES = {}
ae2.RETURNS_VALUE = {}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--cases", type=int, default=32)
    args = ap.parse_args()
    man = json.loads(Path(args.manifest).read_text())
    funcs = man["functions"][args.shard::args.of]
    outp = Path(args.out)
    results = []
    if outp.exists():
        results = json.loads(outp.read_text())["results"]
    done = {r["address"] + "|" + r["source"] for r in results}
    for fn in funcs:
        key = fn["address"] + "|" + fn["source"]
        if key in done:
            continue
        res, _, _ = ae2.probe_fn(fn, args.cases)
        if fn.get("variant"):
            res["variant"] = fn["variant"]
        results.append(res)
        outp.write_text(json.dumps(
            {"summary": {"total": len(results)}, "results": results},
            indent=1))
        print(f"{res['address']} {res['symbol']}: {res['tier']} — "
              f"{res['tier_detail'][:100]}", flush=True)
    tiers = {}
    for r in results:
        tiers[r["tier"]] = tiers.get(r["tier"], 0) + 1
    print(json.dumps({"shard": args.shard, "tiers": tiers}))


if __name__ == "__main__":
    main()
