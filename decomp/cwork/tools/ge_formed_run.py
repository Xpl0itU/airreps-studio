#!/usr/bin/env python3
"""ge_formed_run — Task GE formed-chain adjudication
for records the std chain leaves no-comparable or
coverage-partial: formed inputs (ft_formed) with the
full standing fix set — FW build fixes (via
fw_readjudicate's ft instance), FY compare fixes
(FRAME_RELATIVIZE on, ENTRY_APSR = 0), FZ joint
steering on. The gc_formed_run pattern, parameterized
on GE's per-population chain files.

Population A records are census rows -> ft_formed
.adjudicate. Population B records are not census rows
-> gc_formed.adjudicate_sized at the ge_classify
adjudicated span.

Work set: records in the population's merged probe
results whose std-chain disposition (verify/steer
files) is no-comparable or coverage-partial.
Checkpointed per record into
adjudication-ge-formed-raw-<pop>-<shard>.json.
Usage: ge_formed_run.py --pop a|b [--shard k --of n]
Run with the decomp-tools venv python; TMPDIR must be
the workspace.
"""
import argparse
import glob
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402  (sets FW fixes)
import gc_formed  # noqa: E402
import gen_band as gb  # noqa: E402

ft = fwr.ft
MD = fwr.MD
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
gc_formed.ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
gc_formed.ft.PREFIX_MOD4_2 = True
gc_formed.ft.VMA_LINK = True
gc_formed.ft.FRAME_RELATIVIZE = True
gc_formed.ft.ENTRY_APSR = 0
gc_formed.ft.JOINT_STEERING = True

CW = DECOMP / "cwork"
CONFIG = {"frame_relativize": True, "entry_apsr": 0,
          "joint_steering": True, "fw_build_fixes": True}


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


def merged_probe(pop):
    out = {"functions": {}}
    for f in sorted(glob.glob(
            str(CW / f"results-ge-probe-{pop}-*.json"))):
        out["functions"].update(load(f)["functions"])
    return out["functions"]


def work_set(pop, only=None):
    """-> {addr: (prior, size, is_census)} for records
    the std chain left no-comparable / coverage-partial."""
    probe = merged_probe(pop)
    spans = {}
    popfile = "population-ge-a.json" if pop == "a" else \
        "population-ge-b-big.json"
    for r in load(CW / popfile)["functions"]:
        spans[r["address"]] = r["size"]
    verify = load(CW / f"adjudication-ge-raw-{pop}.json",
                  {"adjudications": {}})["adjudications"]
    steer = load(CW / f"adjudication-ge-steer-{pop}.json",
                 {"adjudications": {}})["adjudications"]
    led = load(DECOMP / "ledger.json")
    out = {}
    for addr_s, e in probe.items():
        if only is not None and addr_s not in only:
            continue
        if e.get("tier") in ("C-semantic", "C-byte"):
            s = steer.get(addr_s)
            v = verify.get(addr_s)
            if s:
                disp = ("confirmed" if s["adjudication"]
                        .startswith("confirmed") else "partial")
            elif v:
                if v["adjudication"].startswith("confirmed"):
                    disp = "confirmed"
                elif v["extended_verdict"] != "PASS":
                    disp = "extended-fail"
                else:
                    disp = "partial"
            else:
                disp = "partial"
            if disp != "partial":
                continue
        elif e.get("tier") == "asm":
            if not (e.get("source") and e.get("semantic_build")):
                continue
            if "0 comparable" not in (e.get("tier_detail") or ""):
                continue
        else:
            continue
        prior = {"probe_source": e.get("source"),
                 "probe_semantic_build": e.get("semantic_build")
                 or "gcc13@-Os"}
        is_census = addr_s in led
        if is_census and spans.get(addr_s) != led[addr_s]["size"]:
            prior["size_correction"] = {
                "census_span": led[addr_s]["size"],
                "adjudicated_span": spans[addr_s]}
        out[addr_s] = (prior, spans[addr_s], is_census)
    return out


def adjudicate_one(addr_s, prior, size, is_census, img):
    if is_census:
        return ft.adjudicate(addr_s, prior, img, MD)
    return gc_formed.adjudicate_sized(addr_s, prior, img, MD,
                                      size)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pop", required=True, choices="ab")
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--addrs", default=None)
    args = ap.parse_args()
    only = set(args.addrs.split(",")) if args.addrs else None
    ws = work_set(args.pop, only)
    img = cprobe.IMAGE.read_bytes()
    gb.ENTRY_REGS.clear()
    outp = CW / f"adjudication-ge-formed-raw-{args.pop}-{args.shard}.json"
    raw = load(outp, {})
    mine = [a for i, a in enumerate(sorted(ws))
            if i % args.of == args.shard]
    print(f"pop {args.pop} shard {args.shard}: work set "
          f"{len(ws)}, mine {len(mine)}, done {len(raw)}",
          flush=True)
    for addr_s in mine:
        if addr_s in raw:
            continue
        prior, size, is_census = ws[addr_s]
        try:
            rec = adjudicate_one(addr_s, prior, size,
                                 is_census, img)
            rec["ge_config"] = dict(CONFIG)
            rec["ge_formed_via"] = ("ft_formed.adjudicate"
                                    if is_census else
                                    "gc_formed.adjudicate_sized")
        except Exception as e:
            rec = {"address": addr_s,
                   "error": f"{type(e).__name__}: {e}",
                   "ge_config": dict(CONFIG)}
        raw[addr_s] = rec
        st = ("ERR " + rec["error"][:70] if "error" in rec else
              f"comparable={rec['comparable']} "
              f"cov={rec['blocks_covered']}/{rec['blocks_total']} "
              f"joint={rec['joint_tries']} "
              f"fail={rec['fail_detail']}")
        print(f"{addr_s}: {st}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    print(f"pop {args.pop} shard {args.shard}: done, "
          f"{len(raw)} records")


if __name__ == "__main__":
    main()
