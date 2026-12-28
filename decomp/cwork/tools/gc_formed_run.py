#!/usr/bin/env python3
"""gc_formed_run — Task GC formed-chain adjudication for
probe-pool records the std chain leaves no-comparable or
coverage-partial: formed inputs (ft_formed) with the full
standing fix set — FW build fixes (via fw_readjudicate's
ft instance), FY compare fixes (FRAME_RELATIVIZE on,
ENTRY_APSR = 0), FZ joint steering on.

Census-row records go through ft_formed.adjudicate (size
from the ledger + the prior's size_correction). Ghidra
unit heads are not census rows, so they go through
gc_formed.adjudicate_sized (the same orchestration with
the adjudicated size passed in; every helper is
ft_formed's own).

--smoke: run BOTH adjudicators on the first census record
in the work set and require identical outcomes before any
GC formed verdict is trusted.

Work set: records in the merged probe results whose
std-chain disposition (verify/steer files) is
no-comparable or coverage-partial, plus any record named
in --addrs. Checkpointed per record into
adjudication-gc-formed-raw.json.
Usage: gc_formed_run.py [--shard k --of n] [--smoke]
Run with the decomp-tools venv python; TMPDIR must be the
workspace.
"""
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
import gc_formed  # noqa: E402
import gen_band as gb  # noqa: E402

ft = fwr.ft
MD = fwr.MD
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
# gc_formed binds the std ft_formed module (a different
# instance from fw_readjudicate's importlib load): apply
# the same FW build fixes + compare configuration to it.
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


def work_set(only=None):
    """-> {addr: (prior, size, is_census)} for records the
    std chain left no-comparable / coverage-partial."""
    probe = json.loads((CW / "results-gc-probe-all.json")
                       .read_text())["functions"]
    extent = json.loads((CW / "extent-gc.json").read_text())
    spans = {}
    for r in json.loads((CW / "population-gc.json")
                        .read_text())["functions"]:
        spans[r["address"]] = r["size"]
    verify = {}
    for name in ("adjudication-gc-raw.json",):
        p = CW / name
        if p.exists():
            verify = json.loads(p.read_text())["adjudications"]
    steer = {}
    p = CW / "adjudication-gc-steer.json"
    if p.exists():
        steer = json.loads(p.read_text())["adjudications"]
    led = json.loads((DECOMP / "ledger.json").read_text())
    out = {}
    for addr_s, e in probe.items():
        if only is not None and addr_s not in only:
            continue
        if e.get("tier") in ("C-semantic", "C-byte"):
            s = steer.get(addr_s)
            v = verify.get(addr_s)
            if s:
                disp = ("confirmed" if s["adjudication"].startswith(
                    "confirmed") else "partial")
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
            # probe-level no-comparable with a usable
            # candidate: the formed chain is the remedy
            # (the FT/FX pattern)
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
    ap.add_argument("--shard", type=int, default=0)
    ap.add_argument("--of", type=int, default=1)
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--smoke", action="store_true")
    args = ap.parse_args()
    only = set(args.addrs.split(",")) if args.addrs else None
    ws = work_set(only)
    img = cprobe.IMAGE.read_bytes()
    gb.ENTRY_REGS.clear()
    if args.smoke:
        cand = [a for a, (_, _, c) in sorted(ws.items()) if c]
        if not cand:
            print("smoke: no census record in the work set")
            return
        a = cand[0]
        prior, size, _ = ws[a]
        r1 = ft.adjudicate(a, dict(prior), img, MD)
        r2 = gc_formed.adjudicate_sized(a, dict(prior), img, MD,
                                        size)
        keys = ("comparable", "blocks_total", "blocks_covered",
                "fail_detail", "steering_tries", "joint_tries")
        same = all(r1[k] == r2[k] for k in keys)
        print(f"smoke {a}: ft={ {k: r1[k] for k in keys} }")
        print(f"smoke {a}: gc={ {k: r2[k] for k in keys} }")
        print("smoke:", "IDENTICAL" if same else "MISMATCH")
        return
    outp = CW / f"adjudication-gc-formed-raw-{args.shard}.json"
    raw = {}
    if outp.exists():
        raw = json.loads(outp.read_text())
    mine = [a for i, a in enumerate(sorted(ws))
            if i % args.of == args.shard]
    for addr_s in mine:
        if addr_s in raw:
            continue
        prior, size, is_census = ws[addr_s]
        try:
            rec = adjudicate_one(addr_s, prior, size, is_census,
                                 img)
            rec["gc_config"] = dict(CONFIG)
            rec["gc_formed_via"] = ("ft_formed.adjudicate"
                                    if is_census else
                                    "gc_formed.adjudicate_sized")
        except Exception as e:
            rec = {"address": addr_s,
                   "error": f"{type(e).__name__}: {e}",
                   "gc_config": dict(CONFIG)}
        raw[addr_s] = rec
        st = ("ERR " + rec["error"][:70] if "error" in rec else
              f"comparable={rec['comparable']} "
              f"cov={rec['blocks_covered']}/{rec['blocks_total']} "
              f"joint={rec['joint_tries']} "
              f"fail={rec['fail_detail']}")
        print(f"{addr_s}: {st}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    print(f"shard {args.shard}: done, {len(raw)} records")


if __name__ == "__main__":
    main()
