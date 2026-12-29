#!/usr/bin/env python3
"""Task LV batch preparation.

Builds lv-batch.json: the 49 records Task LK's re-simulation
proved stageable under the fixed generator (lk/lk-resim.json
greedy_stageable, each with its IT2 chunk pool row), plus the
shared-symbol pair 0x0831bbaa (its IT2 chunk-2 pool row) and
0x0831bc3e (constructed here: the unit sibling outside B1).

The sibling's ledger source is the unit's gen_band conversion
(the _alt file): it defines the shared symbol at the unit head
0x0831bbaa and its standing is Task DQ's unit proof (span 152
covering the fragment). Its gate therefore runs at the unit
address/span (gate_address/gate_size), and its staged file
keeps the _alt distinguisher with the address suffix removed.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
IT2 = DECOMP / "cwork" / "it2"

resim = json.loads((DECOMP / "cwork" / "lk" / "lk-resim.json")
                   .read_text())
stageable = sorted(resim["greedy_stageable"])
assert len(stageable) == 49, len(stageable)
assert "0x0831bbaa" not in stageable

chunks = {}
for n in (1, 2, 3):
    ch = json.loads((IT2 / f"chunk-{n}.json").read_text())
    for r in ch["records"]:
        chunks[r["address"]] = (n, r)

records = []
for a in stageable:
    n, r = chunks[a]
    r = dict(r)
    r["lv_chunk"] = n
    records.append(r)

n, head = chunks["0x0831bbaa"]
head = dict(head)
head["lv_chunk"] = n
head["pair"] = "0x0831bc3e"
head["new_src"] = "src/bt/lc/leaf_push_lsls_cmp_ldrh.c"
records.append(head)

led = json.loads((DECOMP / "ledger.json").read_text())
sib = {
    "address": "0x0831bc3e",
    "build": "gcc13@-Os",
    "build_src": "default",
    "form": led["0x0831bc3e"]["c_conversion"]["form"],
    "kind": "c",
    "size": led["0x0831bc3e"]["size"],
    "src": "src/bt/lc/leaf_push_lsls_cmp_ldrh__0831bbaa_alt.c",
    "subsystem": "bt",
    "symbol_base": "leaf_push_lsls_cmp_ldrh__0831bbaa",
    "symbol_var": "leaf_push_lsls_cmp_ldrh",
    "gate_address": "0x0831bbaa",
    "gate_size": 152,
    "pair": "0x0831bbaa",
    "new_src": "src/bt/lc/leaf_push_lsls_cmp_ldrh_alt.c",
    "lv_chunk": 2,
}
records.append(sib)

for r in records:
    assert (DECOMP / r["src"]).exists(), r["address"]
    assert resim["candidates"].get(r["address"],
           r["symbol_var"]) == r["symbol_var"] or \
        r["address"] == "0x0831bc3e", r["address"]

out = {"records": records}
(HERE / "lv-batch.json").write_text(
    json.dumps(out, indent=1, sort_keys=True))
cands = {r["address"]: r["symbol_var"] for r in records}
(HERE / "lv-candidates.json").write_text(
    json.dumps(cands, indent=1, sort_keys=True))
print(f"batch: {len(records)} records "
      f"(49 stageable + pair 0x0831bbaa/0x0831bc3e)")
