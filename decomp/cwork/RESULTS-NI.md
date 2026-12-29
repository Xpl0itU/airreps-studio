# Task NI — stock .8/.10 CM4 delta mapped onto the census

Question (from Task NH): the maintainer's real pair runs stock
V310.1.865.8; the whole decomp corpus is V310.1.865.10. Which census
work carries over to his buds, and which is .10-only?

Inputs: the harvest flashes in `~/workspace/airreps/harvest-20261229/`
(agent bud; the partner bud's CM4 is byte-identical to the agent's,
re-verified here) and the corpus .10 unpacked image
(`unpacked_V310.1.865.10_host-stock_fota.bin.raw`, CM4 at
[0xA8000, 0x245000)). Segment: flash [0x1CA000, 0x367000) ==
VMA [0x081CA000, 0x08367000). Source hashes reproduce NH exactly:
.8 CM4 sha256 `470b2c63cd63f1c5c37c08ff7633f8e39373add78e035fb98cf78c862efbed17`,
.10 CM4 sha256 `cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20`.
Raw diff reproduces NH exactly: **133,459 differing bytes in 5,667
contiguous runs**. Generator: `decomp/cwork/tools/ni_build_delta_map.py`;
machine-readable map: `decomp/cwork/ni-delta-map.json`. Code regions
only — no NVDM or identity data was read into any artefact.

## (1) The delta map

Clustering the 5,667 runs by the identical-byte gap allowed between
them: gap ≤ 0x40 → 110 regions; ≤ 0x100 → 84; ≤ 0x1000 → 30;
≤ 0x10000 → 7. The full 30-region table at gap ≤ 0x1000 is in the
JSON artefact (flash range, span, differing bytes, density per
region). Twenty-nine of the thirty regions are sparse (density
≤ 0.105; most are single differing bytes). One is not:

**The dense core (the "big region"), exact boundaries.** At
gap ≤ 0x100 the wholesale-changed mass is a single cluster:

- flash **[0x2429DA, 0x2650C8)** == VMA **[0x082429DA, 0x082650C8)**
- span 141,038 bytes; **133,170 differing bytes; density 94.42%**
- = **99.78%** of all 133,459 differing bytes (133,170 / 133,459)

NH's "flash 0x23A000–0x26A000" was a rounded page-bucket range. The
precise structure is this dense core plus a sparse apron: only 289
differing bytes (282 runs) exist anywhere outside the core,
including inside NH's rounded range (the gap ≤ 0x1000 clustering
merges core + aprons into one 163,463-byte span of density 0.815 —
that merged span is *not* used as the core anywhere below; every
verdict is per-record against the exact core above or the record's
own differing-byte count).

## (2) Census overlap — the carry-over verdict

Verdicts per record, from the record's own bytes (ledger spans,
11,650 rows = 11,228 active + 422 dissolved):

- **identical** — zero differing bytes in the record's span: the
  stock code the work was derived from is byte-identical on .8.
  Proven-applicable to his buds.
- **in-core** — span fully inside the dense core: .10-only.
- **straddle** — span crosses a core edge: boundary case, listed.
- **scattered-diff** — outside the core but ≥ 1 differing byte:
  named individually in (4); the work is .10-exact and differs on
  .8 only in those named bytes.

Active census (11,228):

| category | records | asm | C-semantic | C-byte |
|---|---|---|---|---|
| identical | 10,090 | 3,529 | 6,544 | 17 |
| in-core (.10-only) | 1,049 | 304 | 745 | 0 |
| straddle | 1 | 1 | 0 | 0 |
| scattered-diff | 88 | 51 | 37 | 0 |
| **total** | **11,228** | **3,885** | **7,326** | **17** |

(7,326 C-semantic includes the 5 out-of-census rows; column sums
re-derived: 3,529+304+1+51 = 3,885 asm; 6,544+745+37 = 7,326.)
Dissolved rows (422): 400 identical, 18 scattered-diff, 4 straddle
(the four straddling dissolved rows are giant data-region spans —
0x0820c262, 0x0822ad9c, 0x0823fc26, 0x0825e21c — not functions;
they geometrically contain the core and are excluded from the
active boundary list).

