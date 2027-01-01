# RESULTS-PK-W1 — evidence hunt: third CTAB bundle / rkof boundary / MANB phase

Date: 2027-01-01. Worker 1 under PK coordinator. Local analysis only,
nothing flashed, nothing uploaded. pk-wt NOT modified (ctab-tool used
read-only from pg-wt's build). Blanket authorization (the maintainer,
2026-12-29): "I authorize everything, there are no execution risks at all."

## Verdict

1. **Gen 3 6F21 carries NO packed CTAB-family bundle.** Definitive (§1).
   Evidence (1) from PG §3 does not exist in this asset.
2. **Pro 2 vs Pro 3 MANB phase measured at bit level** for all 8
   transitions (§2, data: `manb_phase.json`, `plain_blocks.json`).
   Prefix bit-length differences (Pro3 − Pro2): +16, +24, +16, 0, 0, 0,
   −1, and (end-anchored, caveated) +8 the other way for sbd1→sbd2.
3. **rkof cluster: CT-side block boundary PINNED at CT 0x4DB454**
   (blob3 token section start; §3). Plain-side boundary NOT pinned;
   PG's (len,dist) reading of the blob u16 tails is **refuted** with
   numbers (§3.2) — that refutation is the new hard fact for the
   grammar worker.

## 1. Gen 3 6F21: no packed bundle (job 1 — NEGATIVE, definitive)

Inventory of `extracted_AirPodsGen3_6.5_6F21_A2564/` (10 files): the
only binary >20 KB in the whole tree is
`AssetData/Firmware.acsw/ftab.bin`. The original zip
`AirPodsGen3_6.5_6F21_A2564.zip` contains exactly the same file list;
its `ftab.bin` is byte-identical (sha256 below). There is **no
`firmware.uarp`** — the UARP container is where Pro 2/Pro 3 carry
their CTAB (carved `11_CTAB.bin` 5,898,355 B / `12_CTAB.bin`
6,530,464 B). Gen 3 ships the plain bundle directly.

`ftab.bin` is the PLAIN bundle, proven:
- size 4,378,624 B, sha256
  `28623a6e1112caf0b2a3bd28946c06bf9920377aa731a3585378763f90322859`
- header `00 50 00 06 ff ff ff ff 00 00 00 00 00 00 00 00 2d c4 42 00
  ca 0b 00 00 …` — plain FTAB form (cf. Pro 3 FTAB), not the 16 B CTAB
  outer header.
- FTAB table parses cleanly: 43 entries at 0x30, 16 B each, table ends
  0x2E0; segments tile the file, last segment (bver) ends 0x42C42D,
  IM4M tail at 0x42C433.
- FourCC counts in the file: `CTAB` 0, `UARP` 0.
- Its own IM4M DGSTs verify against its own segments (SHA-384, Python
  hashlib, same method as ctab-tool): acib, aopf, lpda, phyb, rkos,
  sbd1, sbd2 = **7/7 MATCH** (bver, rkof, rtpf are absent from Gen 3's
  IM4M — Gen 3 has no rkof/rtpf segments at all). Full table in
  `gen3_check.json`.
- BuildManifest.plist: 1 build identity (Audio2,1), manifest keys
  ACIBT/AOP/PhyBlueTooth/SoftwareBinaryDsp1/Dsp2/RTKitOS only; no
  case/CTAB/UARP payload anywhere.

The `case.bin` in the `ftab_Gen3_6F21/` carve is NOT a packed bundle:
it is the plain `case` segment of this same FTAB (off 0x287220, len
386,017 B, sha256 `a8ca6652d181df2b28419047f252fcb21cb2666dd108d2605
1002c78737cda60`), byte-identical to the carve, head
`00 00 00 00 7f 00 00 00 00 00 00 00 3f e2 05 00 …` — a plain data
segment inside the plain bundle, not a bundle itself.

Consequence: job 2 is void (no Gen 3 packed bundle → no third phase
sample from this asset). A third phase would need another Pro 2/Pro 3
build or a different model's UARP-carried CTAB; none is on disk.

## 2. MANB phase, Pro 2 vs Pro 3, bit-exact (job 3)

