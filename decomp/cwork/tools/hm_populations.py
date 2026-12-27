#!/usr/bin/env python3
"""hm_populations — Task HM sweep populations for
items 2, 3 (veneer) and 4, in hm_run's input shape.

item 2: HB-pool records whose HA table carries an
('S',…) production (ha_paths "S:" keys in
hb-pool-raw.json) — the records whose joint cases can
carry stack-argument draws.
item 3v: HB-pool records whose recorded joint cases
draw a ('r', tgt) return for a target _getter_model
recognises (veneer/global getter).
item 4: hm-census4.json's differs set.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

import ft_formed as ft  # noqa: E402
import hm_census1 as hc1  # noqa: E402

RET = re.compile(r"ret(0x[0-9a-f]+)(?:@0x[0-9a-f]+)?=")


def hb_rows():
    pop = json.loads((CW / "population-hb.json")
                     .read_text())["functions"]
    return {r["address"]: r for r in pop}


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    hb = hb_rows()
    raw = json.loads((CW / "hb-pool-raw.json").read_text())
    # --- item 2
    rows2 = []
    for a, e in sorted(raw.items()):
        if any(k.startswith("S:") for k in
               e.get("ha_paths", {})):
            r = dict(hb[a])
            r["hm_item"] = 2
            rows2.append(r)
    (CW / "population-hm2.json").write_text(json.dumps(
        {"functions": rows2}, indent=1))
    print("item2 population:", len(rows2))
    # --- item 3 veneer
    img = ft.IMAGE.read_bytes()
    models = {}
    rows3 = []
    for a, e in sorted(raw.items()):
        tgts = set()
        for c in e.get("cases", []):
            for m in RET.finditer(c.get("case") or ""):
                tgts.add(int(m.group(1), 16))
        hit = {}
        for t in tgts:
            if t not in models:
                models[t] = ft._getter_model(t, img)
            if models[t] is not None:
                hit[f"0x{t:08x}"] = models[t]
        if hit:
            r = dict(hb[a])
            r["hm_item"] = "3v"
            r["hm_getters"] = {
                k: (list(v) if isinstance(v, tuple) else v)
                for k, v in hit.items()}
            rows3.append(r)
    (CW / "population-hm3v.json").write_text(json.dumps(
        {"functions": rows3}, indent=1))
    print("item3v population:", len(rows3),
          "getter targets:",
          {k: v for k, v in models.items() if v})
    # --- item 4
    cen4 = json.loads((CW / "hm-census4.json").read_text())
    priors = hc1.collect_priors()
    rows4 = []
    for a, e in sorted(cen4["population"].items()):
        p = priors.get(a, (0, {}, 0))[1]
        rows4.append({
            "address": a,
            "size": led[a]["size"],
            "size_correction": e.get("size_correction"),
            "prior": {
                "probe_source": p.get("probe_source") or
                    e.get("probe_source"),
                "probe_semantic_build":
                    p.get("probe_semantic_build") or
                    "gcc13@-Os",
                "size_correction": e.get("size_correction"),
            },
            "hm_item": 4,
            "hm_kind": e["kind"],
            "hm_old": e["old"],
            "hm_new": e["new"],
            "hm_form_before": e.get("form"),
        })
    (CW / "population-hm4.json").write_text(json.dumps(
        {"functions": rows4}, indent=1))
    from collections import Counter
    print("item4 population:", len(rows4),
          Counter(r["hm_kind"] for r in rows4),
          "forms:", Counter(r["hm_form_before"]
                            for r in rows4))


if __name__ == "__main__":
    main()
