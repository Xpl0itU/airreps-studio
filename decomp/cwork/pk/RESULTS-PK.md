# RESULTS-PK — CTAB/sbd packing decoder, continuation (Task PK)

Date: 2027-01-01. Coordinator report; workers W1 (evidence), W2 (grammar
sweep), W3 (controlled comparison). Branch `pk-decoder`, worktree `pk-wt`.
Shard reports preserved verbatim in `decomp/cwork/pk/shards/`
(RESULTS-PK-W1/W2/W3.md + manb_phase.json, plain_blocks.json, segments.json);
prototype code in ~/workspace/airreps/pk-scratch/w2/ and w3/.
Material: local only, nothing uploaded, nothing flashed, no package built,
no ledger standings changed.

## Verdict

**General token grammar NOT cracked; the MANB sub-grammar is substantially
decoded, and the blocker is sharper than PG's by an order of magnitude.**
Success ladder, claimed exactly as reached:

- (a) **REACHED, in structural form.** PG's minimized failing unit — the
  13-byte MANB token section `e7 07 00 00 80 07 1e ff ff ff ff ff ff`
  (phyb→rkof) — is reproduced byte-for-byte by the partial grammar in §2,
  as are 7 of the 16 MANB samples. Bound, stated plainly: the decode reads
  only (litA, C2, litB) from the token bits; C1, C3, L48 and all distances
  enter as structural constants of the MANB window, so this grammar does
  NOT transfer to table or string-cluster blocks and is not yet a decoder
  for the bundle.
- (b) **NOT reached.** Full CTAB unpack is still blocked — on one named
  question (§4), no longer on the whole grammar.
- (c) **Blocked** on (b): sbd payload stays packed; no threshold values
  (SPEC-sbd-thresholds.md state unchanged — none found, none invented).
- (d) **UNKNOWN, unchanged.** No B2P numeric ids in any newly readable
  span; none invented.
- (e) **No new readable spans** beyond the MANB region, so PG's CLHE
  NO MATCH stands unmodified (literal regions; token-covered spans of
  table/string blocks still cannot be excluded pre-unpack).

## 1. The deciding evidence does not exist (W1)

