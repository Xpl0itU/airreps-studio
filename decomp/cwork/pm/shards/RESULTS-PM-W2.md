# RESULTS-PM-W2 — the ~32-bit head field: elimination, no winning semantics

Date: 2027-01-01. Worker W2 under PM coordinator. Local analysis only;
Apple material never left the box; nothing committed (coordinator
commits). Blanket authorization (the maintainer, 2026-12-29):
"I authorize everything, there are no execution risks at all."

## 0. Headline

**No candidate semantics survives held-out prediction.** Every
content-derived reading (counts, bitfields, checksums, packed
distances, bitmaps, φ) is killed by named counterexamples, most of
them by one structural fact the dataset exposes:

**head32 is a function of block label, not of block content.**
For header, ls and b3, the first 32 token bits are *bit-identical
across the two bundles* while the plains, op counts, copy counts,
literal bytes and deleted bytes all differ. Within Pro 3, sbd and
ls share head32 exactly while literal bytes differ (70 vs 57) and
deleted bytes differ (58 vs 71). The PL surplus (token bits − op
bits) is likewise label-constant across bundles (header 33, sbd 32,
ls 32, b3 34, b4 37 in both) while op counts differ (e.g. sbd 32 vs
23 ops). Whatever the head is, it does not encode anything about
the block's own ops or plain. Surviving possibilities are in §4.

## 1. Dataset (dataset.json, built by build_and_test.py)

29 rows: 10 table tokens (blocks.json, both bundles), 3 Pro 3
string blobs (fronts extracted from CTAB at 0x4DB382/0x4DB3EA/
0x4DB454 + known u16 tails), 1 partial Pro 2 blob3-equivalent row
(spot-check only: tail u16 subsequence [20, 107, 34] re-verified in
place at CT 0x437B9A..; front boundaries unpinned, no token bits
claimed — a full Pro 2 cluster parse does not exist in PL W2 data),
15 MANB tokens (PK W3 token table + oplists + PL W1 φ). Per row:
full LSB-first bit string, block class, bundle, label/transition,
token/plain lengths, literal bytes, deleted bytes, op/copy/
literal-run counts, pinned (len,dist) pairs, first op, φ (MANB).
28 rows carry token bits; the partial row carries none.

Head32 (LSB-first stream) per non-MANB row:

| row | head32 | plain | ops | copies | lit | del |
|---|---|---|---|---|---|---|
| P3 header | 11111111111111110000100000000000 | 135 | 28 | 13 | 88 | 47 |
| P2 header | 11111111111111110000100000000000 | 135 | 27 | 12 | 90 | 45 |
| P3 sbd | 11111111111111110000000000000000 | 128 | 32 | 15 | 70 | 58 |
| P2 sbd | 11111111111111110100100010000000 | 128 | 23 | 11 | 82 | 46 |
| P3 ls | 11111111111111110000000000000000 | 128 | 32 | 15 | 57 | 71 |
| P2 ls | 11111111111111110000000000000000 | 128 | 34 | 17 | 79 | 49 |
| P3 b3 | 11111111011111110000000010000000 | 126 | 35 | 17 | 56 | 70 |
| P2 b3 | 11111111011111110000000010000000 | 126 | 35 | 17 | 54 | 72 |
| P3 b4 | 11111111110111110000000000100001 | 139 | 34 | 17 | 53 | 86 |
| P2 b4 | 11111111110101010000000000101010 | 283 | 85 | 42 | 105 | 178 |
| P3 blob1 | 11111110011111110010000100100000 | 136 | 30 | 15 | 80 | 56 |
| P3 blob2 | 11111111101111110010001001001111 | 127 | 29 | 14 | 73 | 54 |
| P3 blob3 | 11111111111101111011010001111101 | 123 | 25 | 12 | 71 | 52 |

Caveats: P2 b4's op list is clipped at a different plain end
(0x320 vs P3 0x290), so the b4 pair is not a like-for-like block;
P2 sbd's token is 25 B vs P3's 20 B (see §4).

## 2. Elimination table

