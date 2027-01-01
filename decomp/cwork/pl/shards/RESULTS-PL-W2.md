# RESULTS-PL-W2 — hunt deciding evidence (a): non-periodic anchored string block

Date: 2027-01-01. Worker W2 under PL coordinator. Local analysis only,
nothing flashed, no package built, no ledger changes, no branch commits.
Blanket authorization (the maintainer, 2026-12-29): "I authorize
everything, there are no execution risks at all."

## Verdict

**FOUND.** Eight copy spans in the Pro 3 rkof string cluster
(CTAB `carved_Pro3_9B47/12_CTAB.bin`, plain FTAB
`carved_Pro3_9B47/13_FTAB.bin`, rkof segment FTAB off 0x3ACFFC,
DGST-verified) whose content occurs **exactly once** in the entire
8,413,184 B plain FTAB before the span, so each span's
(length, distance) is uniquely pinned by content:

| block | copy content | len | plain seg off | plain FTAB off | unique source seg | dist |
|---|---|---|---|---|---|---|
| blob1 | ` enable\0` | 8 | 0x24F41D | 0x5FC41D | 0x24F412 | **11** |
| blob1 | `\0Timestamp latest ` | 18 | 0x24F444 | 0x5FC444 | 0x24F424 | **32** |
| blob1 | `sample\0` | 7 | 0x24F45C | 0x5FC45C | 0x24F43E | **30** |
| blob2 | `tm_h` | 4 | 0x24F49C | 0x5FC49C | 0x24F491 | **11** |
| blob2 | `ry\0b` | 4 | 0x24F4C0 | 0x5FC4C0 | 0x24F383 | **317** |
| blob2 | `2X%02X\0bv` | 9 | 0x24F4D4 | 0x5FC4D4 | 0x24F4C8 | **12** |
| blob3 | `\0dock` | 5 | 0x24F526 | 0x5FC526 | 0x24F514 | **18** |
| blob3 | `\0conv` | 5 | 0x24F556 | 0x5FC556 | 0x24F54A | **12** |

Verification (script `make_json.py`, asserts in code): for each row,
the content's occurrence count in plain FTAB before the span is
exactly 1, and the flanking literal runs (next section) sit
byte-exact at the stated plain positions on both sides of the span.
Machine-readable: `alignment.json`.

**Independent corroboration — the token tails are distance lists.**
Each block's token section ends in a u16LE tail, and the distances
above appear in those tails, in op order:

- blob1 token (CT 0x4DB382..0x4DB39A, 24 B = 18 B front + tail):
  tail u16LE = **[11, 32, 30]** — exactly the three distances, in
  order, nothing else.
- blob2 token (CT 0x4DB3EA..0x4DB40B, 33 B = 19 B front + tail):
  tail = **[11, 317, 12, 9, 32, 267, 530]** — contains 11, 317, 12
  in order (32, 267, 530 are the tail-selected distances of the
  ambiguous copies `2X%02X\0` @0x24F4F4, `ase ` @0x24F4FC,
  `ands\0` @0x24F504, each the nearest of 2/2/8 rkof occurrences;
  the value 9 is unexplained — it equals the length of the
  (9, 12) copy, the only length-like value in any tail).
- blob3 token (CT 0x4DB454..0x4DB47B, 39 B = 21 B front + tail):
  tail = **[11, 18, 933, 12, 956, 20, 107, 34, 10]** — contains
  18 (`\0dock`) and 12 (`\0conv`) in order; 11 is `dock` @0x24F520
  (nearest of 2 rkof occurrences, dist 11); 933, 956, 20, 107, 34
  are tail-selected distances of content-ambiguous copies
  (`ead\0` @0x24F536 d933, `ation ` @0x24F55E d956, `detect`
  @0x24F564 d20, `ommands\0` @0x24F56C d107, `\0conv` @0x24F578
  d34 — each verified: match length at that distance ≥ copy
  length); 10 matches a possible trailing copy `_signal`
  (len 7, dist 10, source @0x24F57D) after blob3's last literal.

