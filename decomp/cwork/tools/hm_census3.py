#!/usr/bin/env python3
"""hm_census3 — Task HM item 3 coupling census.

Recomputes the HA production table (extended
ha_produce) for every HB-pool record and collects
the records whose table carries a "coupled" gate —
the item-3 coupling sweep population. Also writes
population-hm3c.json (hb shape) for hm_run.
Checkpointed.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

import ft_formed as ft  # noqa: E402
import ha_produce  # noqa: E402


def main():
    pop = json.loads((CW / "population-hb.json")
                     .read_text())["functions"]
    out_path = CW / "hm-census3.json"
    out = {}
    if out_path.exists():
        out = json.loads(out_path.read_text())
    img = ft.IMAGE.read_bytes()
    for row in pop:
        a = row["address"]
        if a in out:
            continue
        size = row["size"]
        sc = (row.get("prior") or {}).get(
            "size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        try:
            tab, _p, _e = ha_produce.analyse(
                int(a, 16), size, img)
            coupled = {
                f"{k[0]}:{k[1]}": list(v[1])
                for k, v in tab.items()
                if v[0] == "coupled"}
        except Exception as ex:
            coupled = {"__error__":
                       f"{type(ex).__name__}: {ex}"}
        out[a] = coupled
        out_path.write_text(json.dumps(out, indent=1))
    hits = {a: c for a, c in out.items()
            if c and "__error__" not in c}
    rows = []
    hb = {r["address"]: r for r in pop}
    for a, c in sorted(hits.items()):
        r = dict(hb[a])
        r["hm_item"] = "3c"
        r["hm_coupled"] = c
        rows.append(r)
    (CW / "population-hm3c.json").write_text(json.dumps(
        {"functions": rows}, indent=1))
    print("coupled-gate records:", len(rows),
          "of", len(pop), "HB-pool records")


if __name__ == "__main__":
    main()
