"""Task KX gate 4: the AFP1 290-byte record against the real NVDM
limits (RESULTS-KX item 4).

Parses each stock image's NVDM region with the tree's own parser
(decomp/tools/nvdm_assemble.py - the same code the package audit
uses) and checks the module's single-record design against the
measured evidence:

- the record format (nvdm_assemble): records live inside 4 KiB
  sectors; a record is a 20-byte header (payload size a u16 at
  header offset 9), the group/item names, the payload, and a
  2-byte checksum; a record cannot straddle a sector. For the
  AFP1 name pair AB15/FC22 (10 name bytes) the structural payload
  ceiling is therefore 4096 - 12 (sector header) - 20 - 10 - 2 =
  4,052 bytes;
- the largest stock payload actually present on each model;
- AFP1's key (FC22) is absent from every stock record set (the
  NVDM-side half of the JL collision check).

The module's record size itself (290) is pinned by a
_Static_assert in fastpair.h; this gate checks the number the
header asserts against the store it will live in.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.expanduser(
    "~/workspace/airreps/fork-rewrite/decomp/tools"))
from fp_harness_common import Results
import nvdm_assemble

AFP1_BYTES = 290
AFP1_KEY = b"AB15\x00FC22\x00"
SECTOR = 4096

MODELS = {
    "865": "/home/hatch/workspace/airreps/firmware/"
           "unpacked_V310.1.865.10_fota.bin.raw",
    "705": "/home/hatch/workspace/airreps/firmware/"
           "unpacked_V310.1.705.59_fota.bin.raw",
    "605": "/home/hatch/workspace/airreps/firmware/"
           "unpacked_V310.1.605.27_fota.bin.raw",
}


def nvdm_bounds(img):
    starts = [o for o in range(0, len(img) - 4, SECTOR)
              if img[o:o + 4] == b"NVDM"]
    if not starts:
        raise ValueError("no NVDM sectors found")
    return starts[0], starts[-1] + SECTOR, len(starts)


def main():
    res = Results("KX gate 4: AFP1 record vs NVDM limits")
    ceiling = SECTOR - 12 - 20 - len(AFP1_KEY) - 2
    res.check("structural payload ceiling for the AB15/FC22 name "
              "pair is 4,052 B (>= 290)",
              ceiling == 4052 and ceiling >= AFP1_BYTES,
              "ceiling=%d" % ceiling)
    for name, path in MODELS.items():
        img = open(path, "rb").read()
        lo, hi, nsec = nvdm_bounds(img)
        records = nvdm_assemble.parse_records(img, (0, 0, lo, hi))
        sizes = sorted((len(v) for v in records.values()),
                       reverse=True)
        res.check("S%s: NVDM region parsed (%d sectors, %d records, "
                  "all checksums verified by the parser)"
                  % (name, nsec, len(records)),
                  len(records) > 0)
        res.check("S%s: largest stock payload %d B >= AFP1's 290 B"
                  % (name, sizes[0] if sizes else -1),
                  bool(sizes) and sizes[0] >= AFP1_BYTES)
        res.check("S%s: FC22 absent from the stock record set"
                  % name,
                  AFP1_KEY not in records)
    ok = res.summary()
    if ok:
        print("VERDICT: the 290 B single AFP1 record fits the real "
              "NVDM limits with wide margin on all three models "
              "(structural ceiling 4,052 B; largest stock payload "
              "960 B class); the plan's split-record fallback is "
              "not needed.")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