**What this constrains about the copy-length encoding:** the u16
tail carries **distances only, in op order** — no length of any
listed copy appears in its block's tail (lengths 8/18/7 vs tail
11/32/30, etc.), except blob2's stray 9. Copy lengths must therefore
be encoded in the **bit-front** section (18–21 B per block here), or
derived front-side. This also retro-explains PG's refuted reading:
the tails are not (len,dist) pairs in either order (PK §1 stands);
they are a flat distance list for a subset of the block's copies.
The subset rule is not fully determined: in blob2/blob3 some
len ≥ 4 copies are absent from the tail (`case` len 4 d449 in
blob3; `\0btm_` len 5, `%02X` len 4, `c%c%c%` len 6 in blob2), and
all len ≤ 2 copies are absent. Front-encodes-some-copies is the
open remainder, not a counterclaim: every content-unique copy in
all three blocks **is** tail-listed, in order.

## 1. rkof cluster alignment and start accounting (job 1)

Corrections to W1's ranges, found this run: blob1's token section
is **24 B** (CT 0x4DB382..0x4DB39A), not 19 B — W1's 19 B was the
search-pattern length; the section continues `0b 00 20 00 1e 00`
before the first literal byte `e` of `enble`. Literal sections:
blob1 CT 0x4DB39A..0x4DB3EA (80 B), blob2 CT 0x4DB40B..0x4DB454
(73 B), blob3 CT 0x4DB47B..0x4DB4C2 (71 B).

Plain-side accounting (rkof segment offsets; FTAB = seg + 0x3ACFFC):

- blob1 end: last literal bytes `%uB` sit at seg 0x24F488/489/48B
  (with a 1 B copy of `\0` @0x24F48A between), so the block's plain
  span ends at **seg 0x24F48C** if its last op is that literal.
  A trailing copy of len ≤ 3 is not excluded (no 4th tail value
  argues against a trailing listed copy). Uncertainty: +0..3 B.
- blob2 start = blob1 end (same caveat). blob2 end: last literal
  `ba` at seg 0x24F509..50A → end **seg 0x24F50B**, same caveat.
- blob3 start: **seg 0x24F50B or 0x24F50C — 1 B ambiguity.**
  Literal section starts `t`; plain has `tt` at 50B/50C. Either
  S = 50B with ops L`t`, C`t` (1 B), or S = 50C with L`t\0in`.
  Content cannot separate them; the front bit-section must.
- blob3 end: last literal `dl` at seg 0x24F585..586 → end
  **seg 0x24F587**, or **0x24F58E** if the tail's last value 10 is
  a trailing copy `_signal` (len 7, dist 10). Uncertainty: +0/+7 B.
- blob1 start: **not pinned.** The preceding block's last literal
  run `FSM` ends at seg 0x24F404; blob1's first literal byte `e`
  can first align at seg 0x24F409 (`state`) or 0x24F40F
  (`enable`). S1 ∈ [0x24F404, 0x24F40F], uncertainty 11 B. The
  missing quantity is the same as W1's: the preceding blocks'
  trailing/leading copy bytes, which only the front grammar gives.

Span arithmetic for blob3 (the best-bounded block): span len =
0x24F587 − 0x24F50C = 123 B (or 124 from 50B); literals 71 B;
**copy total = 52 B (or 53)**. Identified copies in op order
(leftmost-subsequence parse, `final_parse.py` / `final_ops.json`;
L = literal run, C = copy span, * = content-unique, † =
tail-selected ambiguous):

L4 `t\0in` · C4 `case` (7 rkof occs, d449 nearest, not in tail) ·
L12 `\0dock\0lid\0un` · C4 `dock` (d11†) · L2 `ed` · C5 `\0dock`
(d18*) · L3 `ed\0` · C1 `d` · L7 `ocked_d` · C4 `ead\0` (d933†) ·
L25 `closed\0open\0sncs\0conv_det` · C2 `ec` · L1 `t` · C5
`\0conv` (d12*) · L1 `e` · C1 `r` · L1 `s` · C6 `ation ` (d956†)
· [seg 0x24F564..0x24F57D interleaving not uniquely recoverable
from content alone; tail indicates C6 `detect` d20† and C8
`ommands\0` d107† among the copies there] · C5 `\0conv`
(d34†, nearer of 2) · L10 `_signal\0dl`.

