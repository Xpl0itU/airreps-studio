#!/usr/bin/env python3
"""nv2_count — fresh MZ-basis counts for one Phase 2 target:
iu_driver c + rs legs with IU_COUNT=1 on the pinned v2
daemon; sums c_insns over the case-key intersection."""
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3")
DRV = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
TGT = json.loads((HERE / "targets.json").read_text())


def leg(mode, addr, meta, src, sym):
    cap = HERE / f"cap2-{addr}-{mode}.json"
    env = dict(os.environ)
    env["IU_COUNT"] = "1"
    env["IU_CAPTURE"] = str(cap)
    p = subprocess.run(
        [PY, str(DRV), mode, addr, str(meta["size"]), src,
         "gcc13@-Os", sym],
        capture_output=True, text=True, cwd=REPO, env=env)
    line = [ln for ln in p.stdout.splitlines()
            if ln.strip().startswith("{")]
    if p.returncode != 0 or not line:
        return None, (p.stderr or "")[-400:]
    return json.loads(line[-1]), None


def counts(cap_path):
    d = json.loads(Path(cap_path).read_text())
    return {e["key"]: e.get("c_insns") for e in d}


def main():
    addr = sys.argv[1]
    meta = TGT[addr]
    c_src = f"cwork/nv2/recovered/{addr}.c"
    cj, err = leg("c", addr, meta, c_src, meta["c_sym"])
    if cj is None:
        print(json.dumps({"address": addr, "error": "c-leg", "detail": err}))
        return
    rj, err = leg("rs", addr, meta, meta["rs_src"], meta["rs_sym"])
    if rj is None:
        print(json.dumps({"address": addr, "error": "rs-leg", "detail": err}))
        return
    cm = counts(HERE / f"cap2-{addr}-c.json")
    rm = counts(HERE / f"cap2-{addr}-rs.json")
    inter = set(cm) & set(rm)
    c_ins = sum(cm[k] for k in inter if cm[k] is not None)
    r_ins = sum(rm[k] for k in inter if rm[k] is not None)
    print(json.dumps({
        "address": addr, "cases": len(inter),
        "c_insns": c_ins, "rs_insns": r_ins,
        "ratio": round(r_ins / c_ins, 4) if c_ins else None,
        "c_gate": [cj["verdict"], cj["comparable"], cj["failures"],
                   cj["blocks_covered"], cj["blocks_total"],
                   cj["cand_text_bytes"]],
        "rs_gate": [rj["verdict"], rj["comparable"], rj["failures"],
                    rj["blocks_covered"], rj["blocks_total"],
                    rj["cand_text_bytes"]]}))


if __name__ == "__main__":
    main()
