#!/usr/bin/env python3
"""fw_diag2 — Task FW: failing-case exit diagnostics for the
records whose all-zero fw_diag did not confirm the pure
ABIEXIT shape (abiexit False/None in adjudication-fw-raw).
Runs fw_readjudicate.exit_diag on the record's first
failing case (parsed from fail_detail) and stores the
result as fw_diag_fc in the raw file, in place.
Run with the decomp-tools venv python."""
import importlib.util
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


fwr = _load("fw_readjudicate", "fw_readjudicate.py")


def main():
    rawp = HERE.parent / "adjudication-fw-raw.json"
    raw = json.loads(rawp.read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        d = json.loads((HERE.parent / f).read_text())
        for a in raw:
            if a in d:
                priors[a] = d[a]
    img = cprobe.IMAGE.read_bytes()
    for addr_s, r in sorted(raw.items()):
        fd = r.get("fail_detail") or ""
        if "differs" not in fd:
            continue
        if r.get("fw_diag", {}).get("abiexit"):
            continue
        m = re.search(r"case ([a-z0-9\-]+)", fd)
        case = m.group(1) if m else "all-zero"
        if case not in dict(fwr.ft.PROFILES):
            print(addr_s, "case", case, "not a profile; skipped")
            continue
        addr = int(addr_s, 16)
        size = led[addr_s]["size"]
        sc = priors[addr_s].get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        idx = 1000 + [n for n, _ in fwr.ft.PROFILES].index(case)
        d = fwr.exit_diag(addr, size, img, priors[addr_s],
                          case_name=case, case_idx=idx)
        d["case"] = case
        r["fw_diag_fc"] = d
        print(addr_s, case, "diffs", d.get("diffs"),
              "sp", d.get("sp_diff"), "mem", d.get("mem_diff"),
              "abi", d.get("abiexit"), flush=True)
        rawp.write_text(json.dumps(raw, indent=1))
    print("done")


if __name__ == "__main__":
    main()