PG's named evidence (1) — a third bundle at a different bit phase — is
**definitively absent from everything the programme holds**. The Gen 3
6F21 asset (extracted tree and original zip) contains exactly one binary
>20 KB: the plain FTAB (4,378,624 B, sha256 28623a6e…22859, identical in
zip and extraction). There is no `firmware.uarp` (the container carrying
Pro 2/Pro 3's CTAB); its 43-entry table parses cleanly, its own IM4M
DGSTs verify 7/7 against its own segments, `CTAB`/`UARP` FourCC counts
are 0, and BuildManifest lists no case/CTAB payload. The carve's
`case.bin` is a plain FTAB segment (off 0x287220, len 386,017,
byte-identical), not a packed bundle. Gen 3 has no rkof/rtpf at all.
All grammar results below are therefore two-phase results (Pro 2 + Pro 3),
which is precisely what makes the §2 invariants strong: they hold in
both bundles.

PG's evidence (2) partially landed: the rkof string-cluster blob
boundaries are pinned CT-side — blob1 CT 0x4DB382..0x4DB395, blob2
0x4DB3EA..0x4DB40B, blob3 0x4DB454..0x4DB47B (39 B, plain-verified
literals on both sides). Plain-side start stays unpinned (it needs the
token section's total copy bytes). And PG's tentative u16-tail
(len,dist) reading is **refuted with numbers**: implied span start lands
mid-string, zero of blob3's four pairs is self-consistent anywhere in
the implied span, longest self-matches at the claimed distances are
4/6/8/11 B vs claimed 18/12/20/34; blob2 fails identically. The u16
tails are not (len,dist) pairs in either field order.

## 2. The MANB sub-grammar (W2 + W3)

### 2.1 PG's sawtooth was an artefact; the stream is phase-carrying

Read LSB-first per byte, every Pro 3 MANB token carries a 1-run of
**exactly 48** (the L48 DGST literal run). PG's 43,42,41,48,47,46,45,44
sawtooth is what a fixed 48-run looks like when measured from a drifting
byte boundary. Phase advances **exactly +1 bit per transition**
(consecutive-token shifts +9,+9,+1,−7,+1,+1,+1, all ≡ +1 mod 8;
locked-region agreement 0.96–0.98). Identical op lists yield different
tokens in the two bundles (96/104 head bits agree; differences are
head-only): **the code is stateful/phase-carrying across blocks, not
per-block stateless** — every per-block grammar family is excluded by
this alone. W1's bit-exact prefix differences (Pro3−Pro2: +16, +24, +16,
0, 0, 0, −1 bits; phyb→rkof core starts at bit 13 in both, 155-bit core)
are consistent with W2's independent measurement.

### 2.2 Exact op lists

All 16 samples (window DGST_prev end → DGST end, 137 B; copyability =
position-wise equality at distance 137, confirmed byte-for-byte against
CT literal fragments) collapse to four forms, all copies @137:

`C56 L4 C6 L4 C19 L48` (×4) · `C55 L5 C6 L4 C19 L48` ·
`C59 L1 C9 L1 C19 L48` (×2) · `C57 L3 C7 L3 C19 L48`

### 2.3 Canonical token segmentation (W3)

Phase-locked tokens parse as
`[lead 0^a][head 11 bits][region][1^48][pad 0^t]` where the region is
`0^Z 1^litA 0^c2 1^litB 0^3` and is **exactly 36 bits in every clean
token**; the pre-48 length per transition is bundle-invariant. The
11-bit head carries exactly 9 ones / 2 zeros; the zero positions are
bundle-invariant per transition but are not a function of any op.

- **Literal runs are unary in ones**: L → that many 1-bits (L1, L3 ×2,
  L4 ×2, L48 all confirmed in op order).
- **C2's length is zeros-unary**: its segment is exactly `0^len`
  (6→6, 9→9, 7→7) in 7 of 8 locked tokens.
- **C3's segment is the constant `0^3`** in the same 7 (its length, 19,
  never varies, so it is untestable as a code — recorded as constant,
  not as a decoded field).
- **C1's length is not in its segment at all.** The head is bit-identical
  (`11001111111`) for C1 = 59, 57, 56; the only variation is Z, and Z is
  slack: **Z = 33 − litA − C2 − litB**, holding the region at 36 bits.
  C1 is recoverable only from the MANB structural budget
  **C1 = 70 − litA − C2 − litB**. Every (len,dist) field reading of the
  C1 segment is killed by named counterexample pairs (C1=56 gives Z=19
  in rtpf P3 vs Z=28 raw in phyb P3; P2/P3 rkof give Z=20 vs 22 at
  C1=59). The 137 distance pattern `10001001` appears in no segment in
  any tested form.

### 2.4 What this means

In the MANB region the token does not encode the first copy at all: the
encoder spends a fixed 36-bit region per entry, writes the two literal
run lengths and the second copy's length as unary runs, and lets the
first copy's length fall out of the entry's fixed structural budget
(137 B window, 48 B DGST literal, 19 B DGST header, the subentry
geometry). That is consistent with everything PG observed — the
identical cores, the bundle-invariant pre-48 lengths — and it predicts
that table/string blocks, whose windows have no fixed budget, must
encode copy lengths explicitly by a mechanism the MANB samples cannot
show. **The remaining unknown is exactly that mechanism.**

## 3. Grammar space eliminated (cumulative, PG + PK)

PG: byte-pair (dist,len)/(len,dist), u16LE pairs, LEB128 varints,
nibble quads, flag-bit LZSS with fixed fields, whole-section bit-shift
equivalence. PK W2, by exhaustive encode-and-compare (0 exact parses,
best prefix match 7 bits = chance): flag-bit + {gamma MSB/LSB,
gamma-inv, delta, unary variants, Rice 1–3, fixed 6/8} × distance
{always/first/none, both field orders} × {LSB, MSB} × {normal/reversed
bytes, normal/reversed ops} × head-skip 0–8. PK W3, on the extracted
segments: quotient-unary on (dist≫3) + short length code; k-bit
plain/Gray length fields at every offset (0 hits); unary-prefix field
boundaries — all fail with named counterexamples. Direction 2 is also
closed: the byte-aligned table pairs (07,6f)… are **not** the MANB
grammar at phase 0 (no rotated (len,dist) byte pattern for any MANB
copy op occurs in any MANB token); their most economical re-slicing is
a 16-bit op `00000`[len:3][dist:8] at phase 0, with (len,dist) vs
(len,window-offset) still inseparable on zero-only samples.

