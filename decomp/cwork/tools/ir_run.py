#!/usr/bin/env python3
"""ir_run — Task IR pilot orchestrator.

Per record: baseline via fw_opt_driver.py on the shipped
readable C (must reproduce the ledger standing, else a
baseline exclusion in the IE/IF recipe-sensitivity
sense); variant via fw_opt_driver_rs.py on the record's
Rust port at decomp/src/rust/<symbol>.rs. The IR gate:
keep iff the variant's verdict tier is at least the
baseline's, comparable counts are equal, failures are
0 and blocks covered are at least baseline. Anything
less discards the port (the C stays). A variant-leg
driver failure is a REFUSAL (rustc error, FP libcall
scan, _link_extract's undefined-symbol refusal) —
recorded with its error, no verdict manufactured —
unless the error names the daemon/admission layer, in
which case the whole run aborts (fail-closed: no
verdict may rest on a dead fast path).

Usage:
  ir_run.py <selection.json> <table.json>
Selection rows: {address, size, source, symbol, build,
form} (source/build/form from the ledger + size-ledger
resolution, as in RESULTS-IR §4). Optional per-row
`rs_symbol`: the Rust port's entry symbol —
`fn_<addr8>` or `<descriptive_snake>__<addr8>` under
the maintainer's naming rule (RESULTS-IR §2). The
baseline leg always uses `symbol` (the C tree's entry
name); the variant leg uses `rs_symbol` and reads
src/rust/<rs_symbol>.rs. Defaults to `symbol`.
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
C_DRIVER = DECOMP / "tools" / "fw-opt" / "fw_opt_driver.py"
RS_DRIVER = DECOMP / "tools" / "fw-opt" / "fw_opt_driver_rs.py"

TIER = {"C-byte": 4, "C-semantic": 3, "coverage-partial": 2,
        "no-comparable": 1, "FAIL": 0}
DAEMON_WORDS = ("ae2run", "admission", "daemon", "resolver",
                "gv_admit", "connection refused")


def run_driver(driver, addr, size, src_rel, build, symbol):
    t0 = time.time()
    p = subprocess.run(
        [str(PY), str(driver), addr, str(size), src_rel,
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
    sel = json.loads(Path(sys.argv[1]).read_text())
    out_path = Path(sys.argv[2])
    rows = []
    t_start = time.time()
    for rec in sel:
        addr = rec["address"]
        symbol = rec["symbol"]
        rs_symbol = rec.get("rs_symbol") or symbol
        rs_rel = f"src/rust/{rs_symbol}.rs"
        row = {"address": addr, "symbol": symbol,
               "rs_symbol": rs_symbol,
               "size": rec["size"], "build": rec["build"],
               "standing": rec["form"], "tranche": rec.get("tranche")}
        base, err, dt = run_driver(C_DRIVER, addr, rec["size"],
                                   rec["source"], rec["build"],
                                   symbol)
        row["baseline_secs"] = dt
        if base is None:
            row["decision"] = "ABORT"
            row["error"] = err
            rows.append(row)
            print(f"{addr} BASELINE DRIVER FAILED — aborting\n{err}",
                  flush=True)
            break
        row["baseline"] = base
        if base["verdict"] != rec["form"] or base["failures"] != 0:
            row["decision"] = "baseline-exclusion"
            rows.append(row)
            print(f"{addr} baseline {base['verdict']} "
                  f"{base['comparable']}/{base['failures']} != "
                  f"standing {rec['form']} — excluded", flush=True)
            continue
        if not (DECOMP / rs_rel).exists():
            row["decision"] = "not-ported"
            rows.append(row)
            print(f"{addr} no Rust port staged — skipped",
                  flush=True)
            continue
        var, err, dt = run_driver(RS_DRIVER, addr, rec["size"],
                                  rs_rel, rec["build"], rs_symbol)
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
        row["delta_text_bytes"] = var["cand_text_bytes"] - base["cand_text_bytes"]
        print(f"{addr} base {base['verdict']} {base['comparable']}/"
              f"{base['failures']} {base['blocks_covered']}/"
              f"{base['blocks_total']} {base['cand_text_bytes']}B -> "
              f"rs {var['verdict']} {var['comparable']}/"
              f"{var['failures']} {var['blocks_covered']}/"
              f"{var['blocks_total']} {var['cand_text_bytes']}B "
              f"({row['delta_text_bytes']:+d}) {row['decision']}",
              flush=True)
        rows.append(row)
    table = {"tool": "ir_run", "rows": rows,
             "wall_secs": round(time.time() - t_start, 1)}
    out_path.write_text(json.dumps(table, indent=1) + "\n")
    keeps = sum(1 for r in rows if r["decision"] == "keep")
    print(f"done: {keeps} keeps of {len(rows)} rows; "
          f"table at {out_path}")


if __name__ == "__main__":
    main()
