#!/usr/bin/env python3
"""Task JD gating runner — modelled on ij/driver_run.py and
ir_run.py. Per record: baseline via the driver on the
shipped source; the JD variant swapped in at the shipped
path (so relative includes / #[path] resolve exactly as
they will in the tree), adjudicated, restored byte-verified.
Keep iff the variant exact-holds vs the fresh baseline:
tier >= baseline, comparable equal, 0 failures, blocks
covered >= baseline. A baseline that does not reproduce
its standing (tier below the ledger form for C; failures
or a sub-C-semantic tier for Rust) is a baseline-exclusion:
the variant is not run and the record stands.

Usage: jd_run.py <c|rs> <selection.json> <table.json> [addr ...]
"""
import hashlib
import json
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[3]
DECOMP = REPO / "decomp"
JD = DECOMP / "cwork" / "jd"
PY = Path.home() / "workspace/airreps/decomp-tools" / "venv" / "bin" / "python3"
C_DRIVER = DECOMP / "tools/fw-opt/fw_opt_driver.py"
RS_DRIVER = DECOMP / "tools/fw-opt/fw_opt_driver_rs.py"
TIER = {"C-byte": 4, "C-semantic": 3, "coverage-partial": 2,
        "no-comparable": 1, "FAIL": 0}
DAEMON_WORDS = ("ae2run", "admission", "daemon", "resolver",
                "gv_admit", "connection refused")


def run_driver(driver, addr, size, src_rel, build, symbol):
    t0 = time.time()
    p = subprocess.run([str(PY), str(driver), addr, str(size), src_rel,
                        build, symbol],
                       capture_output=True, text=True, cwd=REPO)
    dt = round(time.time() - t0, 1)
    line = None
    for ln in reversed(p.stdout.splitlines()):
        if ln.strip().startswith("{"):
            line = ln
            break
    if p.returncode != 0 or line is None:
        tail = "\n".join((p.stderr or "").splitlines()[-4:])
        return None, tail, dt
    return json.loads(line), None, dt


def main():
    kind = sys.argv[1]
    sel = json.load(open(sys.argv[2]))
    out_path = Path(sys.argv[3])
    only = set(sys.argv[4:])
    if only:
        sel = [r for r in sel if r["address"] in only]
    driver = C_DRIVER if kind == "c" else RS_DRIVER
    rows = []
    for rec in sel:
        addr = rec["address"]
        if kind == "c":
            src_rel = rec["src"]
            ship = DECOMP / src_rel
            build = rec["build"]
            symbol = rec["symbol"]
            standing = rec["form"]
        else:
            src_rel = f"src/rust/{rec['file']}"
            ship = DECOMP / src_rel
            build = "gcc13@-Os"
            symbol = rec["symbol"]
            standing = "C-semantic"
        row = {"address": addr, "kind": kind, "src": src_rel,
               "size": rec["size"], "standing": standing}
        base, err, dt = run_driver(driver, addr, rec["size"], src_rel,
                                   build, symbol)
        row["baseline_secs"] = dt
        if base is None:
            row["decision"] = "ABORT"
            row["error"] = err
            rows.append(row)
            print(f"{addr} BASELINE DRIVER FAILED — aborting\n{err}",
                  flush=True)
            break
        row["baseline"] = base
        if (TIER.get(base["verdict"], 0) < TIER.get(standing, 0)
                or base["failures"] != 0):
            row["decision"] = "baseline-exclusion"
            rows.append(row)
            print(f"{addr} baseline {base['verdict']} "
                  f"{base['comparable']}/{base['failures']} != standing "
                  f"{standing} — excluded", flush=True)
            continue
        vf = JD / "variants" / (addr + (".c" if kind == "c" else ".rs"))
        orig = ship.read_bytes()
        ship.write_bytes(vf.read_bytes())
        try:
            var, err, dt = run_driver(driver, addr, rec["size"], src_rel,
                                      build, symbol)
        finally:
            ship.write_bytes(orig)
        assert ship.read_bytes() == orig, f"{addr} restore failed"
        row["variant_secs"] = dt
        if var is None:
            if any(w in (err or "").lower() for w in DAEMON_WORDS):
                row["decision"] = "ABORT"
                row["error"] = err
                rows.append(row)
                print(f"{addr} DAEMON-LAYER FAILURE — aborting\n{err}",
                      flush=True)
                break
            row["decision"] = "refused"
            row["error"] = err
            rows.append(row)
            print(f"{addr} REFUSED: {(err or '').splitlines()[-1]}",
                  flush=True)
            continue
        row["variant"] = var
        keep = (TIER.get(var["verdict"], 0) >= TIER.get(base["verdict"], 0)
                and var["comparable"] == base["comparable"]
                and var["failures"] == 0
                and var["blocks_covered"] >= base["blocks_covered"])
        row["decision"] = "keep" if keep else "discard"
        row["delta_text_bytes"] = (var["cand_text_bytes"]
                                   - base["cand_text_bytes"])
        print(f"{addr} base {base['verdict']} {base['comparable']}/"
              f"{base['failures']} {base['blocks_covered']}/"
              f"{base['blocks_total']} {base['cand_text_bytes']}B -> "
              f"var {var['verdict']} {var['comparable']}/"
              f"{var['failures']} {var['blocks_covered']}/"
              f"{var['blocks_total']} {var['cand_text_bytes']}B "
              f"({row['delta_text_bytes']:+d}) {row['decision']}",
              flush=True)
        rows.append(row)
    table = {"tool": "jd_run", "kind": kind, "rows": rows,
             "wall_secs": round(time.time() - (rows[0].get('_t0', 0) or 0), 1)
             if rows else 0}
    out_path.write_text(json.dumps(table, indent=1) + "\n")
    keeps = sum(1 for r in rows if r["decision"] == "keep")
    print(f"done: {keeps} keeps of {len(rows)} rows; table at {out_path}")


if __name__ == "__main__":
    main()
