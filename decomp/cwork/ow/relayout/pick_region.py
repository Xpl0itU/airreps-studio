#!/usr/bin/env python3
"""OW relayout experiment — region pick + inbound reference census.

Reproduces the scan that chose the region: maximal runs of
consecutive census records (each record's end == next record's
start) whose ledger row is fully converted to C, where
"converted" = ledger field `c_conversion.form` in
{"C-semantic", "C-byte"} AND `c_conversion.source` ends in .c.

Then enumerates every reference FROM the stock image INTO the
chosen region (build_segment.reference_site_index: 4-byte word
sites + linear Thumb branch sites), classified as entry /
bare-interior and inside-region / outside-region.

Writes region.json beside this script.
Run: decomp-tools venv python pick_region.py
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import build_segment as bs  # noqa: E402

REGION = [0x08203DB8, 0x08203DC8, 0x08203DD8, 0x08203DF0,
          0x08203E40, 0x08203E44]
SEG_BASE = 0x081CA000
SEG_LEN = 1691648
RAW_OFF = 0xA8000
IMAGE = Path.home() / "workspace/airreps/firmware" / \
    "unpacked_V310.1.865.10_fota.bin.raw"


def is_c(v):
    cc = v.get("c_conversion") or {}
    return cc.get("form") in ("C-semantic", "C-byte") and \
        str(cc.get("source", "")).endswith(".c")


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    placed = set()
    # JV4 placed set is read by the caller from branch jv4's
    # placed-a.json / placed-b.json (see RESULTS); asserted
    # disjoint in the report, not re-derived here.

    recs = []
    for a in REGION:
        v = led[f"0x{a:08x}"]
        assert is_c(v), f"0x{a:08x} not fully C: {v.get('c_conversion')}"
        recs.append({"addr": f"0x{a:08x}", "size": v["size"],
                     "source": v["c_conversion"]["source"],
                     "symbol": None,
                     "ledger_calls": v.get("calls", []),
                     "caller_count": v.get("caller_count")})
    for i in range(len(recs) - 1):
        end = REGION[i] + recs[i]["size"]
        assert end == REGION[i + 1], \
            f"run not consecutive at 0x{REGION[i]:08x}"
    lo, hi = REGION[0], REGION[-1] + recs[-1]["size"]
    aset = set(REGION)
    internal = [(f"0x{a:08x}", f"0x{c:08x}")
                for a, r in zip(REGION, recs)
                for c in r["ledger_calls"] if c in aset]

    raw = IMAGE.read_bytes()
    seg = raw[RAW_OFF:RAW_OFF + SEG_LEN]
    assert len(seg) == SEG_LEN
    words, branches = bs.reference_site_index(seg, SEG_BASE)
    inbound = []
    for target in range(lo, hi):
        for kind, idx in (("word", words), ("branch", branches)):
            for site in idx.get(target, []):
                inbound.append({
                    "target": f"0x{target:08x}",
                    "kind": kind,
                    "site": f"0x{site:08x}",
                    "site_in_region": lo <= site < hi,
                    "target_is_entry": target in aset,
                })
    out = {"region_lo": f"0x{lo:08x}", "region_hi": f"0x{hi:08x}",
           "span_bytes": hi - lo, "records": recs,
           "internal_calls_ledger": internal,
           "inbound_refs": inbound}
    (HERE / "region.json").write_text(json.dumps(out, indent=1))
    print(json.dumps({"span_bytes": hi - lo, "n_records": len(recs),
                      "internal_calls": internal,
                      "inbound_refs": inbound}, indent=1))


if __name__ == "__main__":
    main()
