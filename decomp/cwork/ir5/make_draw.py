#!/usr/bin/env python3
"""Stratified draw, seed 20270106: 84 records proportional to the
pool's size buckets, attempt order shuffled with the same seed.
(IR4's draw shape, new seed.)"""
import json, random
from pathlib import Path
pool = json.loads((Path(__file__).parent / "pool.json").read_text())
rng = random.Random(20270106)
buckets = {"S": [], "M": [], "L": []}
for r in pool:
    buckets["S" if r["size"] < 128 else "M" if r["size"] < 256 else "L"].append(r)
total = len(pool); draw = []
for name, rows in buckets.items():
    n = round(84 * len(rows) / total)
    draw += rng.sample(rows, min(n, len(rows)))
rng.shuffle(draw)
(Path(__file__).parent / "draw.json").write_text(json.dumps(draw, indent=1) + "\n")
from collections import Counter
print("draw:", len(draw), dict(Counter("S" if r["size"] < 128 else "M" if r["size"] < 256 else "L" for r in draw)))
print("fp_hard in draw:", sum(1 for r in draw if r["fp_hard"]))