**Headline: 10,090 of 11,228 active records (89.9%) are
byte-identical between .8 and .10.** The .10-only population is
1,049 records (9.3%) inside one contiguous core, plus 88 records
(0.8%) carrying 1–44 scattered differing bytes each, plus 1
straddler.

Populations:

| population | n | identical (.8-proven) | in-core (.10-only) | scattered |
|---|---|---|---|---|
| Rust ports (MZ pool) | 480 | 419 | 56 | 5 |
| Placed in v5 (149 manifest + 1 contained alternate) | 150 | 133 | 16 | 1 |
| Boot-region track | 154 | 154 | 0 | 0 |
| NC audio census | 135 | 126 | 6 | 3 |

Boot region: all 154 sit in flash [0, 0x14000), byte-identical
(harvest boot sha256 `f0860892…` == corpus fixed boot file,
re-verified here) — the whole boot track carries over.
Placed detail: the one scattered placed record is 0x08240a0c
(2 differing bytes, core apron); the 16 in-core placed records are
listed in the JSON artefact (0x08245604 … 0x0826378c). The contained
alternate (0x08294ecc) is identical.
Audio detail (9 of 135 in the delta): in-core — 0x082512ac
(OUTPUT), 0x08260c08 (MIC-IN), 0x082647b4 (CODEC), 0x0825d514,
0x0825dc38, 0x0825e02c (CONTROL); scattered, 1 byte each —
0x08289248, 0x082fc6d0, 0x082fc8c0 (all CONTROL).

## (3) What changed in the big region

Census content: **1,053 records lie fully inside the core**
(1,049 with differing bytes + 4 byte-identical); standings of the
1,053: 749 C-semantic, 304 asm. Attribution is thin: MODULES.md
assigns this whole span to the *unassigned* clusters
(cluster_08240000.S – cluster_08260000.S), and names.json holds 49
entries inside the core, 45 of them module "unassigned". The
evidence-named exceptions: **`main` itself (0x08261abc)** — the app
entry, whose init chain (s865-app-map.md) calls straight through
the region — plus `volume_swipe_prompts` (0x0824fe24, the AACP
volume-swipe handler), `popup_is_enabled` (0x0825cdb4),
`popup_mode_is_conditional` (0x0825ce28) and `apple_mode_gate`
(0x08263b0c, the popup gate). So the core is not one subsystem: it
is a ~138 KB slice of the application image containing the app
entry point and a broad body of still-unattributed code.

Shift or different code? Method: exact byte search in the .8
segment for (a) the full .10 span bytes of 60 sampled census
records fully inside the core (size ≥ 48, evenly spread), and
(b) 200 random 48-byte windows from the .10 core. Results:

- Records: **23 of 60 found verbatim in .8 — every one at
  displacement −4** (the .8 copy sits 4 bytes lower). 37 not found
  anywhere in the segment.
- Windows: **53 of 200 found verbatim — 49 at −4, 4 at −8.**

Verdict, with the method's caveat stated: the two builds carry the
**same code** in this region, recompiled with a small net size
change — surviving verbatim content sits at −4 (dominant) or −8,
never at a large relocation offset — **plus genuine edits**: at
most 37 of 60 sampled records differ in content (the count is an
upper bound, because a record whose literal pool points into the
core has those pointer bytes adjusted by the shift and so fails
the verbatim test even when its instructions are unchanged; the
window test has the same bias). It is not a wholesale module swap
and not a uniform shift of the whole region: the displacement is
only −4/−8, so function boundaries in .8 sit within a few bytes of
their .10 addresses throughout the core. What source change
drove it is not determinable from bytes alone. Confidence: high on
the byte facts, the displacement structure and the population
counts; the edit fraction is an upper bound, as stated.

## (4) The scattered 289 bytes

282 runs, 289 bytes, outside the core. Classification by the
containing aligned word in both builds (byte counts; classes are
assigned per differing byte):

| class | bytes | reading |
|---|---|---|
| pointer into the changed region | 111 | literal-pool pointers to core targets, adjusted −4 (86 bytes) / −8 (25) — mechanical consequences of the core's internal shifts (e.g. the pointer to `main`+1: 0x08261abd → 0x08261ab5) |
| small-delta word | 85 | words differing by ≤ 16 — the branch-displacement / adjusted-literal class |
| other content change | 82 | see clusters below |
| build stamp | 6 | the build-timestamp string, below |
| RAM-address literal | 5 | words in 0x2000xxxx differing slightly between builds |