Side result (W2): the header block's ±1 field (`fa 36 36 ff` vs
`fa 37 37 ff`) is a **raw byte-aligned 8-bit value, twice** — an
unidentified count of 54 (Pro 3) / 55 (Pro 2); entry count, CTAB
field 2, and bud size words are all excluded as referents.

## 4. The sharper minimized blocker

**Unknown: how a copy length is encoded in a block whose window has no
fixed structural budget** — i.e. in the table and string-cluster blocks.
The MANB region, the only region with two independent phases and
byte-known plain text, provably does not encode its first copy length
in-band (§2.3), so it cannot teach the mechanism; the string-cluster
blocks, which must use it, have pinned token sections (§1) but unpinned
plain-side starts, and their plain text is not periodic, so their op
lists cannot be derived by the position-wise-equality method that
cracked the MANB op lists.

Smallest failing unit: **one copy-op segment** — Pro 3 sbd1→sbd2's C9
segment. Expected `0^9` under §2.3; actual `0^1`, with the litB 1-bit
displaced exactly 8 positions early and all zero totals conserved
(1+11 = 9+3). Under W3's control rule this convicts the per-token
lead-zero phase model for that terminal token — an 8-bit phase slip at
the MANB region's end. Corroboration that the slip is a recurring
phenomenon, not a one-off: the C3 segment reads `0^11` (= 0^3 + 8 zeros)
in the lpda and bver tokens too. A phase model that carries an 8-bit
slip at region boundaries is the first thing a successor should test;
it may also explain why the terminal MANB token never locked.

Deciding evidence that would break the remaining unknown, in order:
(1) one string-cluster block whose plain-side start is pinned by a
non-periodic anchor — e.g. a block boundary falling inside a long
unique string, derivable if the §2.3 budget behaviour generalises to a
measurable per-block token-length invariant; (2) a table-region block
whose deleted span contains non-zero, non-periodic bytes (the current
table samples delete only zeros, so (len,dist) vs (len,offset) is
inseparable there); (3) a second case bundle from a different model
generation (a Pro 1 / Gen 2-era UARP, or a newer Pro 3 build) whose
table region deletes distinctive content. None of these is in current
holdings; (1) and (2) are analysis-only and may fall to a denser anchor
search over the existing bundles.

## 5. Tool state

`decomp/tools/ctab-tool/` is unchanged on this branch: the grammar
implemented in W3's prototype (`pk_w3.py`) decodes MANB entries only by
consuming structural constants, and landing it as a bundle decoder
would overclaim. The tool's `verify` (10/10 DGST MATCH) remains the
harness any future decoder must pass in full: every unpacked segment
hash-matched against its IM4M DGST, a non-verifying segment being a
decoder bug, never a data claim. When the §4 unknown falls, the
implementation path is the one PG laid down: extend ctab-tool
(Rust, std-only, no unsafe), self-verify, then (c)/(d)/(e) follow
mechanically.

## 6. What would have been wrong to claim

- That the decoder is "almost done": the decoded region is the one
  region whose encoder barely encodes anything. The general mechanism
  is untouched.
- That C1's absence from its segment is certain beyond the op-list
  parse: it rests on W2's op lists being the encoder's parse. Any
  alternative (len,dist) decomposition of the 137-periodic region must
  still explain why the token's readable content is exactly
  (litA, C2, litB) — but the caveat stands and is recorded.
- That the Gen 3 asset "wasn't checked properly": §1 is a definitive
  negative, proven from the zip itself.

Token-savers: rtk 7 calls, ctx 0 calls (coordinator; workers reported
rtk 4 + 3 + 3, ctx 0 — bulk evidence stayed in the shard reports and
data files, verdict evidence read in full directly)