Method for (a)–(c): fit on one bundle, predict the other exactly;
both directions run. Windows: offsets 0–16, widths 8/12/16/24/32,
LSB-stream and MSB-stream bit orders (test2.py).

| candidate | fit/predict | verdict + named counterexample |
|---|---|---|
| (a) any single count (op, copy, lit-run, lit bytes, deleted bytes, plain len, token len) as raw integer ± constant bias in any window/order | 0 exact held-out hits in either direction, any window | KILLED. Direct: P3 ls vs P2 ls — head32 identical, op_count 32≠34, copies 15≠17, lit 57≠79, del 71≠49. A function of any of these cannot take the same value on both rows. P3 sbd vs P3 ls kills lit/del counts within one bundle (head32 identical, lit 70≠57, del 58≠71). |
| (b) bitfield splits [8][8][16], [16][16], [8][8][8][8] of counts (±1 per field allowed) | 0 hits over all covariate permutations, both orders, all rows | KILLED, same counterexamples: any field carrying lit/del/op/copy counts must differ on the ls pair; it does not. |
| (c) checksum of plain / literals / token-after-head: CRC-32, Adler-32, FNV-1a-32, byte sum, XOR fold; full, low or high 16/32 bits vs head window | 0/10 table rows exact for every variant; best partial low-bits match 0/10 | KILLED. Direct: ls pair — head32 identical, plain differs, crc32(plain) cee6f27b (P3) vs 8057383b (P2), sum 8300 vs 7764. Same for header (5dda4305 vs 8d852646) and b3 (b2c05784 vs e20f8d9f). No function of the plain can be bundle-invariant here. |
| (d) φ-derived value | φ is defined only for MANB (no 1^48 run in table/string tokens) | NOT APPLICABLE to the ~32-bit head. For MANB's own 11-bit head: it is transition-constant across bundles (lpda→phyb `11011111110`, phyb→rkof `11100111111`, rkof→rkos / rkos→rtpf `11001111111` in both bundles) — a per-transition descriptor, already tested as a C1 length code by PK W3 (FAIL, head not a function of C1 len). MANB has no 32-bit head; its pre-front structure is [lead 0^a][head 11][region 36], a different field. |
| (e) table distances packed in the head | see §3 | KILLED for all-distances packing (budget arithmetic + dist-128 pin vs ≤3-bit widths + positional test 0 hits). |
| (f) self-delimiting prefix (unary/Elias length explaining surplus 32–37) | initial 1-runs: header 16, sbd 16, ls 16, b3 8, b4 10 — identical across bundles per label; surplus is label-constant across bundles while every length covariate differs on at least one pair | KILLED as a content-length code: a self-delimiting length of anything content-derived must vary where its referent varies; the sbd pair (ops 32 vs 23, token 20 vs 25 B, same surplus 32, different head bits after bit 16) and the ls pair (identical head, different everything) leave no referent. The surplus variation 32–37 is per-label, i.e. it behaves like a fixed per-block header size, not a coded length. |
| (g) bitmap of plain byte status (zero / nonzero / deleted / literal) over the first 32 plain bytes, direct or inverted | no table row reaches 28/32 matches in any of the 8 readings | KILLED (test2.py). |
| (h) head RLE = unary stream of D/C or L lengths | RLE40 printed per row in test2.py output; no row's head run sequence matches its D or L length sequence (e.g. P3 header head runs 16,4,1,12,1,1,5… vs D lens 1,1,6,7,2,5… and L lens 8,1,9,2,13…) | KILLED on all 13 non-MANB rows. |
| (i) deinterleaved bit planes (blob3, the one row with a proven front start) | even bits 1111110111000110, odd bits 1111111101101111 — neither is a unary op stream for blob3's known first ops (L4 C4…) nor a count window hit under (a) | KILLED on the only testable row. |

## 3. Job-4 arithmetic: can the head hold the table distances?

No, for the full set, in any fixed-width packing:

- D-op (deletion-group) counts per table block: header 13/12,
  sbd 15/11, ls 15/17, b3 17/17, b4 17/42 (P3/P2). True copy count
  is ≥ the D-op count (each D is one or more copies).
