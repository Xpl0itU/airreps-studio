#!/usr/bin/env python3
"""gy_run — Task GY: formed-chain adjudication of walked
unit candidates (sample or full set from assign-gy.json).

Per unit: fp_probe at the unit span (render + probe entry),
then gc_formed.adjudicate_sized with the GC fix set
(FW build fixes, FRAME_RELATIVIZE, ENTRY_APSR=0, joint
steering). Promotion bar (the GC formed bar): >=4
comparable cases, zero failures, full block coverage.

Checkpointed per unit into cwork/gy-run.json.
Usage: gy_run.py --units head+span,head+span | --all
Run with the decomp-tools venv python."""
import argparse
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gc_formed  # noqa: E402

ft = gc_formed.ft
ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True

CW = DECOMP / "cwork"
WORK = CW / "gy-probe"
PY = sys.executable


def probe(head_s, span):
    WORK.mkdir(parents=True, exist_ok=True)
    tag = head_s[2:]
    outp = WORK / f"res-{tag}-{span}.json"
    if outp.exists():
        return json.loads(outp.read_text())["functions"][head_s]
    row = {"address": head_s, "symbol": f"fn_{head_s[2:]}",
           "size": span, "leaf": False, "extent_class": "gy-unit",
           "confidence": "n/a", "has_literal_pool": False}
    popp = WORK / f"pop-{tag}-{span}.json"
    popp.write_text(json.dumps(
        {"programme": "Task GY unit probe", "rule": "single row",
         "count": 1, "functions": [row]}))
    import os
    env = {"PATH": "/usr/lib/llvm-23/bin:/usr/bin:/bin:"
                   "/usr/local/bin"}
    env.update({k: v for k, v in os.environ.items()
                if k not in env})
    try:
        subprocess.run(
            [PY, str(HERE / "fp_probe.py"), "--population",
             f"cwork/gy-probe/pop-{tag}-{span}.json", "--out",
             f"cwork/gy-probe/res-{tag}-{span}.json"],
            cwd=DECOMP, timeout=900, env=env,
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except subprocess.TimeoutExpired:
        return None
    if outp.exists():
        return json.loads(outp.read_text())["functions"][head_s]
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default=None)
    ap.add_argument("--all", action="store_true")
    args = ap.parse_args()
    units = json.loads((CW / "assign-gy.json")
                       .read_text())["units_to_adjudicate"]
    if args.all:
        keys = sorted(units)
    else:
        keys = args.units.split(",")
    outp = CW / "gy-run.json"
    out = json.loads(outp.read_text()) if outp.exists() else {}
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    for key in keys:
        if key in out:
            print(key, "cached", flush=True)
            continue
        u = units[key]
        head_s, span = u["head"], u["span"]
        rec = {"head": head_s, "span": span, "members": u["members"]}
        prior = probe(head_s, span)
        if prior is None:
            rec.update(outcome="probe-timeout-or-missing")
            out[key] = rec
            outp.write_text(json.dumps(out, indent=1))
            print(key, rec["outcome"], flush=True)
            continue
        rec["probe_tier"] = prior.get("tier")
        rec["probe_detail"] = prior.get("detail", "")[:300]
        prior = {"probe_source": prior.get("source"),
                 "probe_semantic_build":
                     prior.get("semantic_build") or "gcc13@-Os"}
        if not prior["probe_source"]:
            rec.update(outcome="no-candidate",
                       detail="fp_probe produced no usable "
                              "candidate source for the unit span")
            out[key] = rec
            outp.write_text(json.dumps(out, indent=1))
            print(key, rec["outcome"], flush=True)
            continue
        try:
            raw = gc_formed.adjudicate_sized(head_s, prior, img,
                                              md, span)
        except Exception as e:
            rec.update(outcome="formed-error",
                       detail=f"{type(e).__name__}: {e}")
            out[key] = rec
            outp.write_text(json.dumps(out, indent=1))
            print(key, rec["outcome"], rec["detail"], flush=True)
            continue
        promote = raw["comparable"] >= 4 and \
            raw["fail_detail"] is None and \
            raw["blocks_covered"] == raw["blocks_total"]
        rec.update(
            outcome="PROMOTE" if promote else "stay",
            comparable=raw["comparable"],
            fail_detail=raw["fail_detail"],
            blocks=[raw["blocks_covered"], raw["blocks_total"]],
            steering_tries=raw["steering_tries"],
            joint_tries=raw["joint_tries"],
            raw=raw)
        out[key] = rec
        outp.write_text(json.dumps(out, indent=1))
        print(key, rec["outcome"],
              f"comp={raw['comparable']} "
              f"cov={raw['blocks_covered']}/{raw['blocks_total']} "
              f"fail={raw['fail_detail']}", flush=True)


if __name__ == "__main__":
    main()
