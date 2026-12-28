#!/usr/bin/env python3
"""ix_run — Task IX idiom-v2 adjudication.
Baseline leg: fw_opt_driver_rs.py on the snapshot of the CURRENT
port (iv/before/). Variant leg: same driver on the refactored port
(iv/variants/). Keep iff variant tier >= baseline tier, comparable
equal, 0 failures, blocks covered >= baseline. A driver failure on
either leg is a refusal (recorded, no verdict); a daemon-layer
failure aborts the run (fail-closed).
Usage: ix_run.py <selection.json> <table.json> [--variant-only]
Selection rows: {address, size, build, base_symbol, var_symbol}."""
import json, subprocess, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
PY = Path.home() / "workspace/airreps/decomp-tools" / "venv" / "bin" / "python3"
RS_DRIVER = DECOMP / "tools" / "fw-opt" / "fw_opt_driver_rs.py"
TIER = {"C-byte": 4, "C-semantic": 3, "coverage-partial": 2,
        "no-comparable": 1, "FAIL": 0}
DAEMON_WORDS = ("ae2run", "admission", "daemon", "resolver",
                "gv_admit", "connection refused")

def run_driver(addr, size, src_rel, build, symbol):
    t0 = time.time()
    p = subprocess.run([str(PY), str(RS_DRIVER), addr, str(size),
                        src_rel, build, symbol],
                       capture_output=True, text=True, cwd=REPO)
    dt = round(time.time() - t0, 1)
    line = None
    for ln in reversed(p.stdout.splitlines()):
        if ln.strip().startswith("{"):
            line = ln; break
    if p.returncode != 0 or line is None:
        tail = "\n".join((p.stderr or "").splitlines()[-4:])
        return None, tail, dt
    return json.loads(line), None, dt

def main():
    sel = json.loads(Path(sys.argv[1]).read_text())
    out_path = Path(sys.argv[2])
    variant_only = "--variant-only" in sys.argv
    rows = []
    if variant_only and out_path.exists():
        rows = json.loads(out_path.read_text())["rows"]
    by_addr = {r["address"]: r for r in rows}
    t_start = time.time()
    for rec in sel:
        addr = rec["address"]
        row = by_addr.get(addr, {"address": addr,
                    "base_symbol": rec["base_symbol"],
                    "var_symbol": rec["var_symbol"],
                    "size": rec["size"], "build": rec["build"]})
        if not variant_only:
            base, err, dt = run_driver(addr, rec["size"],
                f"cwork/ix/before/{rec['base_symbol']}.rs",
                rec["build"], rec["base_symbol"])
            row["baseline_secs"] = dt
            if base is None:
                row["decision"] = "ABORT"; row["error"] = err
                rows = [by_addr.get(r["address"], r) for r in rows] if rows else [row]
                by_addr[addr] = row
                print(f"{addr} BASELINE DRIVER FAILED\n{err}", flush=True)
                break
            row["baseline"] = base
            print(f"{addr} baseline {base['verdict']} "
                  f"{base['comparable']}/{base['failures']} "
                  f"{base['blocks_covered']}/{base['blocks_total']} "
                  f"{base['cand_text_bytes']}B", flush=True)
            by_addr[addr] = row
        else:
            if "variant" in row or row.get("decision") in (
                    "keep", "discard", "refused"):
                print(f"{addr} already adjudicated — skipped", flush=True)
                by_addr[addr] = row
                continue
            if "baseline" not in row:
                print(f"{addr} no baseline stored — skipped", flush=True)
                continue
            base = row["baseline"]
            var, err, dt = run_driver(addr, rec["size"],
                f"cwork/ix/variants/{rec['var_symbol']}.rs",
                rec["build"], rec["var_symbol"])
            row["variant_secs"] = dt
            if var is None:
                if any(w in (err or "").lower() for w in DAEMON_WORDS):
                    row["decision"] = "ABORT"; row["error"] = err
                    print(f"{addr} DAEMON-LAYER FAILURE\n{err}", flush=True)
                    by_addr[addr] = row
                    break
                row["decision"] = "refused"; row["error"] = err
                print(f"{addr} REFUSED: {(err or '').splitlines()[-1]}", flush=True)
                by_addr[addr] = row
                continue
            row["variant"] = var
            keep = (TIER.get(var["verdict"], 0) >= TIER.get(base["verdict"], 0)
                    and var["comparable"] == base["comparable"]
                    and var["failures"] == 0
                    and var["blocks_covered"] >= base["blocks_covered"])
            row["decision"] = "keep" if keep else "discard"
            row["delta_text_bytes"] = var["cand_text_bytes"] - base["cand_text_bytes"]
            print(f"{addr} base {base['verdict']} {base['comparable']}/"
                  f"{base['failures']} -> rs {var['verdict']} "
                  f"{var['comparable']}/{var['failures']} "
                  f"{var['blocks_covered']}/{var['blocks_total']} "
                  f"{var['cand_text_bytes']}B ({row['delta_text_bytes']:+d}) "
                  f"{row['decision']}", flush=True)
            by_addr[addr] = row
        out_path.write_text(json.dumps(
            {"tool": "ix_run", "rows": [by_addr[a] for a in
             sorted(by_addr)]}, indent=1) + "\n")
    print(f"done; table at {out_path}")

if __name__ == "__main__":
    main()
