# RESULTS-PL-W3 — deciding evidence (b): table block deleting distinctive non-zero content

Date: 2027-01-01. Worker under PL coordinator. Material local only;
nothing flashed, no package built, no ledger changes, no branch commits.
Scripts + data in this dir: `enumerate.py`, `adjudicate.py`, `blocks.py`,
`ops.py`, `deletions.json`, `adjudication.json`, `blocks.json`.

## Verdict

**Evidence (b) FOUND — in both bundles, in the header block, plus three
further pinned ops in later table blocks of Pro 3 / one in Pro 2.**
PK §4's premise "the current table samples delete only zeros" is true
of the two samples PK/PG examined (sbd1 block, ls02–ls10 block) but
**false for the table region as a whole**: the full enumeration finds
34 (Pro 3) / 45 (Pro 2) non-zero deletion candidates, and a
partition-robust pin test (§2) proves six of them decisive — their
deleted content has exactly one achievable (length, distance) source
family, all at one distance:

| bundle | deletion @ plain | content (hex) | pinned dist | op length | block (token CT off) |
|---|---|---|---|---|---|
| pro3 | 0x5b, len 6 | `000000000061` | **32** | 3–6 (see §3.1) | header (CT 0x17) |
| pro2 | 0x5b, len 6 | `000000000061` | **32** | 3–6 | header (CT 0x17) |
| pro3 | 0x1d6, len 3 | `7d0000` | **16** | exactly 3 | b3 (CT 0x120) |
| pro3 | 0x235, len 4 | `747f0020` | **16** | 3–4 | b4 (CT 0x16c) |
| pro2 | 0x235, len 4 | `a9730020` | **16** | 3–4 | b4 (CT 0x195) |
| pro3 | 0x278, len 12 unclipped (8 in-table) | `40` + 11×`00` | **128** | 3–8 | b4 (CT 0x16c) |

