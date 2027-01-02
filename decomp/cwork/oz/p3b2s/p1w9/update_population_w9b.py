#!/usr/bin/env python3
"""PR-P1-W9b: population.json route-count update to the v10
as-built form. Adapted from p3b2s/update_population.py: that
script recomputes the whole population from B2S-era gate files
and must NOT run against v10; this variant changes only the
aggregate route counts + a build_outcomes_w10 block, after
asserting the placed set in population.json equals placed-w9.json
exactly. Totals unchanged: 573 placed / 93 out / 666.
Per-record route fields keep their v8-era class labels (the
in-segment-relocated vs extended split is a v8 build property);
by_route carries the v10 as-built classes (in-span / relocated)
per RESULTS-P1-W9 s7."""
import json
from pathlib import Path

OZ = Path(__file__).resolve().parents[2]
S = OZ / "p3b2s"
pop_path = OZ / "p3b1/population.json"
pop = json.loads(pop_path.read_text())
w9 = json.loads((S / "placed-w9.json").read_text())
leg = json.loads((S / "pack-leg-w9.json").read_text())

placed_pop = {r["address"] for r in pop["records"]}
placed_w9 = ({e["addr"] for e in w9["in_span"]}
             | {e["addr"] for e in w9["relocated"]})
assert placed_pop == placed_w9, "placed set drift"
assert len(pop["records"]) == 573 and len(pop["out_with_blocker"]) == 93
assert pop["check"] == 666
n_in, n_rel = len(w9["in_span"]), len(w9["relocated"])
assert (n_in, n_rel) == (99, 474), (n_in, n_rel)
rescue = json.loads((S / "rescue-b2s.json").read_text())
allow = json.loads((S / "allowlist-b2s.json").read_text())
assert (len(rescue), len(allow)) == (488, 147), (len(rescue), len(allow))

pop["by_route"] = {"in-span": n_in, "relocated": n_rel}
pop["build_outcomes_w10"] = {
    "artefact": "v10 (PR-P1-W9 + W9b pack leg)",
    "placed": 573, "out": 93, "total": 666,
    "in_span": n_in, "relocated": n_rel,
    "oa_rescue_entries": len(rescue),
    "rust_allowlist_entries": len(allow),
    "segment_sha256": leg["segment_ext_sha256"],
    "segment_bytes": leg["segment_ext_len"],
    "package": "V310.1.865.10_custom_fota_v10.bin",
    "package_sha256": leg["v10_pkg_sha256"],
    "package_bytes": leg["v10_pkg_bytes"],
    "roundtrip_unpack_equals_raw": leg["roundtrip_unpack_equals_raw"],
}
json.dump(pop, open(pop_path, "w"), indent=1)
print("placed 573 out 93 check 666 by_route", pop["by_route"],
      "rescue", len(rescue), "allowlist", len(allow))