The only true build stamp in the CM4 segment: inside the giant
record 0x083199aa at flash 0x34221D–0x34222B, the timestamp beside
`AirohaWFBANC` / `ab157x_evk` reads `2026/10/12 15:44:12 GMT +08:00`
(.10) vs `2026/09/14 15:40:24 GMT +08:00` (.8) — 6 differing digit
bytes. (NH's "stamp-class" guess for the ~239 bytes does not hold
for the rest: they are adjustments and small content changes, not
stamps. The DSP build stamp is separate and was settled by NH.)
One more stamp-adjacent byte: record 0x08266a08 — MODULES.md's
`version_code.c`, "build version stamping" — carries exactly 1
differing byte.

Named clusters among the 88 scattered records (the full 88-row
table is the appendix; per-record byte classes are in the JSON):

- **Constant-heavy block at flash 0x1F9898–0x1F9F87** (49 differing
  bytes, the densest scattered region): records 0x081f9894,
  0x081f9a20, 0x081f9a30, 0x081f9a36, 0x081f9a50, 0x081f9ab6,
  0x081f9c98, 0x081f9d7c (18 B), 0x081f9e4c (21 B) — small value
  changes in constant-laden code; mechanism not determinable from
  bytes alone.
- **Core aprons**: records just below the core start
  (0x08240530 … 0x08241d8c) and just above the core end
  (0x08265568 … 0x0826b964) — 1–6 bytes each, dominated by the
  pointer/branch adjustment classes.
- **Repeated templates**: 0x08340c78, 0x08340cbe, 0x08340cc2,
  0x08340d12 carry exactly 17 differing bytes each (the same code
  shape instantiated four times, identically adjusted);
  0x0831763c, 0x08317658, 0x083177cc, 0x0831780e carry 5 each and
  0x0831800e carries 10.
- The remaining records carry 1–5 bytes each, mostly single
  pointer/branch adjustments. (Record spans overlap in the census,
  so the 88 records' differing-byte counts sum to 319 against 289
  unique scattered bytes.)

**Boundary case, named**: the single active straddler is
**0x082429cc** (632 B, asm) — it starts 14 bytes before the core
(0x082429CC vs core start 0x082429DA) and runs into it; 560 of its
632 bytes differ. Its first 14 bytes are pre-core apron; the rest
is core territory.

## Bottom line

Census carry-over to the maintainer's .8 buds is a per-region
fact, and it is mostly good news: **89.9% of the active census —
including 419 of 480 Rust ports, 133 of 150 v5-placed records, all
154 boot-track records and 126 of 135 audio records — rests on
stock code that is byte-identical in .8.** The .10-only work is
1,049 records inside one mapped core
(flash 0x2429DA–0x2650C8), 88 named records with 1–44 scattered
differing bytes (mostly mechanical −4/−8 pointer/branch
adjustments pointing at the core's shifts, one 6-byte build stamp,
and a few small content clusters), and 1 boundary straddler.
Nothing was re-decompiled; this is mapping only. DSP, boot region
and ROFS deltas were settled by NH (stamp-only / identical /
identical) and are outside this task's CM4 scope.

## Appendix — the 88 scattered-diff active records

