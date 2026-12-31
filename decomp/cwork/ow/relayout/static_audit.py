#!/usr/bin/env python3
"""OW relayout — static audit of the shifted build's blobs.

For every record's slice of region-shifted.bin, placed at its
shifted entry: decode every direct branch target (build_
segment.thumb_branch_target over the blob) and every aligned
word, and classify each value that falls in the stock region
[0x08203db8, 0x08203e68) or the shifted region
[0x082045b8, 0x08204788). A correct relayout has ZERO
references to the stock region from any shifted blob, and
its only shifted-region references are the recomputed
internal ones. External references must name stock addresses
OUTSIDE the region (callees that did not move).

Writes static-audit.json. Run: decomp-tools venv python.
"""
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import build_segment as bs  # noqa: E402

STOCK_LO, STOCK_HI = 0x08203DB8, 0x08203E68


def main():
    layout = json.loads((HERE / "layout.json").read_text())
    binb = (HERE / "region-shifted.bin").read_bytes()
    base = int(layout["shifted_base"], 16)
    rows = []
    for r in layout["records"]:
        addr = int(r["shifted_addr"], 16)
        blob = binb[r["blob_off"]:r["blob_off"] +
                    r["compiled_text_bytes"]]
        hws = struct.unpack(f"<{len(blob) // 2}H",
                            blob[:len(blob) // 2 * 2])
        targets = set()
        i = 0
        while i < len(hws):
            t = bs.thumb_branch_target(hws, i, addr)
            if t is not None:
                targets.add(t)
            i += 2 if (hws[i] >> 11) >= 0x1D else 1
        words = set()
        for off in range(0, len(blob) - 3, 4):
            words.add(int.from_bytes(blob[off:off + 4],
                                     "little"))
        hits = {"branch_to_stock_region":
                sorted(f"0x{t:08x}" for t in targets
                       if STOCK_LO <= t < STOCK_HI),
                "branch_to_shifted_region":
                sorted(f"0x{t:08x}" for t in targets
                       if base <= t < base + len(binb)),
                "word_in_stock_region":
                sorted(f"0x{w:08x}" for w in words
                       if STOCK_LO <= w < STOCK_HI or
                       STOCK_LO <= (w & ~1) < STOCK_HI and
                       w & 1),
                "word_in_shifted_region":
                sorted(f"0x{w:08x}" for w in words
                       if base <= w < base + len(binb) or
                       base <= (w & ~1) < base + len(binb) and
                       w & 1)}
        rows.append({"stock_addr": r["stock_addr"],
                     "shifted_addr": r["shifted_addr"],
                     **hits})
    bad = [r for r in rows if r["branch_to_stock_region"]
           or r["word_in_stock_region"]]
    out = {"rows": rows,
           "stock_region_refs_from_shifted_blobs": len(bad)}
    (HERE / "static-audit.json").write_text(
        json.dumps(out, indent=1))
    print(json.dumps(out, indent=1))
    assert not bad, bad


if __name__ == "__main__":
    main()