Method (script `manb_phase2.py`, data `manb_phase.json`): for each
transition X→Y, the gap = CT bytes strictly between DGST_X end and
DGST_Y start (DGSTs located by the plain FTABs' IM4M values; all
DGSTs fully literal in both bundles except Pro 2 sbd1/sbd2, caveats
below). Gap bitstrings are MSB-first per byte. The shared token core
= longest run of consecutive identical bits between the two gap
bitstrings under the best bit shift in −40..+40, required to overlap
the ff-run in both gaps. Prefix = bits before core start in the gap.

| transition | gap P2 @ / len | gap P3 @ / len | core bits | core start P2 | core start P3 | prefix Δ (P3−P2) |
|---|---|---|---|---|---|---|
| aopf→bver | 0x59F6D7 / 21 | 0x639BD9 / 21 | 56 | 80 | 96 | **+16** |
| bver→lpda | 0x59F71C / 22 | 0x639C1E / 21 | 70 | 48 | 72 | **+24** |
| lpda→phyb | 0x59F762 / 23 | 0x639C63 / 22 | 78 | 35 | 51 | **+16** |
| phyb→rkof | 0x59F7A9 / 21 | 0x639CA9 / 21 | 155 | 13 | 13 | **0** |
| rkof→rkos | 0x59F7EE / 15 | 0x639CEE / 15 | 109 | 11 | 11 | **0** |
| rkos→rtpf | 0x59F82D / 19 | 0x639D2D / 19 | 136 | 16 | 16 | **0** |
| rtpf→sbd1 | 0x59F870 / 20 | 0x639D70 / 21 | 40 | 59 | 58 | **−1** |
| sbd1→sbd2 | (window) / 13 | 0x639DB5 / 15 | 58 | 8* | 32 | +24* |

Absolute core-start bit = gap_start×8 + core start (in `manb_phase.json`,
with core bit strings and byte-level cores). Byte-level shared cores
(longest common byte substring of the gaps) agree with the bit cores:
aopf→bver `e0 ff ff ff ff ff 1f` at gap byte 10 (P2) / 12 (P3);
bver→lpda `07 c0 ff ff ff ff ff 3f` at 6 / 9; lpda→phyb
`03 0f 80 ff ff ff ff ff 7f` at 5 / 7; phyb→rkof 19 B at 2 / 2;
rkof→rkos 13 B at 2 / 2; rkos→rtpf 17 B at 2 / 2.

Reading: the first three transitions' prefixes differ by whole bytes
(+16/+24/+16 bits — the name literal sits before the token section in
Pro 3, after it in Pro 2, per PG §2.1); the middle three are
phase-identical (Δ 0, prefixes 13/11/16 bits — the differing bits are
inside the first ~2 token bytes only); rtpf→sbd1 differs by a single
bit (Pro 2 token reads `… f8 df ff ff ff ff …` where Pro 3 reads
`… f8 ff ff ff ff ff 07 …` — same bitstream cut 1 bit apart).

Unary 1-runs re-measured (MSB-first: leading ones of the byte before
the ff-run + 8×ff-count): 43, 42, 41, 48, 47, 46 for the first six
transitions, identical in both bundles — PG's law reproduced exactly.

Caveats (in `manb_phase.json` per-row):
- rtpf→sbd1, Pro 2: sbd1's DGST is NOT literal in Pro 2's CTAB (only
  its first 8 B at 0x59F884; the rest is bit-packed — this is also why
  ctab-tool reports sbd1/sbd2 DGST "NOT FOUND" for Pro 2 while still
  verifying 10/10 against the plain segments). Gap end anchor = that
  first literal byte, the DGST's first literal byte in stream terms
  in both bundles. Its Pro 2 unary run reads 34 by the PG byte method
  because the run is bit-shifted (df…), not byte-aligned.
- sbd1→sbd2, Pro 2: no DGST-to-DGST gap exists (sbd1 DGST bit-packed).
  Window used = 13 B ending at sbd2's first-32-literal DGST start
  0x59F8C1, starting at nominal 0x59F8B4; the +24 figure is
  window-relative only. The comparable end-anchored figure: shared
  byte core `40 01 f0 ff ff ff ff` starts 12 B (96 bits) before sbd2's
  DGST in Pro 2 (core at 0x59F8B5) vs 11 B (88 bits) in Pro 3 (core at
  0x639DB9, DGST at 0x639DC4) — Pro 2's core sits 8 bits farther from
  the DGST anchor.

Plain blocks for all 8 transitions (89 B each, DGST-to-DGST in the
plain FTABs, both models): `plain_blocks.json`. Aligned gap hex for
both bundles per transition: `manb_phase.json`.

