#!/usr/bin/env python3
"""Shard A counting orchestrator: drives ny_run A/B runs per
record based on byte-filter results, then recomputes unified
intersection sums from cap files. Resumable: progress in
p2a-progress.json, raw ny_run rows in p2a-runA/B/base.jsonl.
"""
import json
import os
import subprocess
import sys
from pathlib import Path

WT = Path.home() / "workspace/airreps/ny-p2a-wt"
NY = WT / "decomp/cwork/ny"
CAP = NY / "cap"
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DAEMON = Path.home() / "workspace/airreps/ny-p2a-daemon/ae2run"
SPECIAL = "0x081e672c"


def load_jsonl(p):
    out = {}
    if Path(p).exists():
        for ln in Path(p).read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                out[r["address"]] = r
    return out


def run_ny(sel_one, out_name, legs, env_extra, suffix):
    env = dict(os.environ)
    for k in list(env):
        if k.startswith("NY_C_") or k.startswith("NY_RS_") or \
                k in ("RUSTC_BOOTSTRAP", "NY_SUFFIX"):
            del env[k]
    env.update(env_extra)
    env["NY_DAEMON"] = str(DAEMON)
    env["NY_SUFFIX"] = suffix
    selp = NY / "p2a-one.json"
    selp.write_text(json.dumps([sel_one]))
    p = subprocess.run(
        [str(PY), str(WT / "decomp/cwork/tools/ny_run.py"),
         "--sel", str(selp), "--out", str(NY / out_name),
         "--legs", ",".join(legs), "--only", sel_one["address"]],
        capture_output=True, text=True, cwd=WT, env=env)
    tail = (p.stdout or "").strip().splitlines()
    print("  ny_run", out_name, legs, suffix,
          tail[-1] if tail else f"rc={p.returncode} " +
          (p.stderr or "")[-200:], flush=True)


def cap_map(addr, tag):
    p = CAP / f"{addr[2:]}_{tag}.json"
    if not p.exists():
        return None
    out = {}
    for e in json.loads(p.read_text()):
        if e["o_insns"] is not None and e["c_insns"] is not None:
            out[e["key"]] = e
    return out


def main():
    sel = json.loads((NY / "p2a-sel.json").read_text())
    byt = {}
    for name in ("rs-o3", "rs-json", "c-o2", "c-o3"):
        byt[name] = load_jsonl(NY / f"p2a-bytes-{name}.jsonl")
    prog_p = NY / "p2a-progress.json"
    prog = json.loads(prog_p.read_text()) if prog_p.exists() else {}
    start = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    end = int(sys.argv[2]) if len(sys.argv) > 2 else len(sel)
    for rec in sel[start:end]:
        addr = rec["address"]
        if addr in prog:
            continue
        print(f"== {addr}", flush=True)
        if addr == SPECIAL:
            ch = {n: (not byt[n][addr]["identical"])
                  for n in byt if addr in byt[n]}
            prog[addr] = {"special": True,
                          "changed": {k: bool(v) for k, v in ch.items()}}
            prog_p.write_text(json.dumps(prog, indent=1))
            continue
        def changed(name):
            row = byt[name].get(addr)
            if row is None or row.get("status") != "done":
                return True  # unknown -> assume changed
            return not row["identical"]
        c_changed = [r for r in ("o2", "o3")
                     if changed(f"c-{r}")]
        rs_changed = [r for r in ("o3", "json")
                      if changed(f"rs-{r}")]
        entry = {"c_changed": c_changed, "rs_changed": rs_changed}
        if not c_changed and not rs_changed:
            run_ny(rec, "p2a-base.jsonl", ["c-before", "rs-before"],
                   {}, "_base")
            entry["runs"] = ["base"]
        else:
            legs = ["c-before", "rs-before"]
            if c_changed:
                legs.append("c-after")
            if rs_changed:
                legs.append("rs-after")
            env_a, env_b = {}, {}
            if "o2" in c_changed:
                env_a["NY_C_OPT"] = "-O2"
            if "o3" in c_changed:
                env_b["NY_C_OPT"] = "-O3"
            if "o3" in rs_changed:
                env_a["NY_RS_OPT"] = "3"
            if "json" in rs_changed:
                env_b["RUSTC_BOOTSTRAP"] = "1"
                env_b["NY_RS_TARGET_DIR"] = \
                    "/home/hatch/workspace/airreps/ny-json-scratch"
            # A run carries A recipes; a recipe whose env is not
            # in this run must not produce an after leg here.
            legs_a = [l for l in legs if l != "c-after" or
                      "NY_C_OPT" in env_a] 
            legs_a = [l for l in legs_a if l != "rs-after" or
                      "NY_RS_OPT" in env_a]
            legs_b = [l for l in legs if l != "c-after" or
                      "NY_C_OPT" in env_b]
            legs_b = [l for l in legs_b if l != "rs-after" or
                      "RUSTC_BOOTSTRAP" in env_b]
            runs = []
            if len(legs_a) > 2:
                run_ny(rec, "p2a-runA.jsonl", legs_a, env_a, "_A")
                runs.append("A")
            if len(legs_b) > 2:
                run_ny(rec, "p2a-runB.jsonl", legs_b, env_b, "_B")
                runs.append("B")
            entry["runs"] = runs
        prog[addr] = entry
        prog_p.write_text(json.dumps(prog, indent=1))
    print("COUNT-DONE", flush=True)


if __name__ == "__main__":
    main()
