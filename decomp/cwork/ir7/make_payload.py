#!/usr/bin/env python3
"""Task IR7: build adjudication-ir7.json from the batch tables.

Keeps only. Format mirrors adjudication-ir4.json: flat dict by
address, PROMOTE restatement, form unchanged (C-semantic),
source repointed at src/rust/<rs_symbol>.rs, proof text with
the chain recipe and the candidate/baseline figures re-derived
from the tables passed on the command line. A record that
appears as a keep in more than one table is an error (the
batch-5 re-gate of 0x081efe60 appears as a refusal in
table-b4.json and as the keep in table-b5.json; only the
keep row is taken).
"""
import json
import sys

out = {}
for path in sys.argv[1:]:
    t = json.load(open(path))
    rows = t["rows"] if isinstance(t, dict) and "rows" in t else t
    for r in rows:
        if r["decision"] != "keep":
            continue
        assert r["address"] not in out, "duplicate keep: " + r["address"]
        b, v = r["baseline"], r["variant"]
        assert v["verdict"] == r["standing"], "tier drift: " + r["address"]
        assert b["comparable"] == v["comparable"] and v["failures"] == 0
        assert v["blocks_covered"] >= b["blocks_covered"]
        assert v["blocks_total"] == b["blocks_total"]
        proof = (
            "PROMOTE C-semantic: standing restated under Task IR7 Rust port "
            "(fw-opt route via fw_opt_driver_rs.py, chain recipe %s; "
            "candidate compiler rustc 1.100.1, target thumbv7em-none-eabi, "
            "opt-level=s, target-cpu=cortex-m4): verdict C-semantic, %d "
            "comparable, 0 failures, blocks %d/%d, C candidate .text %d B -> "
            "Rust candidate .text %d B; port holds the standing exactly "
            "(baseline %d comparable, 0 failures, blocks %d/%d); entry symbol "
            "%s; source is the Rust port of the %s readability rewrite"
            % (
                r["build"],
                v["comparable"],
                v["blocks_covered"],
                v["blocks_total"],
                b["cand_text_bytes"],
                v["cand_text_bytes"],
                b["comparable"],
                b["blocks_covered"],
                b["blocks_total"],
                r["rs_symbol"],
                r["tranche"].upper(),
            )
        )
        out[r["address"]] = {
            "verdict": proof,
            "census_row": True,
            "source": "src/rust/%s.rs" % r["rs_symbol"],
        }

json.dump(out, open("decomp/cwork/adjudication-ir7.json", "w"), indent=1, sort_keys=True)
print("payload rows:", len(out))