## 3. rkof string cluster (job 4)

### 3.1 CT-side block boundary PINNED

Under PG's proven block model (stream = concatenated
[token section][literal section] blocks, no gaps), blob3's token
section is exactly the non-literal span flanked by two plain-verified
literal sections:

- **Block boundary (token section start) at CT 0x4DB454.**
  Proof: CT byte 0x4DB453 = 0x61 ('a') is the last byte of blob2's
  literal section (`… 25 30 43 43 6f 6d 6d 62 61` = "%0CCommba", the
  literal runs of plain "…%c%c%c%02X%02X\0Case Commands\0batt…");
  CT 0x4DB454..0x4DB47A (39 B: 21 B front
  `ff ef 2d be 0f ff 0f 83 fb c3 ff ff 7f 82 02 40 0f fe 07 c1 01` +
  18 B u16 tail `0b 00 12 00 a5 03 0c 00 bc 03 14 00 6b 00 22 00 0a
  00`) matches no plain bytes at the aligned position; CT 0x4DB47B
  resumes plain-verified literals (`74 00 69 6e 00 …` = "t\0in\0…").
  So a block starts at CT 0x4DB454 and its literal section starts at
  CT 0x4DB47B. Same construction pins blob1's section at CT
  0x4DB382..0x4DB395 and blob2's at CT 0x4DB3EA..0x4DB40B
  (data: `rkof_boundary.json`).

### 3.2 Plain-side boundary NOT pinned — and the tail reading is refuted

Blob3's literal section is 71 B (CT 0x4DB47B..0x4DB4C2, hex in
`rkof_boundary.json`), ending in "…signal\0dl"; its plain span
therefore ends at plain rkof 0x24F587 (just after "dl" of the unique
"dl_signal" at 0x24F585) IF the block's last op is that literal.
Plain span start = 0x24F587 − 71 − (total copy bytes in the block).
The copy total is the missing number, and the candidate source for
it is now refuted:

- PG's tentative reading (tail = header 11 + (len,dist) pairs
  (18,933), (12,956), (20,107), (34,10)) implies span start
  0x24F4EC — mid-string inside "bvi%02X\0…", not a string boundary —
  and **none** of the four pairs is self-consistent anywhere in the
  implied span (zero positions p with plain[p:p+len] ==
  plain[p−dist:p−dist+len]).
- Stronger: over the whole cluster window (plain 0x24F400..0x24F5A0),
  the longest self-match at each candidate distance is 4 B @933,
  6 B @956, 8 B @107, 11 B @10 — all far below the claimed copy
  lengths 18/12/20/34. Blob2's tail distances fail the same way
  (4 B @317, 6 B @267, 8 B @530 vs any plausible copy length ≥9).
  So the u16 tails are NOT (len,dist) pairs over this plain text, in
  either field order ((dist,len) needs len 933/956 — larger than the
  whole block span). They are something else (counts? literal-run
  lengths? offsets in another coordinate?) — unknown.

Exactly what is missing to pin the plain-side boundary: (a) the total
copy-byte count of blob3's block, which requires the token grammar
for the 21 B bit-front (the tail no longer supplies it, per above),
and (b) confirmation that no copy op follows the final "dl" literal
in blob3's block. Either a cracked front grammar or one more
independent anchor inside the block (a literal run whose plain
position is unique AND adjacent to a copy of known length) would
close it. The CT-side pin in §3.1 plus the refuted tail reading
bound the problem: block plain length = 71 + copy_total, span end
0x24F587 (under assumption (b)).

## Data files (this directory)

- `RESULTS-PK-W1.md` — this report.
- `gen3_check.json` + `gen3_check.py` — Gen 3 inventory proof (§1).
- `manb_phase.json` + `manb_phase2.py` (supersedes `manb_phase.py`) —
  gaps, cores, prefix lengths, caveats (§2).
- `plain_blocks.json` + `plain_blocks.py` — 89 B plain block per
  transition per model (§2).
- `rkof_boundary.json` + `rkof_boundary.py` — blob ranges, literal
  section, pair-refutation numbers (§3).
- `extract_manb.py` — DGST location extraction used throughout.

Skipped: no Gen 3 aligned pairs (no bundle exists — §1); no tool
changes anywhere (measurement only, per brief).

Token-savers: rtk 4 calls, ctx 0 calls