| address | size | standing | differing bytes |
|---|---|---|---|
| 0x081ce548 | 124 | C-semantic | 1 |
| 0x081eaef4 | 270 | asm | 2 |
| 0x081ed47c | 110 | C-semantic | 1 |
| 0x081f1788 | 130 | asm | 1 |
| 0x081f9894 | 68 | C-semantic | 1 |
| 0x081f9a20 | 16 | asm | 1 |
| 0x081f9a30 | 6 | asm | 1 |
| 0x081f9a36 | 6 | asm | 1 |
| 0x081f9a50 | 554 | asm | 4 |
| 0x081f9ab6 | 124 | asm | 4 |
| 0x081f9c98 | 134 | asm | 2 |
| 0x081f9d7c | 208 | asm | 18 |
| 0x081f9e4c | 318 | asm | 21 |
| 0x081fc368 | 72 | C-semantic | 5 |
| 0x081fdbc8 | 132 | C-semantic | 1 |
| 0x081fe3ec | 190 | C-semantic | 1 |
| 0x081ff830 | 92 | C-semantic | 1 |
| 0x081ffbf0 | 744 | C-semantic | 1 |
| 0x081fff24 | 1082 | asm | 1 |
| 0x082006a4 | 422 | C-semantic | 1 |
| 0x08201eec | 310 | asm | 2 |
| 0x082020b4 | 206 | asm | 1 |
| 0x082021a8 | 106 | C-semantic | 1 |
| 0x08202988 | 666 | C-semantic | 1 |
| 0x082065c0 | 1222 | C-semantic | 1 |
| 0x08210878 | 70 | C-semantic | 1 |
| 0x082108c4 | 98 | C-semantic | 1 |
| 0x08211538 | 70 | C-semantic | 1 |
| 0x082121a4 | 62 | C-semantic | 1 |
| 0x08212cd4 | 88 | C-semantic | 1 |
| 0x08213174 | 68 | C-semantic | 1 |
| 0x08213548 | 838 | asm | 3 |
| 0x082142b8 | 62 | C-semantic | 1 |
| 0x08214304 | 82 | C-semantic | 1 |
| 0x082148cc | 1300 | asm | 1 |
| 0x08218e58 | 62 | C-semantic | 1 |
| 0x0821ac20 | 820 | asm | 1 |
| 0x0821b310 | 120 | C-semantic | 1 |
| 0x0821c3f4 | 204 | C-semantic | 1 |
| 0x0821e184 | 74 | C-semantic | 1 |
| 0x082213c8 | 228 | asm | 1 |
| 0x08228894 | 220 | asm | 11 |
| 0x08233f50 | 502 | asm | 1 |
| 0x082341a4 | 1142 | C-semantic | 1 |
| 0x0823a03c | 220 | asm | 1 |
| 0x0823d5a0 | 58 | C-semantic | 2 |
| 0x0823d980 | 334 | asm | 2 |
| 0x0823e4c0 | 1354 | C-semantic | 9 |
| 0x08240530 | 238 | asm | 1 |
| 0x08240928 | 130 | asm | 3 |
| 0x08240932 | 120 | asm | 3 |
| 0x08240a0c | 52 | C-semantic | 2 |
| 0x08240bf8 | 104 | C-semantic | 4 |
| 0x08240cd4 | 276 | asm | 6 |
| 0x08240ea2 | 24 | C-semantic | 1 |
| 0x08240eba | 24 | C-semantic | 1 |
| 0x08241604 | 72 | C-semantic | 1 |
| 0x08241d8c | 50 | C-semantic | 3 |
| 0x08265568 | 46 | C-semantic | 2 |
| 0x082659d4 | 130 | C-semantic | 1 |
| 0x08266a08 | 60 | C-semantic | 1 |
| 0x08266a58 | 152 | asm | 1 |
| 0x0826720c | 806 | asm | 1 |
| 0x082678b0 | 236 | asm | 1 |
| 0x082679c0 | 158 | asm | 1 |
| 0x082681ec | 954 | asm | 2 |
| 0x0826b80c | 132 | asm | 1 |
| 0x0826b8ac | 150 | asm | 1 |
| 0x0826b964 | 88 | asm | 1 |
| 0x0826f72c | 58 | asm | 1 |
| 0x08289248 | 244 | asm | 1 |
| 0x082de47c | 179262 | C-semantic | 3 |
| 0x082e405c | 153646 | asm | 3 |
| 0x082fc6d0 | 486 | asm | 1 |
| 0x082fc8c0 | 392 | asm | 1 |
| 0x0830ac14 | 16 | asm | 1 |
| 0x0830afd2 | 3514 | asm | 4 |
| 0x0830aff6 | 164 | asm | 4 |
| 0x0831763c | 630 | asm | 5 |
| 0x08317658 | 602 | asm | 5 |
| 0x083177cc | 230 | asm | 5 |
| 0x0831780e | 164 | asm | 5 |
| 0x0831800e | 1194 | asm | 10 |
| 0x083199aa | 272110 | asm | 44 |
| 0x08340c78 | 352 | asm | 17 |
| 0x08340cbe | 282 | asm | 17 |
| 0x08340cc2 | 278 | asm | 17 |
| 0x08340d12 | 198 | asm | 17 |
