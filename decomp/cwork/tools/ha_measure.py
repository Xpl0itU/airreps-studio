#!/usr/bin/env python3
"""ha_measure — Task HA pilot measurement: compare
ha-pilot-on.json (and optionally ha-pilot-off.json)
against the GU baseline raws for the same records.

Reports: verdict transitions, promotions (baseline
non-C-semantic -> on C-semantic), total uncovered-block
delta, per-record diagnosis movement (no-operand blocks
that changed class), and which HA locations the
promotions' deciding cases used (from the cases'
assignment strings + ha_paths).
"""
import json
import sys
from collections import Counter
from pathlib import Path

CW = Path(__file__).resolve().parent.parent

HA_MARKERS = ("entry", "stackarg", "entryobj")


def load(name):
    p = CW / name
    return json.loads(p.read_text()) if p.exists() else {}


def main():
    on = load("ha-pilot-on.json")
    off = load("ha-pilot-off.json")
    base = {}
    for f in ("gu-formed-raw-0.json", "gu-formed-raw-1.json"):
        base.update(load(f))
    cls = load("ha-classify.json")
    trans = Counter()
    promos = []
    unc_base = unc_on = 0
    moved = Counter()
    for a, e in sorted(on.items()):
        b = base.get(a)
        if b is None:
            continue
        bv, ov = b["verdict"], e["verdict"]
        trans[(bv, ov)] += 1
        unc_base += len(b.get("blocks_uncovered") or [])
        unc_on += len(e.get("blocks_uncovered") or [])
        if bv != "C-semantic" and ov == "C-semantic":
            used = set()
            for c in e.get("cases") or []:
                for k in (c.get("assignments") or {}):
                    for m in HA_MARKERS:
                        if k.startswith(m):
                            used.add(m)
                nm = c.get("case") or ""
                if "derived" in nm or "retobj" in nm:
                    used.add("transport/retobj")
            promos.append((a, sorted(used),
                           {k: v for k, v in
                            (e.get("ha_paths") or {}).items()
                            if not k.startswith("__")}))
        # diagnosis movement for census-classified blocks
        bdiag = b.get("joint_diag") or {}
        odiag = e.get("joint_diag") or {}
        for blk, info in (cls.get(a, {}).get("blocks")
                          or {}).items():
            if blk in bdiag and "(no-operand)" in \
                    bdiag[blk]:
                now = odiag.get(blk)
                if now is None:
                    moved[(info["class"], "COVERED")] += 1
                elif "(no-operand)" in now:
                    moved[(info["class"], "still-no-operand")] += 1
                else:
                    moved[(info["class"],
                           "diagnosis-advanced")] += 1
    print(f"records compared: "
          f"{sum(trans.values())} (on-mode done: {len(on)}"
          f"{', off-mode done: ' + str(len(off)) if off else ''})")
    print("verdict transitions (GU baseline -> HA on):")
    for (bv, ov), n in sorted(trans.items()):
        print(f"  {n:4d}  {bv} -> {ov}")
    print(f"uncovered blocks: baseline {unc_base} -> "
          f"on {unc_on} "
          f"({100.0 * (unc_base - unc_on) / max(unc_base, 1):+.1f}%)")
    print(f"promotions: {len(promos)}")
    for a, used, paths in promos:
        print(f"  {a}  via {used}")
        for k, v in paths.items():
            print(f"      {k}: {v}")
    print("census-block diagnosis movement:")
    for (c, m), n in sorted(moved.items()):
        print(f"  {n:4d}  {c} -> {m}")


if __name__ == "__main__":
    main()
