# RESULTS-PN-W2 — Pro 2 cluster token at CT 0x437B7D: encoder-true parse + deferred-field verdict

Date: 2027-01-01. Worker W2 under PN coordinator. Local analysis
only; Apple material never left the box; nothing flashed, no
package built, no ledger standings changed, no commits.
Blanket authorization (the maintainer, 2026-12-29): "I authorize
everything, there are no execution risks at all."

Scripts + state in this directory: `pn_parse.py` (first DP,
wrong literal ranges — kept as evidence), `pn_grid.py` /
`pn_grid2.py` (maximal-run grid over head × literal-split,
0 solutions — kept), `pn_parse2.py` (the successful
front-constrained DP, split runs allowed, deficits {0, 8, 16}),
`pn_enum.py` + `enum_stats.json` (parse enumeration),
`state_precompute.json`, `result_flex.json`.

## 0. Verdict (answer first)

**Hypothesis DIES as a general mechanism.** This block's front
is consumed **exactly, 152/152 bits, with ZERO surplus in every
valid parse** (achievable end-bit set across all parses =
{152}, DP-proven, §4), while the block carries a **forced
unlisted len ≥ 4 copy** — C9 `commands\0` @rel47, run 1,
deficit 8, nearest distance **5749** — whose distance appears
nowhere in the front (there is no surplus for it to appear in).
This is blob2's pattern, not blob3's. Corpus score: blob1
(field-free, W1), blob2 (field-free), this Pro 2 block
(field-free) vs blob3 (sole field carrier) — **blob3 stands
alone, 1 of 4.**

## 1. Layout corrections to the inherited picture (byte-proven)

PM's token location and tail were right; the plain span and
the literal split were not.

- **Front**: CT 0x437B7D..0x437B90, 19 B, 152 bits, LSB-first
  per byte, 32-bit head. Confirmed by the parse (§3).
- **Tail**: immediately after the front, CT 0x437B90..0x437B9E,
  7 × u16LE, re-read from the bytes:
  **[12, 819, 20, 107, 34, 4997, 10]** — PM's reading verified
  exactly. The (20, 107, 34) triple is unique in the whole
  CTAB as consecutive u16LEs.
- **Gap**: 6 bytes at CT 0x437B9E..0x437BA4
  (`9c 25 40 0d 3a 0f`) sit between tail and literal section;
  not consumed by this block's parse; unassigned (neighbouring
  structure), named here so nobody re-derives it.
- **Literal section**: ONE contiguous section after the tail,
  CT 0x437BA4..0x437BA4+68 (68 B):
  `osed\0open\0sncs\0conv_deteters modev_\0dltriggongosource_p\0qd\0vd\0adrs\0d`.
  There is **no split literal section for this block**. The
  bytes PM/dp_p2 took as the "before" part
  (CT 0x437B5F..0x437B7D, `t\0in\0dock\0lid\0uneded\0ocked_dcl`)
  are the tail of the *previous* block's literal section —
  the token simply sits between the two blocks' literal
  sections, as in Pro 3's layout. dp_p2 timed out because it
  was parsing the wrong plain span against the wrong literal
  bytes; with the corrected span/section the DP finishes in
  122 states.
- **Plain span**: FTAB **0x542A08..0x542A88 (128 B)** — it
  starts 48 B *inside* the Pro 3 blob3-equivalent span
  (which is FTAB 0x5429D8..0x542A5A in Pro 2), i.e. Pro 2's
  block boundaries in this cluster are shifted +48 B
  relative to Pro 3's. Plain:
  `osed\0open\0sncs\0conv_detect\0conversation detect commands\0mode\0conv_signal\0dl_signal\0triggers\0ongoing\0source_pause\0qd\0tvad\0addrs\0d`

## 2. Why the inherited attempt failed (for the record)

With PM's span (0x5429D8) and literal ranges, the front's
first op run after the head is 1^24, but the span's first
literal run can only be L4 (`t\0in`) — every head offset
0..64, four bit-order transforms, and a 61,880-combination
maximal-run grid over (head × literal-split × free end) all
return zero parses (`pn_grid*.py`). The decisive clue was
literal-section archaeology: the after-tail section's first
24 bytes match FTAB 0x542A08..0x542A20 byte-exactly, exactly
the front's first run length (L24).

