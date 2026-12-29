#!/usr/bin/env python3
"""Task MF daemon cross-validation.

The iv4-wt ae2run binary LV pinned dies with SIGILL on the
current host (see RESULTS-MF); MF's gates use a daemon
rebuilt in this worktree from the committed source via
tools/ae2run/build.sh. Before trusting it, prove verdict
equivalence with LV's pinned daemon on records LV already
gated: for 3 LV "done" records, a fresh leg on the CURRENT
tree (migrated source, registry clean name — exactly the
inputs of LV's variant leg) must reproduce LV's recorded
variant keyset exactly.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
from mf_run import run_leg, keyset  # noqa: E402

lv_rows = {}
for ln in (DECOMP / "cwork" / "lv" / "lv-rows.jsonl") \
        .read_text().splitlines():
    if ln.strip():
        r = json.loads(ln)
        lv_rows[r["address"]] = r
lv_batch = {r["address"]: r for r in json.loads(
    (DECOMP / "cwork" / "lv" / "lv-batch.json")
    .read_text())["records"]}
led = json.loads((DECOMP / "ledger.json").read_text())

picks = [a for a, r in sorted(lv_rows.items())
         if r.get("status") == "done"
         and "gate_address" not in lv_batch[a]][:3]
out = {}
ok = True
for addr in picks:
    brow = lv_batch[addr]
    row = {"address": addr, "size": brow["size"],
           "build": brow["build"]}
    src = led[addr]["c_conversion"]["source"]
    res, dt = run_leg(row, src, brow["symbol_var"])
    got = keyset(res)
    want = lv_rows[addr]["variant"]
    match = got == want
    ok = ok and match
    out[addr] = {"match": match, "got": got, "want": want,
                 "leg_secs": dt}
    print(f"{addr}: {'MATCH' if match else 'MISMATCH'} "
          f"({dt}s)", flush=True)
    if not match:
        print(" got ", got)
        print(" want", want)
(HERE / "daemon-xcheck.json").write_text(
    json.dumps(out, indent=1, sort_keys=True))
print("xcheck:", "PASS" if ok else "FAIL")
sys.exit(0 if ok else 1)
