#!/usr/bin/env python3
"""Task IT2 gate runner (B1 chunks) — Task IT's pilot gate,
unchanged in criteria.

Usage: it2_run.py <chunk-file.json>

For every record in the chunk: a baseline leg (shipped
source, shipped symbol) and a variant leg (migrated source
under variants/, registry clean name), both through
fw_opt_driver.py. The record holds iff

  * the baseline reproduces the record's standing form
    (verdict tier at equal or stronger strength than the
    ledger form, zero failures, full block coverage where
    the verdict carries blocks), and
  * the variant matches the baseline exactly: verdict,
    comparable, failures, block coverage and candidate
    .text bytes.

The runner also asserts the registry derivation route
in-process: the registered symbol is what the baseline text
defines, the registered clean name is what the variant text
defines. Records whose variants carry leftovers (per the
chunk's variant-report) are recorded as deferred-leftovers
without running legs. Rows append to it2-rows.jsonl; re-runs
skip finished addresses. Nothing in src/ is modified.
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
LED = json.loads((DECOMP / "ledger.json").read_text())
ROWS = HERE / "it2-rows.jsonl"
DRIVER = DECOMP / "tools/fw-opt/fw_opt_driver.py"


def run_leg(row, src_rel, symbol):
    cmd = [str(PY), str(DRIVER),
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
    chunk_path = Path(sys.argv[1])
    chunk = json.loads(chunk_path.read_text())
    pool = chunk["records"] if isinstance(chunk, dict) else chunk
    report = json.loads(
        (HERE / f"variant-report-{chunk_path.stem}.json")
        .read_text())
    done = {}
    if ROWS.exists():
        for ln in ROWS.read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                done[r["address"]] = r
    for row in sorted(pool, key=lambda r: r["address"]):
        addr = row["address"]
        if addr in done and done[addr].get("status") in (
                "done", "validation-failed", "deferred-leftovers"):
            continue
        rep = report.get(addr, {})
        if rep.get("leftovers_underscore_hex") or \
                rep.get("leftovers_ext") or rep.get("error"):
            out = {"address": addr, "kind": "c",
                   "status": "deferred-leftovers",
                   "problems": [rep]}
            with ROWS.open("a") as f:
                f.write(json.dumps(out) + "\n")
            print(f"{addr} deferred-leftovers", flush=True)
            continue
        t0 = time.time()
        try:
            var_rel = f"cwork/it2/variants/{addr}.c"
            deriv = {
                "base": registry_derivation(
                    DECOMP / row["src"], addr),
                "var": registry_derivation(
                    DECOMP / var_rel, addr)}
            assert deriv["base"] == row["symbol_base"], deriv
            assert deriv["var"] == row["symbol_var"], deriv
            b, b_dt = run_leg(row, row["src"], row["symbol_base"])
            v, v_dt = run_leg(row, var_rel, row["symbol_var"])
            bk, vk = keyset(b), keyset(v)
            standing = LED[addr]["c_conversion"]["form"]
            problems = []
            strength = {"C-byte": 3, "C-semantic": 2,
                        "C-candidate": 1}
            if strength.get(bk["verdict"], 0) < \
                    strength.get(standing, 0):
                problems.append(
                    f"baseline verdict {bk['verdict']} weaker "
                    f"than standing {standing}")
            if bk["failures"]:
                problems.append(
                    f"baseline failures {bk['failures']}")
            if bk["blocks_total"] and \
                    bk["blocks_covered"] != bk["blocks_total"]:
                problems.append("baseline partial block coverage")
            for k in bk:
                if bk[k] != vk[k]:
                    problems.append(f"{k}: base {bk[k]!r} "
                                    f"!= var {vk[k]!r}")
            out = {"address": addr, "kind": "c",
                   "status": "done" if not problems
                   else "validation-failed",
                   "problems": problems, "deriv": deriv,
                   "baseline": bk, "variant": vk,
                   "leg_secs": [b_dt, v_dt],
                   "secs": round(time.time() - t0, 1)}
        except Exception as e:  # noqa: BLE001
            out = {"address": addr, "kind": "c",
                   "status": "error", "error": str(e)[:500],
                   "secs": round(time.time() - t0, 1)}
        with ROWS.open("a") as f:
            f.write(json.dumps(out) + "\n")
        print(f"{addr} {out['status']} "
              f"{out.get('problems', '')} {out['secs']}s",
              flush=True)


if __name__ == "__main__":
    main()