## 3. The parse (one encoder-true parse; forced facts in §4)

Front-constrained DP (`pn_parse2.py`): front runs + literal
bytes + tail as hard constraints; copy feasible iff
FTAB[p] == FTAB[p−d] over the copy (absolute FTAB coords);
copy length branches over deficits {0, 8, 16} (W1's blob1
−16 attestation included; this block uses 0 and 8 only).
`bp` = front bit offset of the op's run.

| op | rel | bp | run | len | def | dist / dists | content |
|---|---:|---:|---:|---:|---:|---|---|
| L24 | 0 | 32 | 24 | 24 | – | – | `osed\0open\0sncs\0conv_dete` |
| C*1 | 24 | 56 | 1 | 1 | 0 | listed 12 (feasible [9, 12, 26, …], nearest 9) | `c` |
| L1 | 25 | 57 | 1 | 1 | – | – | `t` |
| C5 | 26 | 58 | 5 | 5 | 0 | unlisted, dists [12] (unique) | `\0conv` |
| L3 | 31 | 63 | 3 | 3 | – | – | `ers` |
| C*6 | 34 | 66 | 6 | 6 | 0 | listed 819 (nearest 819) | `ation ` |
| C*6 | 40 | 72 | 6 | 6 | 0 | listed 20 (nearest 20) | `detect` |
| L1 | 46 | 78 | 1 | 1 | – | – | ` ` |
| C9 | 47 | 79 | 1 | 9 | **8** | **unlisted**, dists [5749, 68227, 163568, 164081], nearest 5749 | `commands\0` |
| L4 | 56 | 80 | 4 | 4 | – | – | `mode` |
| C*1 | 60 | 84 | 1 | 1 | 0 | listed 107 (feasible [5, 34, 46, …, 107], nearest 5) | `\0` |
| C*3 | 61 | 85 | 3 | 3 | 0 | listed 34 (nearest 34) | `con` |
| L2 | 64 | 88 | 2 | 2 | – | – | `v_` |
| C*6 | 66 | 90 | 6 | 6 | 0 | listed 4997 (nearest 4997) | `signal` |
| L3 | 72 | 96 | 3 | 3 | – | – | `\0dl` |
| C*8 | 75 | 99 | 8 | 8 | 0 | listed 10, dists [10] (unique) | `_signal\0` |
| L5 | 83 | 107 | 5 | 5 | – | – | `trigg` |
| C4 | 88 | 112 | 4 | 4 | 0 | unlisted, nearest 9581 | `ers\0` |
| L4 | 92 | 116 | 4 | 4 | – | – | `ongo` |
| C4 | 96 | 120 | 4 | 4 | 0 | unlisted, nearest 3392 | `ing\0` |
| L8 | 100 | 124 | 8 | 8 | – | – | `source_p` |
| C4 | 108 | 132 | 4 | 4 | 0 | unlisted, nearest 3898 | `ause` |
| L4 | 112 | 136 | 4 | 4 | – | – | `\0qd\0` |
| C1 | 116 | 140 | 1 | 1 | 0 | unlisted, nearest 33 | `t` |
| L1 | 117 | 141 | 1 | 1 | – | – | `v` |
| C1 | 118 | 142 | 1 | 1 | 0 | unlisted, nearest 10 | `a` |
| L4 | 119 | 143 | 4 | 4 | – | – | `d\0ad` |
| C1 | 123 | 147 | 1 | 1 | 0 | unlisted, nearest 1 | `d` |
| L4 | 124 | 148 | 4 | 4 | – | – | `rs\0d` |

Accounting: literals 68/68 B consumed; copies 60 B;
span 24+1+1+5+3+6+6+1+9+4+1+3+2+6+3+8+5+4+4+4+8+4+4+1+1+1+4+1+4
= 128 B ✓; tail consumed 7/7 in op order
(12, 819, 20, 107, 34, 4997, 10) ✓; front bits end at 152/152,
leftover `` (empty) ✓. Rebuild from ops alone reproduces the
FTAB span byte-identically (the DP's transitions are the
rebuild). All 7 listed copies use their nearest occurrence
(819, 20, 4997, 10 are nearest by the dist sets; 107 and 34
are taken as listed with nearer feasible distances existing
for the split pieces — see the ambiguity note).

