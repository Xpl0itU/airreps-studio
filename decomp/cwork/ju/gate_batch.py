#!/usr/bin/env python3
"""Task JU: baseline+variant gate pairs for a list of
records (addr given on argv). Exact-hold comparison:
verdict, comparable, failures, blocks covered/total."""
import json, subprocess, sys
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
audit = {}
for ln in open(DECOMP / "cwork/jc/census-rows.jsonl"):
    r = json.loads(ln)
    audit[r["addr"]] = {"census_span": r["span"], "entry": r["entry"],
                        "source": r["source"]}
# newcomers refused at the object audit have no census_span
# in audit209; spans/entries from the ledger census itself
audit.setdefault("0x08218d80", {"census_span": 102,
                 "entry": "fn_08218d80",
                 "source": "src/rust/fn_08218d80.rs"})
audit.setdefault("0x0826eba0", {"census_span": 114,
                 "entry": "fn_0826eba0",
                 "source": "src/rust/fn_0826eba0.rs"})
audit.setdefault("0x0829afd0", {"census_span": 338,
                 "entry": "fn_0829afd0",
                 "source": "src/rust/fn_0829afd0.rs"})
audit.setdefault("0x0824511c", {"census_span": 106,
                 "entry": "pack_fields_and_send__0824511c",
                 "source": "src/rust/pack_fields_and_send__0824511c.rs"})
G = DECOMP / "cwork/ju/gates"

def run(addr, size, src, entry, tag):
    dest = G / f"{addr}-{tag}.json"
    if dest.exists():
        return json.loads(dest.read_text())
    r = subprocess.run([PY, str(DECOMP / "cwork/ju/ju_gate.py"),
                        addr, str(size), src, "gcc13@-Os", entry, tag],
                       capture_output=True, text=True, cwd=DECOMP)
    lines = [ln for ln in r.stdout.splitlines() if ln.startswith("{")]
    if not lines:
        return {"error": r.stdout[-300:] + r.stderr[-300:]}
    return json.loads(lines[-1])

for addr in sys.argv[1:]:
    row = audit[addr]
    span, entry, src = row["census_span"], row["entry"], row["source"]
    variant = f"cwork/ju/variants/{Path(src).name}"
    b = run(addr, span, src, entry, "base")
    v = run(addr, span, variant, entry, "ju")
    if "error" in b or "error" in v:
        print(addr, "DRIVER ERROR", b.get("error", ""), v.get("error", ""), flush=True)
        continue
    keys = ["verdict", "comparable", "failures", "blocks_total", "blocks_covered"]
    hold = all(b[k] == v[k] for k in keys) and v["failures"] == 0
    print(addr, "HOLD" if hold else "NOT-HOLD",
          {k: (b[k], v[k]) for k in keys if b[k] != v[k]} or "identical",
          f"text {b['cand_text_bytes']}->{v['cand_text_bytes']}", flush=True)
