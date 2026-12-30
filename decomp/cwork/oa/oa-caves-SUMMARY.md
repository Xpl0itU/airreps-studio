# OA-P0A — S865 CM4 cave inventory

## Stock segment proof

- Stock package `firmware/V310.1.865.10_fota.bin` sha256
  `47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615`
  = `MODELS["865"]["stock_sha"]` in `decomp/tools/fota_pack.py`.
- Package header SHA-256 check passes (`sha256(pkg[0x100:]) == pkg[:32]`).
- Raw image `firmware/unpacked_V310.1.865.10_fota.bin.raw` (2,715,648 B =
  bounds end 0x297000) reproduces the package's per-segment mover SHA-256s
  at 0x16E for all four bounds segments — the same assertions
  `fota_pack.unpack` makes after decryption.
- Raw image byte-identical to the independent copy
  `work/decomp/build/custom/865-stock-unpacked.raw`
  (both sha256 `a4ab6f29af32f2b10731a91a9842b73d3f11a4526329fbd8be611afada2378f5`).
- CM4 segment = raw[0x0A8000:0x245000], base 0x081CA000, 1,691,648 B,
  sha256 `cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20`.
- Reference sites from repo `reference_site_index(seg, 0x081CA000)` reused
  as-is: 287,051 distinct word values, 57,804 branch targets / 120,216
  branch sites, 67,436 distinct referenced targets inside the segment.
- Census: 11,650 functions, spans 0x081CA000–0x08366BE2.

## Candidate caves (in-segment)

Runs ≥16 B of one constant byte (0x00 / 0xFF): 315 total
(298 zero runs, 17 0xFF runs). A run is a candidate cave only if no census
span overlaps it, no word/branch reference site targets inside it, and it
is not inside a census span.

- **Candidate caves: 198 runs, 10,827 B total**
  (0x00: 183 runs / 9,767 B; 0xFF: 15 runs / 1,060 B).
- Rejected: 117 runs — leg (i) census overlap 53, leg (ii) reference
  target inside 85, leg (iii) inside a census span 50 (legs overlap).

### 10 largest candidate caves

| Start | Length (B) | Byte |
|---|---|---|
| 0x08366D04 | 764 | 0xFF |
| 0x08323B5B | 571 | 0x00 |
| 0x08325C78 | 494 | 0x00 |
| 0x08326208 | 494 | 0x00 |
| 0x08322C96 | 252 | 0x00 |
| 0x08340651 | 235 | 0x00 |
| 0x0832641E | 224 | 0x00 |
| 0x083240F3 | 139 | 0x00 |
| 0x08340A70 | 136 | 0x00 |
| 0x08366C83 | 129 | 0x00 |

Largest cave is the 0xFF tail run ending exactly at the segment end
0x08367000 (after the last census span end 0x08366BE2).

### Totals by minimum-size cutoff (candidate caves only)

| Cutoff | Count | Bytes |
|---|---|---|
| ≥16 B | 198 | 10,827 |
| ≥32 B | 104 | 8,897 |
| ≥64 B | 13 | 3,691 |
| ≥128 B | 10 | 3,438 |
| ≥256 B | 4 | 2,323 |

Full per-run verdicts: `oa-caves.json` (script:
`~/workspace/airreps/oa-phase0/scratch-a/caves.py`; run list cross-checked
with an independent iterative scan — 315/315 runs identical).

## Beyond-segment gap verdict

Raw-image layout from `fota_pack.py` bounds (offsets in the raw image,
not flash addresses): DSP0 [0x0, 0xA8000) 688,128 B; CM4
[0xA8000, 0x245000) 1,691,648 B; NVDM [0x245000, 0x265000) 131,072 B;
ROFS [0x265000, 0x297000) 204,800 B. Raw image ends exactly at ROFS end.

**Gap = 0 bytes in the raw image**: NVDM starts exactly where CM4 ends,
so there are no gap bytes to be erased (0xFF) or referenced.
**Flash gap not provable**: the format states a flash address only for
CM4 (`CM4_FLASH_BASE = 0x081CA000`, flash end 0x08367000). No flash
address for DSP0/NVDM/ROFS is stated anywhere in the pack tooling, so
the distance from 0x08367000 to the next used flash region cannot be
measured from the package.

Skipped: full stock-baseline `build_segment.py` rebuild (mover-hash +
header-hash + dual-copy proof already ties the segment bytes to the
stock package). No repo files changed.
