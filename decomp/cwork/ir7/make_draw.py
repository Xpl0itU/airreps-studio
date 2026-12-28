"""IR7 draw. Head: 0x08209d9c, IR6's baseline exclusion,
re-tested first (registry check in RESULTS-IR7: the callee
name is still unregistered, so the baseline leg is run for
fresh evidence). Then a stratified draw, seed 20270114:
92 records proportional to the remaining pool's size
buckets, attempt order shuffled with the same seed.
(IR6's draw shape, new seed, head pulled out.)"""
import json, random
from pathlib import Path
pool = json.loads((Path(__file__).parent / "pool.json").read_text())
head = [r for r in pool if r["address"] == "0x08209d9c"]
rest = [r for r in pool if r["address"] != "0x08209d9c"]
rng = random.Random(20270114)
buckets = {"S": [], "M": [], "L": []}
for r in rest:
    buckets["S" if r["size"] < 128 else "M" if r["size"] < 256 else "L"].append(r)
total = len(rest); draw = []
for name, rows in buckets.items():
    n = round(92 * len(rows) / total)
    draw += rng.sample(rows, min(n, len(rows)))
rng.shuffle(draw)
out = {"head": head, "draw": draw}
(Path(__file__).parent / "draw.json").write_text(json.dumps(out, indent=1) + "\n")
from collections import Counter
print("head:", [r["address"] for r in head])
print("draw:", len(draw), dict(Counter("S" if r["size"] < 128 else "M" if r["size"] < 256 else "L" for r in draw)))
print("fp_hard in draw:", sum(1 for r in draw if r["fp_hard"]))
print("undrawn pool:", total - len(draw))