- Head budget: ≤ 37 bits (the largest surplus).
- Distances reach 128 (P3 b4 pin). Unscaled, a distance needs
  ≥ 8 bits → ≥ 96 bits for the smallest block. Scaled by 16
  (all pins are multiples of 16: 16, 32, 128 → 1, 2, 8), the
  value 8 needs 4 bits → 4 × 11 = 44 bits for the smallest block
  (P2 sbd), already over budget; every other block needs 48–68.
  3-bit scaled fields cap at 7 = dist 112, killed directly by
  the dist-128 pin (P3 b4 @0x278). Variable-width/unary packing
  is not fixed-width, but the pinned values at their D-op slots
  were also tested positionally: widths 3–8, offsets 0–8, both
  orders, scales 1 and 16, slot = D-op index of the pin
  (header dist 32 at D-index 8/7, b3 dist 16 at 10, b4 dist 16
  at 7, b4 dist 128 at 14): **0 hits**. The earlier any-slot
  4-bit/scale-16 "hit" is vacuous (value 1, 2 or 8 occurs in
  almost any 32-bit string at some slot) and is not evidence.
- Conclusion: the head cannot be where the table distances live,
  even before the §2 content-invariance kills it independently
  (ls pair: identical head, different deletions, so different
  distance multisets under any encoder-true parse close to the
  difflib one).

## 4. What survives (not semantics — constraints for the coordinator)

1. Head32 + surplus are **label-determined on this data**:
   identical across bundles for header/ls/b3, identical within
   P3 for sbd/ls. The head behaves like a per-block (per-entry?)
   constant descriptor, not a function of the packed content.
   Candidates not excluded: a descriptor of the FTAB *entry*
   the block belongs to (entry metadata was not a covariate —
   the table region's entries differ per bundle in count, 37 vs
   46, yet heads match, which already weakens entry-count
   readings), or a fixed magic/format word per block class.
2. **The head may not be a field of the token at all.** The
   header token at CT 0x17 sits inside a longer structure:
   CT bytes 0x10..0x18 are `11 00 09 ff ff ff ff ff ff` before
   the token's `10 00 fa…`. blocks.json's start offsets were
   chosen by pattern, not by a proven boundary; part of the
   "head" could belong to the preceding segment-descriptor
   stream (the same stream that carries the MANB tokens and
   name literals interleaved in this region). This would explain
   label-constancy: the bits would be the *previous* structure's
   tail, shared because the preceding entries are shared.
3. Two suspect rows bound the claim: P2 sbd (token 25 B vs 20 B,
   head diverges after bit 16 — possible start misalignment in
   blocks.py) and P2 b4 (different plain clip). If either
   extraction is off, the label-constancy claim strengthens,
   it does not weaken: the clean pairs (header, ls, b3) already
   carry every kill in §2.
4. Next deciding evidence, named: an encoder-true table op list
   (PM W1's job) fixes the true front start; the head question
   then reduces to reading the bits *before* that start against
   the segment-descriptor stream that precedes each token in CT,
   i.e. parse the descriptor stream itself (names + MANB tokens
   + these blocks are one interleaved sequence at CT 0x0–0x1C0+).
   Until the front start is proven, "head length" per block is
   itself unproven — the 32–37 surplus inherits the difflib
   op lists' error.

## 5. Artefacts (this directory)

- `dataset.json` — 29-row dataset (28 with token bits).
- `build_and_test.py` — dataset builder + candidates (a)–(f).
- `build_out.txt` — its full output.
- `test2.py` — MSB-stream windows, RLE, bitmap, deinterleave,
  cross-bundle counterexample tables.
- `test3_out.txt` — positional distance-slot test + checksum
  counterexample values.
- `candidate_results.json` — machine-readable hit lists (all empty).

Skipped: no full Pro 2 string-cluster parse (does not exist in the
inherited data; the one partial row is labelled as such); no CRC
variants beyond CRC-32/Adler/FNV-1a/sum/XOR — the ls-pair
counterexample kills every function of the plain at once, so
further hash variants cannot revive (c).

Token-savers: rtk 2 calls, ctx 0 calls