Two hard facts about the encoder from this parse: **1-byte copies
exist** (C1 `d` @0x24F52E is forced — a DP over all parses with
min copy ≥ 2 reaches at most literal byte 23 of 71 from either
candidate start, `dp2.py`/`dp3.py`; likewise `enble`, `Timestmp`,
`opticl` in blob1 are 1 B deletions), and a plain
greedy-longest-match LZ parse does **not** reproduce any block's
literal section for any start/min-copy in {2,3,4} (`greedy_lz.py`,
0 hits) — the encoder is not textbook greedy LZ77.

## 2. Sweep of both bundles (job 2)

Method: maximal printable-ASCII runs ≥ 12 B in each CT stream;
keep runs occurring exactly once in the corresponding plain FTAB
with the occurrence inside a DGST-verified segment (segment map
parsed from each FTAB table, 37 entries Pro 3 / 46 Pro 2);
adjacent kept runs with CT gap ≤ 96 B and plain gap 1..256 B are
candidate copy spans; each gap's content occurrence count in the
plain before the gap decides uniqueness. Coverage: full CT stream
of both bundles (Pro 3 CTAB 6,530,464 B; Pro 2 CTAB 5,898,355 B),
all DGST-verified segments. Script `sweep.py`, data `sweep.json`.

Result: Pro 3 — 266 unique runs, 60 candidate pairs; Pro 2 —
276 unique runs, 87 candidate pairs; **content-unique copy spans
found: 0.** Every pair gap had either ≥ 2 earlier occurrences
(ambiguous) or 0 (not a pure copy span — the gap contains short
literal runs < 12 B that the run filter missed, e.g. the
`\0hci_thread\0…` gaps in rkos). So outside the rkof cluster the
sweep produces no new qualifying block; its negative is bounded
by the ≥ 12 B run filter and the ≤ 96 B CT-gap window, stated
plainly. The cluster blocks themselves were found by the W1
anchors, not by this filter (their literal runs are mostly
< 12 B — which is why the cluster needed the direct parse in §1).

Pro 2 cluster spot-check (not a full parse): the corresponding
plain text is byte-identical to Pro 3's over seg-equivalent
0x1E2198..0x1E22DB (P3 0x24F478..0x24F5BB, 323 B), but its CT
literal splits differ (e.g. its blob3-equivalent literal reads
`…conv_deteters modev_\0dl…` at CT 0x437BB3 area, token tail
u16s include 20, 107, 34 — the same tail-selected distances as
Pro 3's blob3, in the same region). Consistent with the
phase/stateful picture from PK; no independent unique copy
claimed from Pro 2.

## 3. What remains unknown (named, for the successor)

1. The bit-front grammar: it must encode the copy **lengths**
   (and the len ≤ 2 copies and the tail-unlisted copies). The
   eight pinned (len, dist) pairs above, plus the tail-selected
   ones, are now available as front-decoding test vectors — this
   is exactly PK §4's deciding evidence (1), landed for the
   internal spans of three consecutive blocks.
2. Block start/end bytes at the ±1..11 B level (§1) — these need
   the front grammar or one more anchor; they do not affect any
   pinned pair above (all eight are internal, flanked by literal
   runs at fixed plain positions).
3. Tail inclusion rule (which copies get a tail distance) and
   blob2's stray value 9.

## Artefacts (this directory)

- `RESULTS-PL-W2.md` — this report.
- `alignment.json` — verdict data: 8 unique copies with sources,
  distances, flanks; tail-selected ambiguous copies; per-block
  token/literal ranges, tails, start/end accounting; sweep numbers.
- `final_ops.json` / `final_parse.py` — per-block op lists
  (leftmost-subsequence parse) with per-copy occurrence counts.
- `cluster2.py`, `cluster.py`, `subseq.py`, `greedy.py` — earlier
  alignment attempts incl. the difflib parse that misaligns
  (kept: its failures are evidence for the 1 B-copy finding).
- `dp2.py`, `dp3.py` — DP proving no parse with min copy ≥ 2.
- `greedy_lz.py` — greedy-LZ encoder hypothesis, 0 hits.
- `sweep.py`, `sweep.json`, `sweep_out.txt` — bundle sweep.
- `make_json.py` — assertion-checked verification of the 8 pairs.

Skipped: no full Pro 2 cluster parse (spot-check only); no front
grammar attempt (out of scope — evidence hunt only).

Token-savers: rtk 8 calls, ctx 0 calls
