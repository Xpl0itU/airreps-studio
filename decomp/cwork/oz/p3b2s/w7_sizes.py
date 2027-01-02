#!/usr/bin/env python3
"""W7 audit (b) supplement: in-place compiled sizes for the
in-span members bytecheck-inspan.json lacks (dual-route /
p3incb records), via bytecheck_inspan.do verbatim."""
import json, sys
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bytecheck_inspan as B

audit = json.loads((HERE / "w7-audit.json").read_text())
missing = audit["b_sizes_missing"]
pop = {r["address"]: r for r in json.loads(
    (HERE.parent / "p3b1/population.json").read_text())["records"]}
jv4a = json.loads((HERE / "jv4-placed-a.json").read_text())
jv4_recipe = {}
for k in ("in_span", "in_segment_relocated", "extended"):
    for r in jv4a.get(k, []):
        jv4_recipe[r["addr"]] = r.get("rs_recipe")
tasks = []
for a in missing:
    recipe = jv4_recipe.get(a) or (
        pop[a]["recipe"]["rs"] if isinstance(pop.get(a, {}).get("recipe"), dict)
        else "standing")
    form = {"json": "json-ny", "o3": "o3"}.get(recipe, "standing")
    tasks.append((a, form))
if __name__ == "__main__":
    with Pool(6, initializer=B.init_worker) as pool:
        res = {r["addr"]: r for r in pool.imap_unordered(B.do, tasks)}
    json.dump(res, open(HERE / "w7-inspan-sizes.json", "w"), indent=1)
    for a in sorted(res):
        print(a, res[a].get("gate_len"), res[a].get("error", "")[:80])
