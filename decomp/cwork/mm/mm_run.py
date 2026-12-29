#!/usr/bin/env python3
"""Task MM re-certification runner.

For every population record: adjudicate its candidate (the shipped
ledger source for C standings; the HG-era candidate, borrowed
read-only from the shared tree, for asm stays) through the current
standard one-record route (decomp/tools/fw-opt/fw_opt_driver.py,
daemon chain only) under:
  leg A: the record's recorded build config (population.json), and
  leg B: the current standard build gcc13@-Os — only when A differs
         (when A == gcc13@-Os the legs coincide and one run serves
         both; recorded as such in the row).
Rows append to mm/rows.jsonl; finished addresses are skipped on
re-run. A per-leg timeout is a recorded outcome, never a verdict.

Usage: mm_run.py <stratum>   (s1 | s2 | s3 | addr,addr,...)
"""
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import name_registry as nr  # noqa: E402

PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "fw_opt_driver.py"
POP = json.loads((HERE / "population.json").read_text())
LED = json.loads((DECOMP / "ledger.json").read_text())
ROWS = HERE / "rows.jsonl"
STD_BUILD = "gcc13@-Os"
TIMEOUT = 1800

STRATA = {
    "s1": lambda e: any(s in ("IT2", "MF") for s in e["sources"]),
    "s2": lambda e: any(s in ("IJ2", "IJ3", "IJ4", "JD", "JR", "IS2")
                        for s in e["sources"]),
    "s3": lambda e: "HG" in e["sources"],
}


def done_addrs():
    out = set()
    if ROWS.exists():
        for line in ROWS.read_text().splitlines():
            if line.strip():
                out.add(json.loads(line)["address"])
    return out


def resolve_symbol(addr, src_rel):
    path = DECOMP / src_rel
    text = path.read_text(errors="replace")
    defs = nr.definition_names(path)
    ent = nr.entry_for(addr)
    cands = []
    if ent:
        cands += [ent.get("symbol"), ent.get("clean_name")]
    cc = (LED.get(addr) or {}).get("c_conversion") or {}
    if cc.get("symbol"):
        cands.append(cc["symbol"])
    for c in cands:
        if c and c in defs:
            return c
    hexpart = addr[2:].lower()
    for d in defs:
        if hexpart in d.lower():
            return d
    # last resort: a definition whose name ends with the address
    m = re.findall(r"\n([A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*\)\s*\{", text)
    for name in m:
        if hexpart in name.lower():
            return name
    return None


def resolve_source(e):
    if e.get("source"):
        return e["source"]
    for m in e["mechanisms"]:
        src = (m["recorded"] or {}).get("prior_source")
        if src:
            return src
    return None


def run_leg(addr, size, src_rel, build, symbol):
    cmd = [str(PY), str(DRIVER), addr, str(size), src_rel, build, symbol]
    t0 = time.time()
    env = dict(os.environ)
    # Pin the in-worktree-built daemon at a non-canonical scratch
    # path (the LV/MF mechanism): pinning the canonical path itself
    # routes through ae2run_host's managed recovery (a PGO rebuild)
    # instead. Cross-validated on 0x0825c4bc against MF's figures.
    env["AE2RUN_BIN"] = str(HERE / "ae2run-mm")
    env["AE2RUN_HOST_OFF"] = "1"
    try:
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True,
                           text=True, timeout=TIMEOUT, env=env)
    except subprocess.TimeoutExpired:
        return {"outcome": "timeout", "budget_s": TIMEOUT,
                "secs": round(time.time() - t0, 1)}
    dt = round(time.time() - t0, 1)
    lines = (p.stdout or "").strip().splitlines()
    if not lines:
        return {"outcome": "error",
                "error": (p.stderr or "")[-400:],
                "rc": p.returncode, "secs": dt}
    try:
        d = json.loads(lines[-1])
    except Exception as ex:
        return {"outcome": "error", "error": f"bad output: {ex}",
                "rc": p.returncode, "secs": dt}
    d = {k: d.get(k) for k in
         ("verdict", "tier", "comparable", "failures", "blocks_covered",
          "blocks_total", "cand_text_bytes", "byte_identical",
          "formed_verdict")}
    d["outcome"] = "verdict"
    d["secs"] = dt
    return d


def main():
    sel = sys.argv[1]
    if sel in STRATA:
        want = [e for e in POP["records"] if STRATA[sel](e)]
    else:
        addrs = set(sel.split(","))
        want = [e for e in POP["records"] if e["address"] in addrs]
    done = done_addrs()
    todo = [e for e in want if e["address"] not in done]
    print(f"{sel}: {len(todo)} to run, {len(want) - len(todo)} done",
          flush=True)
    for i, e in enumerate(todo, 1):
        addr = e["address"]
        src = resolve_source(e)
        row = {"address": addr, "standing": e.get("standing"),
               "sources": e["sources"], "source": src,
               "recorded_build": e["recorded_build"], "legs": {}}
        if src is None or not (DECOMP / src).exists():
            row["legs"]["_"] = {"outcome": "no-source"}
            print(f"[{i}/{len(todo)}] {addr} NO SOURCE", flush=True)
        else:
            sym = resolve_symbol(addr, src)
            row["symbol"] = sym
            if sym is None:
                row["legs"]["_"] = {"outcome": "no-symbol"}
                print(f"[{i}/{len(todo)}] {addr} NO SYMBOL", flush=True)
            else:
                builds = [e["recorded_build"]]
                if e["recorded_build"] != STD_BUILD:
                    builds.append(STD_BUILD)
                for b in builds:
                    leg = run_leg(addr, e["size"], src, b, sym)
                    row["legs"][b] = leg
                    print(f"[{i}/{len(todo)}] {addr} [{b}] "
                          f"{leg.get('outcome')}"
                          f"{' ' + str(leg.get('verdict')) if leg.get('verdict') else ''}"
                          f" cmp={leg.get('comparable')} "
                          f"f={leg.get('failures')} "
                          f"blk={leg.get('blocks_covered')}/"
                          f"{leg.get('blocks_total')} "
                          f"({leg.get('secs')}s)", flush=True)
        with ROWS.open("a") as fh:
            fh.write(json.dumps(row) + "\n")
    print(f"{sel} complete", flush=True)


if __name__ == "__main__":
    main()
