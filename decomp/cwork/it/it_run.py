#!/usr/bin/env python3
"""Task IT pilot gate runner.

For every pilot record: a baseline leg (shipped source, shipped
symbol) and a variant leg (migrated source under variants/,
registry clean name), both through the standard drivers. The
record holds iff

  * the baseline reproduces the record's standing form
    (verdict tier == ledger form, zero failures, full block
    coverage where the verdict carries blocks), and
  * the variant matches the baseline exactly: verdict,
    comparable, failures, block coverage and candidate .text
    bytes.

For C records the runner also asserts the registry derivation
route in-process: gi_formed.entry_for(baseline text) is the
shipped symbol and gi_formed.entry_for(variant text) is the
clean name. For Rust records it asserts the variant defines
the clean entry symbol (the adapter takes the symbol by argv).

Rows are appended to it-rows.jsonl; re-runs skip finished
addresses. Nothing in src/ is modified.
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import name_registry as nr  # noqa: E402


def registry_derivation(text_path, addr):
    """Mirror of the gi_formed Task IT block: the registered
    symbol when the source defines it, else the registered
    clean name when the source defines that, else None (the
    legacy text derivation stands)."""
    ent = nr.entry_for(addr)
    if ent is None:
        return None
    defs = nr.definition_names(text_path)
    if ent["symbol"] in defs:
        return ent["symbol"]
    if ent["clean_name"] in defs:
        return ent["clean_name"]
    return None

PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
POOL = json.loads((HERE / "pilot-pool.json").read_text())
LED = json.loads((DECOMP / "ledger.json").read_text())
ROWS = HERE / "it-rows.jsonl"
DRIVER = {"c": "tools/fw-opt/fw_opt_driver.py",
          "rs": "tools/fw-opt/fw_opt_driver_rs.py"}


def run_leg(row, src_rel, symbol):
    cmd = [str(PY), str(DECOMP / DRIVER[row["kind"]]),
           row["address"], str(row["size"]), src_rel,
           row["build"], symbol]
    t0 = time.time()
    p = subprocess.run(cmd, cwd=ROOT, capture_output=True,
                       text=True, timeout=1800)
    dt = round(time.time() - t0, 1)
    line = (p.stdout or "").strip().splitlines()
    if not line:
        raise RuntimeError(
            f"driver empty output rc={p.returncode}: "
            f"{(p.stderr or '')[-400:]}")
    return json.loads(line[-1]), dt


def keyset(d):
    return {k: d.get(k) for k in
            ("verdict", "tier", "comparable", "failures",
             "blocks_covered", "blocks_total", "cand_text_bytes",
             "byte_identical")}


def main():
    done = {}
    if ROWS.exists():
        for ln in ROWS.read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                done[r["address"]] = r
    for addr, row in sorted(POOL.items()):
        if addr in done and done[addr].get("status") in (
                "done", "validation-failed"):
            continue
        t0 = time.time()
        try:
            base_text = (DECOMP / row["src"]).read_text()
            var_rel = f"cwork/it/variants/{addr}." + \
                ("rs" if row["kind"] == "rs" else "c")
            var_text = (DECOMP / var_rel).read_text()
            deriv = {}
            if row["kind"] == "c":
                deriv = {
                    "base": registry_derivation(
                        DECOMP / row["src"], addr),
                    "var": registry_derivation(
                        DECOMP / var_rel, addr)}
                assert deriv["base"] == row["symbol_base"], deriv
                assert deriv["var"] == row["symbol_var"], deriv
            else:
                assert f"fn {row['symbol_base']}(" in base_text
                assert f"fn {row['symbol_var']}(" in var_text
                deriv = {"base": row["symbol_base"],
                         "var": row["symbol_var"]}
            b, b_dt = run_leg(row, row["src"], row["symbol_base"])
            v, v_dt = run_leg(row, var_rel, row["symbol_var"])
            bk, vk = keyset(b), keyset(v)
            standing = LED[addr]["c_conversion"]["form"]
            problems = []
            # The baseline must reproduce the standing form at
            # equal or stronger tier: IJ5-era restatements stand
            # as C-semantic in the ledger while their sources
            # still prove C-byte in fact (the stronger verdict
            # is the recorded proof for those rows).
            strength = {"C-byte": 3, "C-semantic": 2,
                        "C-candidate": 1}
            if strength.get(bk["verdict"], 0) < \
                    strength.get(standing, 0):
                problems.append(
                    f"baseline verdict {bk['verdict']} weaker "
                    f"than standing {standing}")
            if bk["failures"]:
                problems.append(f"baseline failures {bk['failures']}")
            if bk["blocks_total"] and \
                    bk["blocks_covered"] != bk["blocks_total"]:
                problems.append("baseline partial block coverage")
            for k in bk:
                if bk[k] != vk[k]:
                    problems.append(f"{k}: base {bk[k]!r} "
                                    f"!= var {vk[k]!r}")
            out = {"address": addr, "kind": row["kind"],
                   "status": "done" if not problems
                   else "validation-failed",
                   "problems": problems, "deriv": deriv,
                   "baseline": bk, "variant": vk,
                   "leg_secs": [b_dt, v_dt],
                   "secs": round(time.time() - t0, 1)}
        except Exception as e:  # noqa: BLE001
            out = {"address": addr, "kind": row["kind"],
                   "status": "error", "error": str(e)[:500],
                   "secs": round(time.time() - t0, 1)}
        with ROWS.open("a") as f:
            f.write(json.dumps(out) + "\n")
        print(f"{addr} {out['status']} "
              f"{out.get('problems', '')} {out['secs']}s",
              flush=True)


if __name__ == "__main__":
    main()