## 4. Forced facts (parse-independent, DP-proven)

1. **Zero surplus is forced.** The set of achievable end-bit
   positions over *all* valid parses (split runs allowed,
   deficits {0, 8, 16}, any re-segmentation) is exactly
   **{152}**. Bit accounting, every parse:
   **152 total = 32 head + 120 op-run bits + 0 surplus +
   0 terminator/padding.** There is no field window to read.
2. **An unlisted len ≥ 4 copy is forced.** At rel47 the only
   completion-reaching option from its (forced) state is
   unlisted C9 `commands\0`, run 1, deficit 8, nearest
   distance **5749**; it appears in all 20,000 enumerated
   parses (enumeration cap; the tail-region re-segmentations
   are what generate the parse multiplicity). Its distance
   5749 is carried nowhere — no tail entry, no front field.
3. **First copy**: the block's first copy is **C1 `c`
   @rel24, len 1** — in *both* surviving variants of the
   d12 assignment:
   (a) `c` listed at d12 and `\0conv` @rel26 unlisted
   (its feasible dist set is the singleton [12]); or
   (b) `c` unlisted (feasible dists [9, 12, 26, …],
   nearest **9**) and `\0conv` listed at d12.
   Both parses were explicitly constructed (forbid-listed
   DP runs, §pn_enum follow-up). So the first copy is a
   len-1 copy, listed-or-unlisted by a swap the bytes do
   not decide — **not** a len ≥ 4 unlisted first copy.
   The blob1/blob3 positional pattern (unlisted len ≥ 4
   first copy) does **not** hold here.
4. Non-forced, stated plainly: re-segmentations exist in
   the tail region (rel ≥ 83; >20,000 parses), and the
   C*1 `\0` d107 + C*3 `con` d34 split at rel60/61 is the
   extracted parse's reading, not a forced one. None of
   these affect facts 1–3.

## 5. The deferred-field verdict, against the four-block pattern

| block | front surplus | unlisted len ≥ 4 copy | unlisted first copy (len ≥ 4) |
|---|---|---|---|
| Pro 3 blob1 (W1) | **none** (144/144) | yes | yes — C7 `te\0FSM `, dist forced [10] |
| Pro 3 blob2 (PM W3) | **none** (152/152) | yes — `\0btm_` (5), `%02X` (4) | no |
| Pro 3 blob3 (PM W3) | **14 bits @147–160, high 9 bits = 449** | yes — `case` (4, 449) | yes — `case` is the first copy |
| Pro 2 block @0x542A08 (this job) | **none** (152/152, endbp forced {152}) | yes — `commands\0` (9, nearest 5749) | no — first copy is C1 `c` |

**VERDICT: hypothesis DIES** (surplus absent with an
unlisted len ≥ 4 copy present, numbers above). blob3's
449-field remains a single attestation with no second
carrier in four parsed blocks; two of the three field-free
blocks (blob2, this one) carry unlisted len ≥ 4 copies
whose distances appear nowhere, and blob1 adds a field-free
unlisted *first* copy with a unique forced distance. If a
deferred-field mechanism exists at all, it is
blob3-local, not the general route for unlisted distances.

## 6. Limits

- The block is the token's block, but it is **not** the
  Pro 3 blob3-equivalent span: Pro 2's cluster block
  boundaries are shifted (+48 B here), so this sample
  discriminates the hypothesis (the job's stated purpose)
  but is not a span-for-span Pro 2 counterpart of blob3.
  The blob3-equivalent span's own token in Pro 2 was not
  located in this job; the bytes at CT 0x437B5F..0x437B7D
  belong to the preceding block, whose parse is the
  obvious next sample.
- Parse multiplicity: the op list in §3 is one encoder-true
  parse; §4 separates what is forced across all parses
  from what is not. The verdict rests only on forced facts.
- The 6-byte gap at CT 0x437B9E..0x437BA4 is unassigned.

Token-savers: rtk 8 calls, ctx 0 calls
