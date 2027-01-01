# RESULTS-PK-W2 — CTAB token-section grammar attack (Task PK, worker 2)

Date: 2027-01-01. Worker under PK coordinator. Local analysis only,
nothing flashed, nothing uploaded. Blanket authorization (the
maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all."
W1 constraints folded in (§7): no third bundle exists; PG's
string-cluster (len,dist) tail reading refuted; blob3 token section
CT-pinned at 0x4DB454..0x4DB47B.

## Verdict

**Grammar NOT cracked. No sample passes a mechanical decode.**
Sharpest partial result (§5): in the phase-locked MANB tokens,
literal-run lengths are encoded as unary 1-runs of exactly the run
length (L1→`1`, L3→`111`, L4→`1111`, L48→48 ones, LSB-first bit
order); copy ops occupy the zero-heavy segments between them and do
not fit any standard len/dist code tested. The smallest failing unit
under this partial grammar is the copy op C56@137 / C19@137 pair in
the 13-byte phyb→rkof token (§5.3).

New hard facts this run (all reproducible from the scripts in this
directory):

1. **Exact op lists for all MANB samples** under the window model
   [DGST_prev end → DGST end] (137 plain bytes), copyability =
   position-wise equality at plain distance 137 (§1). The op lists
   are far simpler than PG's §3 framing: mostly one 6-op list.
2. **PG's unary-run law is a boundary artefact.** Read LSB-first per
   byte, every one of the 8 Pro 3 MANB tokens contains a run of
   **exactly 48 ones** (the DGST literal run), in both bundles.
   PG's 43..48 sawtooth (reproduced by W1 MSB-first) comes from
   bounding the run by the neighbouring partial byte, whose phase
   drifts +1 bit per transition (§2).
3. **Same op list ⇒ different tokens** (4 distinct tokens for the
   identical op list C56 L4 C6 L4 C19 L48), and **Pro 2 vs Pro 3
   tokens for the same transition agree in 96/104 bit positions**,
   differing only in the head bits. The token bitstream is therefore
   not a per-block independent code: it carries a phase/state that
   advances +1 bit per MANB transition (§2, §4).
4. **All standard flag-bit + len/dist code families fail** on all
   16 samples, measured, including reversed-byte and reversed-op
   variants (§4). Best prefix match over the full search space:
   7 bits.
5. **Table-region pairs are not the MANB grammar at phase 0**:
   no rotated (len,dist) byte-pair pattern for any MANB copy op
   (56/6/19/59/9 @137) occurs in any MANB token (§3).

## 1. Exact op lists (window model)

Window = plain bytes from end of DGST_{k−1} to end of DGST_k
(137 B: sub54, suffix6, hdr6, tag4, DGST-header19, DGST48).
A byte is a copy byte iff it equals the plain byte 137 earlier
(the MANB period); maximal runs give the op list. This is the
encoder model the CT literal fragments confirm byte-for-byte:
e.g. phyb's suffix `ff 87 93 ad de 66` vs lpda's `ff 87 83…` gives
copy2 + literal4 (`93 ad de 66` is exactly the CT literal fragment);
rkof's suffix vs phyb's gives copy5 + literal1 (`73` is the CT
literal); tag `rkos` vs `rkof` gives copy3 + literal1 (`s`).
Script: `oplists.py`, data: `oplists.json`.

Pro 3 (identical in Pro 2 unless noted):

| transition | op list | CT gap len |
|---|---|---|
| acib→aopf | L15 C3 L36 C3 L3 C7 L3 C19 L48 (pre-MANB structure, excluded) | — |
| aopf→bver | C56 L4 C6 L4 C19 L48 | 21 |
| bver→lpda | C56 L4 C6 L4 C19 L48 | 21 |
| lpda→phyb | C55 L5 C6 L4 C19 L48 | 22 |
| phyb→rkof | C56 L4 C6 L4 C19 L48 | 21 |
| rkof→rkos | C59 L1 C9 L1 C19 L48 | 15 |
| rkos→rtpf | C57 L3 C7 L3 C19 L48 | 19 |
| rtpf→sbd1 | C56 L4 C6 L4 C19 L48 | 21 |
| sbd1→sbd2 | C59 L1 C9 L1 C19 L48 | 15 |

All copies are at distance 137. Token section per transition gap is
13 bytes (104 bits) in Pro 3 (hand-extracted, verified by the
48-run + gap arithmetic; listed in `grammar_search2.py`). Pro 2
tokens for the last 7 transitions were likewise extracted
(`gaps2.py`); Pro 2 token lengths are 13–14 B (lpda/phyb windows
14 B). Pro 2 rtpf→sbd1 has no clean DGST-to-DGST gap (its sbd1 DGST
is itself bit-packed — W1 caveat), so the 16 samples are:
8 Pro 3 + 7 Pro 2 + the Pro 2 acib→aopf token
`fd 81 00 00 01 f0 ff ff ff ff ff 0f f0`.

## 2. Bit-order findings (direction 1)

LSB-first per byte is the productive order:

- Every Pro 3 token has a 1-run of **exactly 48** (= the DGST
  literal length). Run start bit per transition:
  37, 46, 55, 56, 49, 50, 51, 52 (aopf→bver … sbd1→sbd2).
- Consecutive tokens in the locked region (phyb→rkof onward) match
  the previous token shifted by +1 bit at 0.96–0.98 bit agreement
  (`xcorr.py`); all consecutive shifts are ≡ +1 (mod 8):
  +9, +9, +1, −7, +1, +1, +1. Phase advances exactly 1 bit per
  transition; the ±8 variations are op-content bit-length changes.
- Trailing zero padding after the 48-run in the locked tokens:
  7, 6, 5, 4 zeros (rkof→rkos … sbd1→sbd2) — the true bit length
  grows 97, 98, 99, 100 as the phase advances, padded to 104.
- Leading zero count before the first 1-run (locked tokens):
  0, 2, 3, 4, 5 for windows ending at entries rkof(5)…sbd2(9)
  (rkof→rkos token has 2, rkos→rtpf 3, rtpf→sbd1 4, sbd1→sbd2 5):
  = entry_index − 4 in the locked region.
- Pro 2 vs Pro 3, same transition (rkof, rkos, rtpf windows):
  96/104 bit positions identical; differences confined to the
  first ~2 bytes. Consistent with W1's MSB-side measurement
  (prefix Δ = 0 for these three; +16/+24/+16 bits for the first
  three transitions, where the name literal sits on opposite sides
  of the token section in the two bundles; −1 bit for rtpf→sbd1).

MSB-first gives PG's sawtooth (43,42,41,48,47,46,45,44) and no
other structure found. Bit-shift equivalence of whole sections
(PG's failed family) is superseded by the +1-bit phase law above:
sections are not shifts of each other as wholes; the *op bitstream*
is phase-shifted relative to the byte grid.

## 3. Table-region pairs (direction 2) — phase-0 layout

sbd1 block token section (CT stream ~0x7B):
`ff ff 00 00` + pairs (07,6f) (06,6f) (07,7f) (07,7f) (03,7f)
(07,7f) (07,78) (03,78). ls block: `ff ff 00 00` + (07,78)×5
(03,7c)×2 (07,78).

What the pairs cover (checked against the plain FTAB table):
the sbd1 block's deleted bytes are the zero fields / trailing
zeros of the sbd1…apmu table entries (~20 zero bytes in the
immediate span, more if the block span is the ~84–128 B PG
measured). First components ∈ {3,6,7} (sum 47), second components
∈ {0x6f,0x78,0x7c,0x7f} (111–127).

Two readings survive; neither is provable from these samples
(all covered bytes are 0x00, so any zero source fits — PG's
caveat stands):
- (len, dist): copies of 3–7 zeros at dist 111–127. Distances
  land in the table-head zero padding (e.g. dist 111 from plain
  0x94 → plain 0x25, which is 0x00) — geometrically plausible.
- (len, offset-in-window): second byte = source offset 111–127
  in a ≥128 B window; offsets cluster at the window end, which
  is where the table's zero fields sit if the window starts at
  the bundle head. Also plausible.

**Rotation test (the brief's direction-2 method) FAILS**: if the
phase-0 pair were a 16-bit (len,dist) op, the same 16-bit pattern
for MANB's copy ops (56,137), (6,137), (19,137), (59,137), (9,137)
— in either field order, either bit order — should appear at some
bit offset in the MANB tokens. It appears in **none** of the 8
Pro 3 tokens (`patsearch.py`; the only hits are (0,48)/(48,0)/(0,4)
patterns at chance level). Conclusion: either the table pairs are
a different field split of a bit-level op (e.g. [5 zero bits]
[len:3][dist:8] = the same 16 bits re-sliced — byte1 ∈ {03,06,07}
is exactly a 3-bit len with 5 leading zero bits, byte2 a full
8-bit dist 0x6f–0x7f), or table blocks use a distinct sub-format.
The [len:3][dist:8] re-slicing is the most economical: at phase 0
the op is 16 bits `00000 LLL DDDDDDDD`; the 5 leading zero bits
would be the high bits of a wider dist field or a flag+prefix.
Rotating *that* slicing into MANB still does not produce a parse
(§4 search included 3-bit-len + 8/12-bit-dist fixed fields).

## 4. Grammar families tested — all FAIL (direction 1 sweep)

Mechanical test for every candidate: encode the §1 op lists and
require an exact bit match against the token bitstream (head skip
0–8 bits allowed for phase; per-token and concatenated-stream
variants). Search space (`grammar_search.py`,
`grammar_search2.py`, `grammar_search3.py`):

- bit order: LSB-first per byte, MSB-first per byte; byte order
  normal and reversed; op order normal and reversed.
- op form: flag bit (copy=1 or copy=0) + len code + dist code;
  also no-flag alternating form was tested in the concatenated
  search via len/dist-only encodings in the same code set.
- len codes: Elias gamma (MSB and LSB bit order), gamma with
  ones-unary prefix, Elias delta, unary (ones+0, ones with no
  terminator, zeros+1), Rice k=1,2,3 (both remainder orders),
  fixed 6/8 bits (both orders).
- dist codes: same set; dist modes: every copy, first copy only,
  none (implicit 137); field order len-then-dist and dist-then-len;
  len offset 0 / −1.

Result: **zero** exact per-token parses; **zero** concatenated
parses with ≥40-bit prefix match; best partial prefix match over
the whole space = **7 bits** (chance level). Per-sample pass/fail:
**0/16 pass for every family tested.** The families PG ran are
not re-run unchanged; the new families here (gamma/Rice/delta with
flag, both bit orders, reversed variants, phase-skip) are all
negative as well.

What this excludes: any single-flag, prefix-coded (len,dist)
grammar with a * stateless * per-block parse. The phase carry
(§2) already implied statefulness; the search confirms no
stateless variant survives even with a free 0–8-bit head skip.

## 5. Sharpest partial result

### 5.1 Literal runs are unary in ones (LSB-first)

In every phase-locked token (windows ending at rkof, rkos, rtpf,
sbd1, sbd2 — both bundles where extractable), each literal run of
length L ∈ {1,3,4,48} appears as a maximal 1-run of exactly L,
in op order, and these are the only long 1-runs:

| token (P3) | op list | 1-runs in token (LSB RLE, ones only) |
|---|---|---|
| phyb→rkof | C56 L4 C6 L4 C19 **L48** | 3, 6, **4**, **4**, **48** |
| rkof→rkos | C59 L1 C9 L1 C19 **L48** | 2, 7, **1**, **1**, **48** |
| rkos→rtpf | C57 L3 C7 L3 C19 **L48** | 2, 7, **3**, **3**, **48** |
| rtpf→sbd1 | C56 L4 C6 L4 C19 **L48** | 2, 7, **4**, **4**, **48** |
| sbd1→sbd2 | C59 L1 C9 L1 C19 **L48** | 1, 1, 7, **1**, **1**, **48** |

Literal lengths 1, 3, 4 each appear as exact 1-runs the right
number of times in the right order in all 5 tokens; L48 is the
48-run in all 16 samples. (sbd1→sbd2 has two extra (1,1) runs in
its head, interleaved with single 0 bits — the head/phase region.)
The early (unlocked) tokens aopf→bver, bver→lpda, lpda→phyb do
**not** show clean L4 runs — their phase is not yet locked
(cf. W1: their Pro 2/Pro 3 prefixes differ by whole bytes).

### 5.2 Copy ops: what remains unknown

Between/around the literal 1-runs sit zero-heavy segments encoding
the copy ops (all dist 137 in MANB). Segment bit lengths (phyb→rkof
token, LSB): [11 bits: `11100111111`][28 zeros + …] — full RLE in
`runs.py` output. Constraints any copy code must meet:
- C56, C6, C19 (op list A) are encoded in 56 − 8 = 48 bits total
  (104 − 48 L48 − 4 − 4 literal bits), i.e. ~16 bits per copy op
  including the dist-137 field and any flag/separator bits.
- A recurring motif in locked tokens: a 1-run of 7 followed by a
  0-run of 18–22, present once per token in C/D-list tokens
  (C59/C9, C57/C7) and as a 1-run of 6 + 0-run 28 in phyb→rkof.
  This motif is the best candidate for one specific copy op's
  code (likely the C19 or the merged hdr copy), but assigning it
  uniquely needs one more independent sample class.
- Copy-length values 56/59/57/6/7/9/19 do **not** appear as their
  own 1-runs (except 6 and 7, ambiguously) nor as byte fields at
  any rotation (§3). The copy code is not unary-in-ones for len.

### 5.3 Smallest failing unit under the partial grammar

The 13-byte phyb→rkof token
`e7 07 00 00 80 07 1e ff ff ff ff ff ff`, op list
C56@137 L4 C6@137 L4 C19@137 L48:
literal ops decode exactly as unary ones (4, 4, 48 at the right
positions); the 48 non-literal bits that must encode
C56@137, C6@137, C19@137 in order are (LSB-first):
`11100111111` + `0000000000000000000000000000` (28 zeros) +
`1111` is literal… — precisely: removing the three literal
1-runs leaves the bit sequence
`11100111 111` `0000000000000000000000000000000` … (full RLE:
(1,3)(0,2)(1,6)(0,28)(1,4)(0,6)(1,4)(0,3)(1,48); the copy bits are
the (1,3)(0,2)(1,6)(0,28) head, the (0,6) and (0,3) zero runs, and
the non-literal ones inside them). No code in the §4 space
produces these bits for (56,137),(6,137),(19,137).

## 6. Header block (direction 3)

Header token sections (23 B, CT stream offset 9):
Pro 3 `ff ff 10 00 fa 36 36 ff 01 3f 07 ff 07 7e 07 7e 07 7f 07 7f 20`,
Pro 2 identical except `fa 37 37 ff`. The differing field is a
**full byte, twice, at byte-aligned positions inside the token
section**, value 0x36 (Pro 3) vs 0x37 (Pro 2) — a quantity
differing by exactly 1, stored (at this phase) as a raw 8-bit
value, twice. Under the §5.1 partial grammar this is consistent
with an 8-bit field at phase 0; it is **not** a unary/gamma field
(a ±1 change in a gamma field would change bit length and shift
the section tail; the tail `ff 01 3f 07 ff…` is byte-identical).

What the quantity is **not** (checked): FTAB entry count
(37 Pro 3 / 46 Pro 2, seen in CT as `rkosftab` count bytes 0x25 /
0x2e), CTAB outer-header field 2 (0x3558 / 0x352B, Δ=0x2D), bud
FTAB size words at plain 0x10–0x15 (0x00804a00/0x0d87 vs
0x00771e90/0x0d7f). What it could be: a count of 54 (Pro 3) /
55 (Pro 2) of something in the case bundles' head span (blocks?
deleted zero runs? table entries incl. pseudo-entries?) — the
case plain head is not independently available, so the field's
referent stays unidentified. Constraint for any future grammar:
it must contain an 8-bit (at phase 0) field whose value is this
count, appearing twice in the header block. Note the header
token's tail contains the table-style pairs (07,7e)(07,7e)
(07,7f)(07,7f) — the header block and table blocks share the
pair structure, reinforcing §3's re-sliced reading
[00000][len:3][dist:8] at phase 0.

## 7. W1 constraints folded in + blob3 (direction 4)

- No third bundle: accepted; all results above use only the two
  phases on disk. The grammar must (and in §5 partially does)
  work across both: the unary-literal law and the 48-run hold in
  both bundles' locked tokens.
- PG's cluster tail (len,dist) reading: refuted by W1; not used.
  My own test of the weaker (len, X) reading — tail pairs as
  (18,933) (12,956) (20,107) (34,10) with the four lengths as
  copy lengths in tail order (or reversed), span start
  0x24F4EC, total copy 84, literal section exactly the 71 B at
  CT 0x4DB47B — gives **no valid parse** (`blob3d.py`): at that
  span, no interleaving of those four copies (each required to
  have a real source in prior plain) reproduces the literal
  section. So the tail lengths are not the block's copy lengths
  in order either. A relaxed search (`blob3e.py`: span start
  anywhere in [E−271, E−131], the four lengths required in order
  plus arbitrary extra copies ≥3 B with valid sources) did not
  finish within its 600 s cap and found no parse before timing
  out — inconclusive, not a refutation; the search space needs
  the copy-segment boundaries from a cracked front grammar to
  become tractable.
- blob3 remains a fully CT-bounded test case (token section
  39 B = 21 B front + 18 B tail at CT 0x4DB454..0x4DB47B,
  literal section 71 B at 0x4DB47B..0x4DB4C2, plain span end
  0x24F587 under W1's assumption). Its front
  `ff ef 2d be 0f ff 0f 83 fb c3 ff ff 7f 82 02 40 0f fe 07 c1 01`
  is higher-entropy than any MANB token ( varied distances), and
  does not yield to the §5.1 law in any obvious segmentation:
  its LSB 1-runs are 8,1,1,2,1,4,2,1,1,6,2,1,1,1,1,1,1,1,1,1,2,1
  (no 48-run — the block has no long literal run; its literal
  section is 71 B of short string fragments, consistent with
  many short unary runs, but the copy segments between them are
  not yet separable).

## 8. Per-sample verification table (mechanical decode test)

Decoder standard: token section + literal section + prior plain
→ plain block byte-for-byte. **All 16 MANB samples FAIL** under
every grammar in §4 and under the §5 partial grammar (which
decodes literal runs only, copy ops unresolved):

aopf→bver P2 FAIL, aopf→bver P3 FAIL, bver→lpda P2 FAIL,
bver→lpda P3 FAIL, lpda→phyb P2 FAIL, lpda→phyb P3 FAIL,
phyb→rkof P2 FAIL, phyb→rkof P3 FAIL, rkof→rkos P2 FAIL,
rkof→rkos P3 FAIL, rkos→rtpf P2 FAIL, rkos→rtpf P3 FAIL,
rtpf→sbd1 P3 FAIL (P2 gap not cleanly bounded — W1 caveat),
sbd1→sbd2 P3 FAIL (P2 gap not DGST-bounded — W1 caveat),
acib→aopf P2 FAIL (op list is pre-MANB structure, §1).
blob3: FAIL (no parse, §7). Table blocks: FAIL (two surviving
readings, §3, not separable on zero-only samples).
Header block: partial — the ±1 byte field located (§6), block
not decoded.

## 9. What would crack it (ranked)

1. A sample class where a copy's **distance varies while length
   is held fixed** (or vice versa) inside a phase-locked region:
   the rkof string cluster is this in principle, but its block
   plain boundaries need one more anchor (W1 §3.2). The MANB
   region can never provide it — all its dists are 137.
2. Decode the copy segments by **length alone**: locked MANB
   tokens give 5 samples whose copy segments differ only in
   (56|59|57, 6|9|7, 19) with dist fixed — a 3-point variation
   set. The segment boundaries are known exactly if §5.1's
   unary-literal law is assumed; the remaining unknown is a
   code for (len, 137) over ~48 bits for 3 ops. A code with
   ~16 bits/op and the observed zero-heavy shape (long 0-runs
   of 18–28) suggests a **dist field coded in a unary/Rice
   quotient of a large value** (e.g. dist in units of 8:
   137 = 17×8+1; a 0-run of 17–28 is the right magnitude for a
   unary quotient of dist/8 or len/2) — the §4 search covered
   Rice on len and on dist separately but **not** quotient-unary
   on (dist≫3) combined with a separate short len code; that is
   the first family to try next.
3. Gen 3 / another build's CTAB does not exist on disk (W1);
   an external sample (another Pro 2/Pro 3 build's UARP) would
   give the third phase PG wanted.

## Files in this directory

- `RESULTS-PK-W2.md` — this report.
- `oplists.py` / `oplists.json` — §1 op lists, both bundles.
- `extract.py`, `gaps.py`, `gaps2.py`, `anchors.py`,
  `parse_entries.py` — MANB extraction and entry parse.
- `tokens.py`, `tokens2.py`, `align.py`, `runs.py`, `xcorr.py` —
  bit-order, run-length and phase analysis (§2, §5).
- `grammar_search.py`, `grammar_search2.py`, `grammar_search3.py`
  — the §4 family sweep (all negative).
- `patsearch.py` — §3 rotation test (negative).
- `table_header.py` — §3/§6 source bytes.
- `blob3.py`, `blob3b.py`, `blob3c.py`, `blob3d.py`, `blob3e.py`
  — blob3 boundary, alignment and parse tests (§7).

Skipped: no ctab-tool integration (per brief — coordinator
integrates); no new grammar code beyond the search/parse
prototypes above, since no grammar passed verification.

Token-savers: rtk 3 calls, ctx 0 calls
