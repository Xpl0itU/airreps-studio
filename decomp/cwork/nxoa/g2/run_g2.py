#!/usr/bin/env python3
"""Task NXOA-G2: independent re-gate of 23 OA Tier-1 rescued
records at their relocated cave addresses. Audit only.

Per record, both legs with AE2RUN_BIN pinned by the caller:
  (a) oa_gate_driver.py <addr> <span> <source> <config>
      <entry_symbol> <cave>  -> exact-hold vs ledger baseline
  (b) oa_fn_diff.py <addr> <cave> --corpora a,b,c --out f
Writes gate-*.json / fndiff-*.json / *.log and
g2-account.json under decomp/cwork/nxoa/g2/ only.
A leg that errors is retried once; a second error marks the
record INCONCLUSIVE with the error text kept."""
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
PY = sys.executable
ENV = dict(os.environ)

RECORDS = ("0x082b3e56 0x082091d8 0x0823f23c 0x082a60ea "
           "0x081cd39c 0x081ceac8 0x08217338 0x08243124 "
           "0x082431ae 0x08364e20 0x081f4618 0x081fcb3c "
           "0x082a56b0 0x081e6128 0x0824b828 0x0825644c "
           "0x082a7b70 0x082d057c 0x0829cfa8 0x082a2608 "
           "0x0821d744 0x08244bec 0x081f05d4").split()


def run(cmd, log_path):
    r = subprocess.run(cmd, capture_output=True, text=True,
                       env=ENV)
    log_path.write_text(r.stdout + r.stderr)
    return r


def gate_leg(rec):
    addr, tag = rec["entry"], rec["entry"][2:]
    cmd = [PY, str(DECOMP / "cwork" / "tools" /
                   "oa_gate_driver.py"),
           addr, str(rec["census_span"]), rec["source"],
           rec["config"], rec["entry_symbol"], rec["cave"]]
    gj, err = {}, None
    for attempt in (1, 2):
        r = run(cmd, HERE / f"gate-{tag}.log")
        try:
            gj = json.loads(r.stdout.strip().splitlines()[-1]) \
                if r.stdout.strip() else {}
        except Exception:
            gj = {}
        if gj:
            break
        err = (r.stderr or r.stdout or "no JSON on stdout") \
            .strip()[-500:]
    (HERE / f"gate-{tag}.json").write_text(json.dumps(gj, indent=1))
    return gj, err


def fndiff_leg(rec):
    addr, tag = rec["entry"], rec["entry"][2:]
    out = HERE / f"fndiff-{tag}.json"
    cmd = [PY, str(DECOMP / "cwork" / "tools" / "oa_fn_diff.py"),
           addr, rec["cave"], "--corpora", "a,b,c",
           "--out", str(out)]
    fres, err = {}, None
    for attempt in (1, 2):
        r = run(cmd, HERE / f"fndiff-{tag}.log")
        try:
            fres = json.loads(out.read_text())["results"][0]
        except Exception:
            fres = {}
        if fres:
            break
        err = (r.stderr or r.stdout or "no report file") \
            .strip()[-500:]
    return fres, err


def main():
    assert ENV.get("AE2RUN_BIN"), "AE2RUN_BIN must be pinned"
    manifest = {r["entry"]: r for r in json.loads(
        (DECOMP / "cwork" / "oa" / "tier1" /
         "tier1-manifest.json").read_text())}
    rows = []
    for addr in RECORDS:
        rec = manifest[addr]
        b = rec["baseline"]
        row = {"entry": addr, "cave": rec["cave"],
               "baseline": b}
        gj, gerr = gate_leg(rec)
        row["gate"] = gj
        row["gate_error"] = gerr if not gj else None
        row["exact_hold"] = bool(gj) and \
            gj.get("comparable", -1) >= b["comparable"] and \
            gj.get("failures", 1) == 0 and \
            gj.get("blocks_covered") == gj.get("blocks_total") and \
            gj.get("blocks_total", -1) >= b["blocks_total"] and \
            gj.get("verdict") == b["tier"]
        fj, ferr = fndiff_leg(rec)
        row["fndiff_error"] = ferr if not fj else None
        row["fndiff"] = {k: fj.get(k) for k in
                          ("corpora", "comparable_total",
                           "divergent_cases", "verdict", "reason")}
        row["fndiff_verdict"] = fj.get("verdict")
        div = sum(c.get("divergent", 0) for c in
                  (fj.get("corpora") or {}).values()
                  if isinstance(c, dict))
        if not gj or not fj:
            row["disposition"] = "INCONCLUSIVE"
            row["reason"] = ("gate error: " + str(gerr)) if not gj \
                else ("fn_diff error: " + str(ferr))
        elif not row["exact_hold"]:
            row["disposition"] = "CONVICTS-OA"
            row["reason"] = (
                f"gate exact-hold failed: comparable "
                f"{gj.get('comparable')} vs baseline "
                f"{b['comparable']}, failures "
                f"{gj.get('failures')}, blocks "
                f"{gj.get('blocks_covered')}/{gj.get('blocks_total')} "
                f"vs baseline {b['blocks_total']}, verdict "
                f"{gj.get('verdict')} vs tier {b['tier']}")
        elif row["fndiff_verdict"] != "IDENTICAL" or div:
            row["disposition"] = "CONVICTS-OA"
            row["reason"] = (f"fn_diff verdict "
                             f"{row['fndiff_verdict']}, divergent "
                             f"cases total {div}")
        else:
            row["disposition"] = "CONFIRMS-OA"
            row["reason"] = "gate exact-hold + fn_diff IDENTICAL"
        rows.append(row)
        print(addr, row["disposition"], row["reason"], flush=True)
        (HERE / "g2-account.json").write_text(
            json.dumps(rows, indent=1))
    print("done", {d: sum(1 for r in rows
                          if r["disposition"] == d)
                   for d in ("CONFIRMS-OA", "CONVICTS-OA",
                             "INCONCLUSIVE")})


if __name__ == "__main__":
    main()
