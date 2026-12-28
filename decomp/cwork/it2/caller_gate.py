#!/usr/bin/env python3
"""Task IT2 caller spot-gates.

Usage: caller_gate.py <chunk-file.json>

Affected callers of a chunk = converted records outside the
150-record batch whose CURRENT source binds a chunk record,
by ext_<addr> or by its registry clean name (the latter
covers callers migrated earlier — the pilot's and this
batch's earlier chunks). Callers in another tranche's active
set are counted and skipped (their sources are in flight).

Each gated caller gets a BASELINE leg only (its shipped
source, its registered symbol) through fw_opt_driver.py,
checked with the gate's baseline criteria: verdict tier at
equal or stronger strength than its ledger standing, zero
failures, full block coverage where the verdict carries
blocks. A caller's source and bindings are untouched by the
callee's migration (bindings resolve by address / by the
registry's stable name->address map), so a baseline failure
here is a pre-existing chain property of the caller, reported
as such — it does not block the chunk (Task IS precedent).

Cap: if distinct callers exceed 48, a deterministic
address-ordered stride sample of 48 is gated (clean-name
binders always included). Rows append to caller-rows.jsonl;
re-runs skip finished addresses.
"""
import json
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
from it2_run import run_leg, keyset  # noqa: E402

CONVERTED = {"C-byte", "C-semantic", "C-semantic (out-of-census)"}
CAP = 48
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
LED = json.loads((DECOMP / "ledger.json").read_text())
REG = json.loads((DECOMP / "cleanup" / "name-registry.json").read_text())
ROWS = HERE / "caller-rows.jsonl"


def load(p):
    return json.loads((DECOMP / p).read_text())


def build_index():
    idx = {}
    import glob as globmod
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


def main():
    chunk = json.loads(Path(sys.argv[1]).read_text())
    records = chunk["records"] if isinstance(chunk, dict) else chunk
    chunk_addrs = {r["address"] for r in records}
    b1 = json.loads((HERE / "b1-order.json").read_text())
    batch_addrs = {r["address"] for r in b1["batch"]}

    active = set()
    for f in ("cwork/ij6/attempt-drawn.json",):
        active |= {d["address"].lower() for d in load(f)}
    for f in ("cwork/ir5/pool.json", "cwork/ir5/draw.json"):
        active |= {d["address"].lower() for d in load(f)}
    for f in ("cwork/iv2/sel-b1.json", "cwork/iv2/sel-b2.json",
              "cwork/iv2/sel-b3.json", "cwork/iv2/sel-b4.json",
              "cwork/iv2/sel-batch2.json"):
        active |= {d["address"].lower() for d in load(f)}

    clean_names = {REG["entries"][a]["clean_name"]
                   for a in chunk_addrs}
    ext_pats = {a: re.compile(r"ext_" + a[2:] + r"\b")
                for a in chunk_addrs}
    name_pats = {n: re.compile(r"(?<![A-Za-z0-9_])" +
                               re.escape(n) + r"(?![A-Za-z0-9_])")
                 for n in clean_names}

    callers = {}   # addr -> {"via": set, "callees": set}
    skipped_active = set()
    for addr_s, row in LED.items():
        addr = addr_s.lower()
        if addr in batch_addrs or addr in chunk_addrs:
            continue
        cc = row.get("c_conversion")
        if not isinstance(cc, dict) or cc.get("form") not in CONVERTED:
            continue
        src = cc.get("source")
        if not src or not (DECOMP / src).exists():
            continue
        text = (DECOMP / src).read_text(errors="ignore")
        via, callees = set(), set()
        for a, p in ext_pats.items():
            if p.search(text):
                via.add("ext"); callees.add(a)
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
          f"skipped (active set), gating {len(todo)}")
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
    summary = {"chunk_addrs": sorted(chunk_addrs),
               "distinct_callers": total,
               "skipped_active": sorted(skipped_active),
               "gated_this_run": len(todo)}
    print(json.dumps(summary))


if __name__ == "__main__":
    main()
