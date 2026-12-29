#!/usr/bin/env python3
"""Task LV caller spot-gates — Task IT2's caller_gate.py
method, adapted for the LV batch.

Affected callers = converted records outside the LV batch
whose CURRENT source binds a batch record, by ext_<addr> or
by its registry clean name. Each gated caller gets a
BASELINE leg only (its shipped source, its registered
symbol) through fw_opt_driver.py, checked with the gate's
baseline criteria. A baseline failure is a pre-existing
chain property of the caller, reported as such — it does
not block the batch (Task IS precedent). Callers whose
source is missing on disk (in-flight port casualties) are
counted and skipped, as are callers in a current tranche's
active set. Cap: if distinct callers exceed 48, a
deterministic address-ordered stride sample of 48 is gated
(clean-name binders always included). Rows append to
lv-caller-rows.jsonl; re-runs skip finished addresses.
"""
import glob as globmod
import json
import re
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "cwork" / "it2"))
import name_registry as nr  # noqa: E402
from it2_run import run_leg, keyset  # noqa: E402

CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
CAP = 48
LED = json.loads((DECOMP / "ledger.json").read_text())
REG = json.loads((DECOMP / "cleanup" / "name-registry.json").read_text())
ROWS = HERE / "lv-caller-rows.jsonl"


def load(p):
    return json.loads((DECOMP / p).read_text())


def build_index():
    idx = {}
    for pat in ("cwork/ij2/population.json",
                "cwork/ij3/population.json",
                "cwork/ij4/population.json",
                "cwork/ij5/population.json", "cwork/ij5/pool.json",
                "cwork/ij7/population.json",
                "cwork/ij8/population.json", "cwork/ir5/pool.json",
                "cwork/ir4/pool.json", "cwork/ir3/pool.json",
                "cwork/ir2/pool.json", "cwork/ir/pool.json",
                "cwork/it/pilot-pool.json"):
        for f in globmod.glob(str(DECOMP / pat)):
            try:
                d = json.loads(Path(f).read_text())
            except Exception:
                continue
            rows = d.values() if isinstance(d, dict) else d
            for r in rows:
                if isinstance(r, dict) and "address" in r \
                        and "build" in r:
                    idx.setdefault(r["address"].lower(), r["build"])
    return idx


def active_set():
    act = set()
    for pat in ("cwork/ir8/*.json", "cwork/ln/*.json",
                "cwork/lo/*.json"):
        for f in globmod.glob(str(DECOMP / pat)):
            try:
                d = json.loads(Path(f).read_text())
            except Exception:
                continue
            rows = d.values() if isinstance(d, dict) else d
            for r in rows:
                if isinstance(r, dict) and "address" in r:
                    act.add(r["address"].lower())
    return act


def main():
    batch = json.loads((HERE / "lv-batch.json").read_text())
    records = batch["records"]
    chunk_addrs = {r["address"] for r in records}
    active = active_set()

    clean_names = {REG["entries"][a]["clean_name"]
                   for a in chunk_addrs}
    ext_pats = {a: re.compile(r"ext_" + a[2:] + r"\b")
                for a in chunk_addrs}
    name_pats = {n: re.compile(r"(?<![A-Za-z0-9_])" +
                               re.escape(n) + r"(?![A-Za-z0-9_])")
                 for n in clean_names}

    callers = {}
    skipped_active = set()
    missing_source = set()
    for addr_s, row in LED.items():
        addr = addr_s.lower()
        if addr in chunk_addrs:
            continue
        cc = row.get("c_conversion")
        if not isinstance(cc, dict) or cc.get("form") not in CONVERTED:
            continue
        src = cc.get("source")
        if not src:
            continue
        if not (DECOMP / src).exists():
            missing_source.add(addr)
            continue
        text = (DECOMP / src).read_text(errors="ignore")
        via, callees = set(), set()
        for a, p in ext_pats.items():
            if p.search(text):
                via.add("ext")
                callees.add(a)
        for n, p in name_pats.items():
            if p.search(text):
                via.add("clean-name")
                callees.add(next(
                    a for a in chunk_addrs
                    if REG["entries"][a]["clean_name"] == n))
        if not via:
            continue
        if addr in active:
            skipped_active.add(addr)
            continue
        callers[addr] = {"via": sorted(via),
                         "callees": sorted(callees)}

    done = {}
    if ROWS.exists():
        for ln in ROWS.read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                done[r["address"]] = r
    todo = [a for a in sorted(callers) if a not in done]
    total = len(callers)
    if len(todo) > CAP:
        named_binders = [a for a in todo
                         if "clean-name" in callers[a]["via"]]
        rest = [a for a in todo if a not in named_binders]
        stride = max(1, len(rest) // max(1, CAP - len(named_binders)))
        todo = sorted(named_binders +
                      rest[::stride][:CAP - len(named_binders)])
    print(f"callers: {total} distinct, {len(skipped_active)} "
          f"skipped (active set), {len(missing_source)} "
          f"converted records skipped (source missing), "
          f"gating {len(todo)}", flush=True)
    idx = build_index()
    for addr in todo:
        row_led = LED[addr]
        cc = row_led["c_conversion"]
        ent = nr.entry_for(addr)
        psb = cc.get("probe_semantic_build")
        build = psb if isinstance(psb, str) else idx.get(
            addr, "gcc13@-Os")
        prow = {"address": addr, "size": row_led["size"],
                "src": cc["source"], "build": build}
        t0 = time.time()
        try:
            assert ent is not None and ent["symbol"] in \
                nr.definition_names(DECOMP / cc["source"])
            b, b_dt = run_leg(prow, cc["source"], ent["symbol"])
            bk = keyset(b)
            standing = cc["form"]
            problems = []
            strength = {"C-byte": 3, "C-semantic": 2,
                        "C-candidate": 1}
            if strength.get(bk["verdict"], 0) < \
                    strength.get(standing, 0):
                problems.append(
                    f"verdict {bk['verdict']} weaker than "
                    f"standing {standing}")
            if bk["failures"]:
                problems.append(f"failures {bk['failures']}")
            if bk["blocks_total"] and \
                    bk["blocks_covered"] != bk["blocks_total"]:
                problems.append("partial block coverage")
            out = {"address": addr,
                   "status": "done" if not problems
                   else "baseline-not-reproduced",
                   "problems": problems, "baseline": bk,
                   "via": callers[addr]["via"],
                   "callees": callers[addr]["callees"],
                   "leg_secs": [b_dt],
                   "secs": round(time.time() - t0, 1)}
        except Exception as e:  # noqa: BLE001
            out = {"address": addr, "status": "error",
                   "error": str(e)[:500],
                   "via": callers[addr]["via"],
                   "callees": callers[addr]["callees"],
                   "secs": round(time.time() - t0, 1)}
        with ROWS.open("a") as f:
            f.write(json.dumps(out) + "\n")
        print(f"{addr} {out['status']} {out['secs']}s",
              flush=True)
    summary = {"batch_addrs": sorted(chunk_addrs),
               "distinct_callers": total,
               "skipped_active": sorted(skipped_active),
               "missing_source_skipped": len(missing_source),
               "gated_this_run": len(todo)}
    print(json.dumps(summary))


if __name__ == "__main__":
    main()