What this decides and what it does not: §4. Headline constraints —
**(len, offset-from-block-start) is killed** (the dist-128 op's source
precedes its block's plain start), **any 8-bit absolute-offset field is
killed** (sources at plain 0x1c6 and 0x1f8 exceed 255), **(len, dist)
survives every pinned op** (dists 16/32/128 all fit 8 bits), and
**none of the pinned ops is encoded as a phase-0 byte pair in its
token** — the pair reading covers at most a subset of table ops.

## 1. Coverage — what "table region" means here, and how far the alignment is trustworthy

- **Region**: plain FTAB bytes `[0, first segment offset)` — the FTAB
  segment-table region: 0x20-byte bundle header, the `rkosftab`
  pseudo-entry at 0x20, and the 16-byte entries at 0x30
  (tag, off u32le, len u32le, zero u32). Pro 3: `[0, 0x280)`, 37
  entries, first segment `rkos` at 0x280. Pro 2: `[0, 0x310)`, 46
  entries, first segment `rkos` at 0x310. Justification: entries parse
  cleanly (printable tag, zero field = 0, offsets consistent) up to
  exactly that bound and fail on the next 16 bytes in both bundles;
  the bound equals entry 0's segment offset (segment data start).
- **Files**: Pro 3 CTAB `carved_Pro3_9B47/12_CTAB.bin` (6,530,464 B,
  sha256 c5971760…2e992fe), FTAB `13_FTAB.bin` (8,413,184 B,
  28297df5…1aa5); Pro 2 CTAB `carved_Pro2_9B47/11_CTAB.bin`
  (5,898,355 B, e6f611f6…cdbc), FTAB `12_FTAB.bin` (7,811,072 B,
  cda2c5bd…a5b69).
- **Blocks covering the region** (token sections located by exact
  byte search; plain spans from the alignment walk; boundary bytes
  that are 0x00 may sit on either side of a boundary — immaterial):
  5 per bundle — header (plain [0,0x87)), sbd ([0x87,0x107)),
  ls ([0x107,0x187)), b3 ([0x187,0x205)), b4 ([0x205, …), extends past
  the table end into rkos data). Token CT offsets — Pro 3:
  0x17 / 0x7b / 0xd4 / 0x120 / 0x16c; Pro 2: 0x17 / 0x7d / 0xe8 /
  0x14b / 0x195. Full token hex + op lists in `blocks.json`.
- **Alignment**: canonical `difflib.SequenceMatcher(autojunk=False)`
  over CT[0:0x1400] vs plain[0:table_end+0x400]; literals byte-exact.
  Completeness check passes in both bundles: literal bytes + deleted
  bytes = region length exactly (Pro 3: 315 + 325 = 640; Pro 2:
  404 + 380 = 784). Anchors are the entries' tags and offset/length
  fields — long, distinctive, in-order — so the alignment is
  trustworthy at every non-zero byte.
- **Known alignment limits, stated**: (i) inside a zero run, the split
  between literal zeros and deleted zeros is not observable; the
  inventory uses difflib's canonical split, and the pin test (§2)
  quantifies over *all* splits, so no verdict depends on the split.
  (ii) Candidates whose span is a difflib `replace` (token section
  overlapping the plain span) or shorter than 3 bytes are flagged
  low-confidence and excluded from the decisive set. One is refuted
  outright: Pro 2 @0x107 `002cc3` has **zero** earlier occurrences in
  the plain stream, so it cannot be a copy deletion; the bytes are in
  fact literal in CT at 0xfc (`2c c3 00`, ls04's length field) —
  a difflib misplacement against the ls token, not a deletion.
- **Out of scope**: the tail IM4M/MANB table (a different region; PK
  covered it — its copies are 137-periodic) and the string-cluster
  blocks (not table-class). This shard covers exactly the segment-
  table region and its five blocks per bundle.

## 2. Method — enumeration and the pin test

Enumeration (`enumerate.py` → `deletions.json`): every plain-only span
in the alignment, clipped to the region (one span crosses the table
end; recorded unclipped), with plain offset, length, content,
content class, entry/field it belongs to, and uniqueness counts.
**Count method, stated exactly**: for a candidate at plain offset *s*
with byte string *B*, the count is the number of start positions
*p < s* with `plain[p:p+len(B)] == B`, overlapping occurrences
counted, searched in `plain[0:s]` — the whole plain prefix before the
deletion (for this region, the table head only, since the region
starts at bundle offset 0). Counts are also recorded for the
candidate's zero-stripped core.

Raw counts alone over-claim (a 2nd entry of a repeated series
trivially has count 1), so every non-zero candidate went through the
**partition-robust pin test** (`adjudicate.py` → `adjudication.json`).
Model assumptions, both from PG/PK samples: each plain byte is either
literal or covered by exactly one copy op, and every observed copy op
has length ≥ 3 (table pairs {3,6,7}; MANB ≥ 6). An op covering a
non-zero byte *q* inside a deletion `[s,e)` is therefore a contiguous
sub-span `[a,b) ⊆ [s,e)` with `b−a ≥ 3`. For each *q*, the
**achievable distance set** = { a−p : sub-span [a,b) covers q, p an
earlier occurrence of plain[a:b] } (sub-spans with zero earlier
occurrences are impossible ops and create no ambiguity). A deletion
is **DECISIVE** iff every non-zero byte's achievable set is a single
common distance. This is exactly "the source is identified, under
every legal partition of the deletion into copy ops".

## 3. The decisive deletions, in full

### 3.1 Header block, both bundles — copy at distance 32 ending in 'a'

Deletion at plain 0x5b, len 6, content `00 00 00 00 00 61`: the
trailing zero of rtpf's length field (rtpf entry @0x50), rtpf's zero
field, and the first byte of acib's tag (`61` = 'a'; CT literal
resumes at `63 69 62` = "cib"). Why it is decisive: the op covering
byte 0x60 ('a') must start in [0x5b, 0x5e] and end at 0x61 (bytes
0x58–0x5a `60 a2 03` and byte 0x61 'c' are literal), so its length is
3, 4, 5 or 6 and its content is `000061` / `00000061` / `0000000061` /
`000000000061`. Each of those four strings occurs **exactly once** in
plain[0:0x5b] — at 0x3e / 0x3d / 0x3c / 0x3b respectively, i.e. the
tail of the aopf entry plus aopf's tag byte — and every one gives
distance 0x61−len−source = **32**. No other source exists at any
legal length: the only earlier `61` bytes are plain 0x26 ('a' in
"ftab", preceded by `74` 't', not zeros) and plain 0x40 (aopf's tag).
Contrast with the neighbouring 'r' deletion @0x4b (`000000000072`,
rtpf's tag byte), which is **not** decisive: achievable distances
{32, 48} — two earlier 'r'-tags (rkosftab @0x20, rkos @0x30) both fit.

Block pair (Pro 3): token section CT [0x17,0x2c), 21 B:
`ff ff 10 00 fa 36 36 ff 01 3f 07 ff 07 7e 07 7e 07 7f 07 7f 20`;
plain block [0x00,0x87); literal sections CT [0x0f,0x17) +
[0x2c,0x7b). Pro 2: identical except token bytes 5–6 are `37 37`
(the known ±1 field) and its sbd block differs. Op list (Pro 3,
L = literal run, D = deletion; Pro 2 identical except D6@0x16 for
D1@0x13+D6@0x16 placement inside a zero run — same totals):
`L8 L1 D1@0x9[token-overlap] L9 D1@0x13 L2 D6@0x16 L13 D7@0x29 L6
D2@0x36 L3 D5@0x3b L11 D6@0x4b L6 D1@0x57 L3 **D6@0x5b** L6 D1@0x67
L3 D5@0x6b L8 D1@0x78 L2 D5@0x7b L7`. The decisive op is the
**D6@0x5b** term (or a sub-partition of it per the length range
above; all other terms are all-zero). Pro 2's header op list is the
same except for zero-run split placement (D5@0x16 with L10/L14
around it, vs D6@0x16 with L9/L13) — same deletions, same totals.

### 3.2 b3 block, Pro 3 — copy of exactly 3 at distance 16

Deletion at plain 0x1d6, len 3, content `7d 00 00` (Ldn2's seg_off
bytes 2–3 + length byte 0; Ldn2 entry @0x1d0, off 0x7d36e0). The span
is exactly 3 bytes, so the op covering `7d` is the whole span; its
only earlier occurrence is at 0x1c6 (Ldn1's off, 0x7d16e0) —
distance **16**, length **exactly 3**. Token: CT [0x120,0x134), 20 B:
`ff fe 00 01 07 7c 07 7d 07 7f 07 7f 28 02 28 07 78 07 1c 10`;
plain block [0x187,0x205). (Pro 2's Ldn2 off bytes differ — `71 00`,
len-2 span — no decisive op there.)

### 3.3 b4 block, both bundles — copy at distance 16 in the Lho0 offset field

Deletion at plain 0x235, len 4: Pro 3 `74 7f 00 20`, Pro 2
`a9 73 00 20` (Lho0's seg_off bytes 1–3 + length byte 0; Lho0 entry
@0x230). Every ≥3 sub-span covering any of its non-zero bytes occurs
earlier only at distance **16** — the source is the corresponding
span of Ldo2's entry @0x220 (off 0x7f74a0 / 0x73a970: the two
segments' offsets share their high bytes, and both lengths have low
byte 0x20). Op length 3 or 4. Tokens: Pro 3 CT [0x16c,0x182), 22 B
`ff fb 00 84 03 38 03 78 03 1a 02 38 03 78 7f 03 7f 02 f0 30 00 14`;
Pro 2 CT [0x195,0x1ab), 22 B
`ff ab 00 54 03 38 07 78 07 1a 02 38 03 78 76 ef 28 30 00 11 00 10`;
plain block [0x205, …).

### 3.4 b4 block, Pro 3 — copy at distance 128 over bver's length field

Deletion at plain 0x278, len 12 unclipped (`40` + 11×`00`; the
in-table part is len 8: bver's length field `40 00 00 00` + zero
field; the span continues into rkos's zero head past the table end).
The op covering byte 0x278 (`40`) starts at 0x278 (byte 0x277 is
literal) and has length 3–8 — lengths 9–12 have zero earlier
occurrences and are impossible — and every length 3–8 occurs earlier
exactly once, at 0x1f8 (Ldn4's length field, also 0x40, plus its zero
field): distance **128**. Same token/plain block as §3.3.

## 4. What the decisive pairs constrain about the copy-length encoding

Tested against each decisive op's full (token section, plain block)
pair (`blocks.py` → `blocks.json`): readings R1 = phase-0 byte pair
(len,second)/(second,len); R2 = PK W2's re-sliced 16-bit op
`00000`[len:3][field:8] at any bit phase, MSB- and LSB-first;
R3 = 11-bit [len:3][field:8] at any bit phase; field ∈ {dist,
absolute plain offset of source, offset from block start}.

1. **(len, dist) survives; the offset readings are killed.**
   Distances 16, 32, 128 all fit an 8-bit field. Absolute offset
   does not: the §3.2 source is at plain 0x1c6 (454) and the §3.4
   source at plain 0x1f8 (504) — neither fits [field:8]. Offset
   from block start does not: the §3.4 source (0x1f8) precedes its
   block's plain start (0x205), so its block-relative offset would
   be negative. Any future grammar must carry a distance (or an
   offset into a window that starts before the block — i.e. a
   distance in disguise).
2. **The decisive ops are not phase-0 byte pairs.** No aligned byte
   pair (len,dist) or (dist,len) for any legal (len, dist) variant
   of any decisive op occurs in its block's token section (R1: zero
   hits, all six ops). In particular the header token's pairs
   (07,7e)(07,7e)(07,7f)(07,7f) cannot be the §3.1 op (its length is
   3–6, not 7; its distance is 32 = 0x20, not 0x7e/0x7f). If those
   pairs are ops at all, they cover only other (all-zero) deletions
   of the header block — the header block's one len-7 all-zero
   deletion is D7@0x29, whose source under a block-offset reading
   would be plain 0x7f (phyb's zero field, zeros — fits, unprovable).
   So either table blocks mix two op encodings (pair-format for some
   ops, bit-packed for the decisive ones — note the decisive ops'
   tokens are the bit-packed-front blocks b3/b4 and the header,
   whose front `ff ff 10 00 fa 36 36 ff 01 3f 07 ff` is not
   pair-format), or the pair reading of the pair-format tokens is
   itself wrong. The sbd/ls pair tokens remain undecided by this
   shard: every deletion they cover is all-zero or not pinned (§5).
3. **Bit-level encodings: none identified, honestly.** R2/R3
   bit-pattern searches over the decisive tokens produce hits only
   at chance density for 11-bit patterns in ~170-bit tokens
   (e.g. (len 6, dist 32) R3-MSB at bit phase 14 of the header token
   — inside its `ff ff 10` head bytes, the same coincidence in both
   bundles; (len,128) R3 hits saturate the zero-heavy b4 token).
   One R2 16-bit hit ((len 4, field 32) MSB phase 19, Pro 3 b4,
   block-offset variant) is uncorroborated in Pro 2's b4 token and
   is **not claimed**. The constraint this shard delivers is at the
   (len, dist) value level, not the bit level: a successor grammar
   must be able to express ops (3–6, 32), (3, 16), (3–4, 16),
   (3–8, 128) in these blocks, with a distance field of ≥ 8 bits.
4. **Copy length**: pinned lengths are 3, 3–4, 3–6, 3–8. A raw
   [len:3] field (0–7) is consistent with all pinned ops *except*
   possibly §3.4, whose op may be len 8 — if it is, [len:3] needs a
   bias or a wider field; the data here cannot force len 8 (3–7
   remain legal), so this is a conditional constraint, stated as
   such. Length is **not** separable from the zero-run split for
   §3.1/§3.4 — distance is the invariant quantity there; §3.2 pins
   length exactly (3).

## 5. Enumeration summary (full table in `deletions.json` / `adjudication.json`)

Pro 3 — region 640 B: 75 deletions, 325 B deleted, 315 B literal.
41 all-zero deletions (110 B); 34 non-zero candidates (215 B):
4 decisive (§3); 22 not pinned; 8 low-confidence (replace/short).
Pro 2 — region 784 B: 96 deletions, 380 B deleted,
404 B literal. 51 all-zero (162 B); 45 non-zero candidates (218 B):
2 decisive (§3.1, §3.3); 21 not pinned; 22 low-confidence, of which
@0x107 is the refuted artefact of §1 (counted as a candidate in the
raw enumeration, excluded from all verdicts).

Why the rest do not decide anything (the pattern behind the table):
nearly every non-zero candidate is a tag/field fragment of the
16-byte entry grid — `…00 6c 73 30` ("ls0"), `…00 4c 64 6e` ("Ldn"),
`…00 4c 64 6f`, `…00 4c 68 6f`, single tag bytes — whose achievable
distance sets are the entry-grid multiples {16, 32, 48, …}: the
encoder's source is one of several identical earlier entries, so
(len, dist) stays inseparable there exactly as PK found for its two
samples. The decisive exceptions are the places where the grid's
content *breaks* its own periodicity: a tag byte whose letter occurs
in only one earlier tag (§3.1), offset fields of two segments that
coincidentally share high bytes (§3.3), a 0x40 length shared by
exactly two distant entries (§3.4), and an off-by-one offset byte
(§3.2, `7d` in Ldn1/Ldn2 only, at that span position).

### Non-zero candidates — verdict table (condensed; achievable sets in full in `adjudication.json`)

| pro3 off | len | content | verdict |
|---|---|---|---|
| 0x4b | 6 | `000000000072` | not pinned {32,48} |
| 0x5b | 6 | `000000000061` | **DECISIVE 32** |
| 0xeb | 8 | `00000000006c7330` | not pinned {16,32} |
| 0xfa | 9 | `0100000000006c7330` | not pinned |
| 0x10b–0x14b | 8 ×5 | `00000000006c7330` | not pinned {16…} |
| 0x15a, 0x16a | 8 | `0200000000006c73` | not pinned |
| 0x17b | 8 | `00000000006c7331` | not pinned |
| 0x18b | 7 | `00000000006c73` | not pinned |
| 0x1a1 | 1 | `73` | low-confidence |
| 0x1c7 | 12 | `0000200000000000004c646e` | not pinned ({16,32} for 'Ldn' bytes) |
| 0x1d4 | 1 | `e0` | low-confidence |
| 0x1d6 | 3 | `7d0000` | **DECISIVE 16** |
| 0x1da, 0x1eb | 9, 8 | `…4c646e` | not pinned {16,32,48…} |
| 0x1e4, 0x1e6, 0x205, 0x216, 0x232, 0x246 | 1–2 | `e0`,`7d00`,`5b7e`,`7e00`,`6f`,`7f00` | low-confidence |
| 0x1fb | 7 | `00000000004c64` | not pinned |
| 0x20a, 0x21a | 9 | `…4c646f` | not pinned |
| 0x22a | 7 | `0000000000004c` | not pinned |
| 0x235 | 4 | `747f0020` | **DECISIVE 16** |
| 0x23a, 0x24a | 9 | `…4c686f` | not pinned |
| 0x257 | 9 | `002000000000000000` | not pinned {48,143,159} |
| 0x278 | 8 (12 unclipped) | `4000000000000000` | **DECISIVE 128** |

| pro2 off | len | content | verdict |
|---|---|---|---|
| 0x4b | 6 | `000000000072` | not pinned {32,48} |
| 0x5b | 6 | `000000000061` | **DECISIVE 32** |
| 0x107 | 3 | `002cc3` | **refuted artefact** (§1) |
| 0x184, 0x1a1, 0x1d4, 0x1f4, 0x232, 0x264, 0x274, 0x284, 0x286, 0x2f1, 0x2f4, 0x304 | 1 | various | low-confidence |
| 0x1d6, 0x1e6, 0x205, 0x216, 0x246, 0x288, 0x292, 0x2a2, 0x2b2 | 2 | various | low-confidence |
| 0x18b | 7 | `00000000006c73` | not pinned |
| 0x19a | 6 | `010000000000` | not pinned |
| 0x1c7 | 12 | `0000200000000000004c646e` | not pinned |
| 0x1da, 0x1ea, 0x20a, 0x23a, 0x24a | 8–9 | `…4c646e`/`…4c646f`/`…4c686f` | not pinned |
| 0x1fa, 0x21b, 0x22b, 0x28c, 0x29b | 6–8 | `…4c64`/`…4c646f`/`…4c` | not pinned |
| 0x235 | 4 | `a9730020` | **DECISIVE 16** |
| 0x257, 0x267, 0x278, 0x2a7, 0x2b7, 0x2ca, 0x2db | 7–11 | Lpn/Lpo-region spans | not pinned |

## 6. Implications for the PK blocker

- PK §4 evidence (2) — "a table-region block whose deleted span
  contains non-zero, non-periodic bytes" — **exists in current
  holdings**; PK's contrary impression came from examining only the
  sbd1 and ls02–ls10 samples. The (len,dist) vs (len,offset)
  question PK left inseparable is now **separated in favour of
  distance** by §3.4 + §3.2 (constraint 1, §4).
- What remains open, unchanged in kind: the bit-level encoding of
  (len, dist) in the bit-packed token fronts (b3/b4/header fronts),
  and whether the pair-format tokens (sbd/ls) use the same encoding
  at a byte-aligned phase or a genuinely different sub-format —
  their deletions still cannot decide it (all all-zero or
  grid-periodic). A successor should fit candidate bit grammars
  against the four pinned (len, dist) value constraints of §4.3
  first; any grammar that cannot express (3,16) in b3's 20-byte
  token or (3–8,128) in b4's 22-byte token is dead on arrival.
- Not claimed: that the pinned ops are single ops in the encoder's
  own parse (the pin test proves every legal partition sources the
  non-zero bytes from the pinned distance; a partition into smaller
  ops at the same distance is possible for §3.1/§3.3/§3.4), and no
  bit-level field assignment is claimed (§4.3).

Token-savers: rtk 3 calls, ctx 0 calls
