# RESULTS-PK-W3 — copy-length field isolation by controlled comparison (Task PK, worker 3)

Date: 2027-01-01. Worker under PK coordinator. Local analysis only,
nothing flashed, nothing uploaded. Blanket authorization (the
maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all."
Inputs: W2 report + `oplists.json` (tokens, op lists), W1
`manb_phase.json` / `plain_blocks.json`, PG PF1. W2's refuted grid
not re-run.

## Verdict

**General grammar NOT cracked. The copy-length field is isolated —
and for the first copy op it is not in its segment at all.**

New hard facts (all reproducible from `pk_w3.py` in this directory):

1. **Canonical segmentation of locked tokens** (§1): every
   phase-locked token parses as
   `[lead 0^a][head 11 bits][region][1^48][pad 0^t]`, region =
   `0^Z 1^litA 0^c2 1^litB 0^3`. Region length is exactly **36 bits**
   in the four clean P3 tokens (rkof→rkos … sbd1→sbd2) and both
   clean P2 tokens; pre-48 length per transition is bundle-invariant
   (49, 50, 51, 52 for rkof…sbd1; 56 for phyb).
2. **Second copy op: length IS a zeros-unary run.** Segment of C2 =
   exactly `0^len` (6→6 zeros, 9→9, 7→7) in 7 of 8 locked tokens
   (brief candidate (b): PASS for C2). Third copy op (control):
   segment = `0^3`, constant, in the same 7 tokens — consistent,
   carries no length variation to test (len is always 19).
3. **First copy op: length is NOT encoded in its segment.** The C1
   segment (head + `0^Z`) is not a function of (len, dist, position):
   C1=56 gives Z=19 (rtpf→sbd1 P3) and Z=28 raw (phyb→rkof P3);
   identical op lists (rkof→rkos vs sbd1→sbd2, both
   C59 L1 C9 L1 C19 L48) give different head bits and a displaced
   bit (§2). Instead Z is **slack**: Z = 33 − litA − C2 − litB in
   every clean token, i.e. the region is a fixed 36-bit field and
   C1's length is recovered only from the MANB structural budget
   C1 = 70 − litA − C2 − litB (the first 70 plain bytes of every
   window are sub54+suffix6+hdr6+tag4). No candidate in the brief's
   list (a)–(d) survives on the C1 segment (§3).
4. **Mechanical decode, partial grammar: 7 of 16 MANB samples
   byte-exact** (phyb→rkof, rkof→rkos, rkos→rtpf, rtpf→sbd1 in P3
   minus sbd1→sbd2; phyb→rkof, rkof→rkos, rkos→rtpf in P2), using
   only token-read values (litA, C2, litB) plus MANB structural
   constants (group budget 70, C3=19, L48, dist=137). The other 9
   fail for named reasons (§4). This decoder is MANB-structural,
   NOT a general CTAB decoder: it reads no distance and no C1/C3
   length from bits, so it does not transfer to table/string blocks.
5. **Smallest failing unit is now a single copy-op segment** (§5):
   the C9 segment of P3 sbd1→sbd2 — expected `0^9`, actual `0^1`
   with the following literal 1-bit displaced exactly 8 bit
   positions early; all run totals conserved. One bit position is
   the whole defect.

## 1. Segment table (deliverable 1)

Extraction rule (from W2's unary-literal law, LSB-first): lead =
leading 0-run; head = next 11 bits; region = bits between head and
the 48-run; pad = trailing 0-run. Full machine-readable table:
`segments.json` (all 15 extractable tokens, both bundles).

Locked tokens:

| token | ops (C1,lA,C2,lB,C3) | lead | head (zeros@) | Z | litA | C2 seg | litB | C3 seg | pad |
|---|---|---|---|---|---|---|---|---|---|
| P3 phyb→rkof | 56,4,6,4,19 | 0 | 11100111111 (3,4) | 28* | 4 | 0^6 | 4 | 0^3 | 0 |
| P3 rkof→rkos | 59,1,9,1,19 | 2 | 11001111111 (2,3) | 22 | 1 | 0^9 | 1 | 0^3 | 7 |
| P3 rkos→rtpf | 57,3,7,3,19 | 3 | 11001111111 (2,3) | 20 | 3 | 0^7 | 3 | 0^3 | 6 |
| P3 rtpf→sbd1 | 56,4,6,4,19 | 4 | 11001111111 (2,3) | 19 | 4 | 0^6 | 4 | 0^3 | 5 |
| P3 sbd1→sbd2 | 59,1,9,1,19 | 5 | 10101111111 (1,3) | 22 | 1 | **0^1** | 1 | **0^11** | 4 |
| P2 phyb→rkof | 56,4,6,4,19 | 2 | 11100111111 (3,4) | 26* | 4 | 0^6 | 4 | 0^3 | 0 |
| P2 rkof→rkos | 59,1,9,1,19 | 4 | 11001111111 (2,3) | 20 | 1 | 0^9 | 1 | 0^3 | 7 |
| P2 rkos→rtpf | 57,3,7,3,19 | 5 | 11001111111 (2,3) | 18 | 3 | 0^7 | 3 | 0^3 | 6 |

*phyb region is 45 bits (P3) / 43 bits (P2), not 36: Z carries
9 (P3) / 7 (P2) extra zeros; lead+region total is what is
bundle-invariant there. Head field in all 8 tokens: 11 bits,
exactly 9 ones and 2 zeros; zero positions per transition are
bundle-invariant (phyb (3,4); rkof/rkos/rtpf (2,3); sbd1 (1,3)) and
are NOT a function of C1 (see §3a2/d). lead+pad = 9 in P3
rkof…sbd1 (2+7, 3+6, 4+5, 5+4); = 11 in P2 rkof/rkos.

Early (unlocked) tokens, same extraction: P3 lpda→phyb parses with
litA run 2 (true 5), C2 seg 0^6 ✓, litB 4 ✓, C3 seg 0^11 ✗;
P2 lpda→phyb and P2 bver→lpda parse with litA/litB/C2 all correct
and C3 seg 0^11 ✗ (exactly +8 zeros); P3 aopf→bver / bver→lpda and
P2 acib→aopf have non-zero bits after the 48-run (48-run is not
terminal — stream rotation larger); P2 aopf→bver region has only
3 runs. C3 seg ∈ {0^3, 0^11} across all tokens — the +8 form
recurs (lpda P3, bver P2, lpda P2, sbd1 P3).

## 2. Controlled diffs (deliverable 2)

**First copy op, four forms** (len 55/56/57/59, dist 137, pos 1 —
55-form is lpda, unlocked, excluded from the clean diff): among
clean tokens the head field is bit-identical (`11001111111`) for
lens 59/57/56 (rkof/rkos/rtpf P3); the ONLY varying part of the C1
segment is the length of the 0-run Z: 22/20/19. But Z also equals
C2+13 in these three (C1−C2 = 50 in all MANB forms except lpda's
49, so C1 and C2 are collinear here), and Z is exactly the slack
that keeps the region at 36 bits: Z = 33 − litA − C2 − litB.
Decisive counterexamples against Z (or lead+Z) encoding C1:
phyb→rkof P3 (C1=56, Z=28 raw / region 45) vs rtpf→sbd1 P3
(C1=56, Z=19); P2 vs P3 rkof→rkos (C1=59, Z=20 vs 22, lead+Z=24
both). **Conclusion: the length field's footprint for C1 is zero
bits — its length is not in the token.** (Caveat: this rests on
W2's op lists being the encoder's parse; a different (len,dist)
decomposition of the 137-periodic region is not excluded, but any
such decomposition must still explain why the readable token
content is exactly (litA, C2, litB).)

**Second copy op** (lens 6/9/7, dist 137, pos 2): segment = pure
0-run, length varies exactly with len (6/9/7 → 6/9/7 zeros) in
7/8 locked tokens. The length field is the run itself
(zeros-unary, no terminator bit inside the segment; bounded by
the literal 1-runs on both sides).

**Control, third copy op** (C19@137, pos 3, every form): segment
= `0^3` in 7/8 locked tokens — identical (len,dist,position) ⇒
identical segment ✓. **Exception is the finding for sbd1→sbd2
(P3):** segment reads `0^11` and the preceding C9 segment reads
`0^1` — total zeros after litA conserved (1+11 = 9+3 = 12), but
the litB 1-bit sits 8 positions early, and the head zeros sit at
(1,3) instead of (2,3). Under the brief's rule: the per-token
lead-zero phase model is therefore WRONG for this token (or the
token is special: it is the terminal MANB block, target sbd2 is
the empty segment). Either way the defect is one displaced bit in
the region plus one displaced zero in the head, with every length
total conserved — a phase/state effect of exactly 8 bits in the
region, not a different op encoding.

## 3. Candidate tests on the extracted segments (deliverable 3)

Run by `pk_w3.py` on all 8 locked C1 segments (head+Z bitstrings)
and the C2/C3 segments; per-candidate verdicts:

- **(a) Quotient-unary on (dist≫3)=17 + separate short length
  code: FAIL.** Remainder Z−17 takes values {2,9} for len 56 and
  {5,3} for len 59 (P2 phyb / P2 rkof counterexamples); remainder
  (lead+Z)−17 takes {2,6,11} for len 56. Reversed order (head =
  length code, Z = quotient): head for len 56 is both
  `11100111111` and `11001111111`. No remainder is a function of
  length, so no short code on the remainder can decode C1.
- **(b) Zeros-unary / zeros-run bounded by ones: PASS for C2**
  (segment = `0^len`, 7/8 tokens, sbd1 the named exception);
  **FAIL for C1** (Z−len ∈ {−39,−37,−34,−30}, lead+Z−len takes
  8 distinct values); **FAIL for C3** as a length code (0^3 for
  len 19; constant — could be a fixed code for 19, untestable on
  MANB samples where C3 never varies).
- **(c) (len − offset) in k plain or Gray bits, k=3..8, every bit
  offset in the C1 segment, both orders: FAIL** — 0 hits over the
  full grid (8 segments × offsets × k × order × code). Distance
  pattern check: 137 = `10001001` (and its reverse) occurs at no
  offset in any C1 segment — the distance field is not a plain
  bit pattern in the segment; on MANB evidence dist is implicit
  (= block period 137), consistent with W2 §3's rotation failure.
- **(d) Two fields, boundary set by unary prefix: FAIL.** Head =
  `1^x 0^2 1^(9−x)` with x ∈ {3,2,2,2,1} over the locked tokens;
  x is not a function of C1 (56 → x=3 in phyb, x=2 in rtpf;
  59 → x=2 in rkof, x=1 in sbd1). The head's zero positions track
  the transition, not the op — they are part of the phase/state
  the brief's step 2 control was designed to expose.

Assembled-grammar test (brief's acceptance rule): the partial
grammar of §4 decodes 7/16 samples byte-for-byte; no candidate
above extends it to C1/C3 lengths or distances, so **no candidate
counts as a grammar crack**.

## 4. Mechanical decode under the partial grammar

Decoder (`pk_w3.py`, `decode()`): skip lead zeros; skip head
11 bits (uninterpreted); if region is 45 bits starting `0^9`,
strip those 9 zeros (phyb variant); parse region
`0^Z 1^litA 0^C2 1^litB 0^3`; emit ops
C(70−litA−C2−litB) L(litA) C(C2) L(litB) C(19) L(48), all copies
at dist 137; literal bytes from the gap's literal section plus
the DGST (literal in CT after the gap, PG §1.2). Reconstructed
137-byte windows compared byte-for-byte against the plain FTABs:

- **BYTE-EXACT PASS (7):** P3 phyb→rkof, rkof→rkos, rkos→rtpf,
  rtpf→sbd1; P2 phyb→rkof, rkof→rkos, rkos→rtpf.
- **FAIL (9):** P3 sbd1→sbd2 (C3 seg 0^11, §2 control exception);
  P3 lpda→phyb, P2 bver→lpda, P2 lpda→phyb (C3 seg 0^11; P3 lpda
  also litA run 2≠5); P3 aopf→bver, P3 bver→lpda, P2 acib→aopf
  (non-zero bits after the 48-run — larger stream rotation);
  P2 aopf→bver (region has 3 runs only); P3 acib→aopf, P2
  rtpf→sbd1, P2 sbd1→sbd2 (no clean token section extractable —
  W1 caveats). Table sections (sbd1/ls blocks, PG §2.4): not
  decodable by this grammar — it has no distance field and no
  C1-length field, and the table blocks' `[00000][len:3][dist:8]`
  phase-0 reading (W2 §3) remains a separate, unmerged hypothesis.

Precise statement of what is and is not decoded: the token bits
determine (litA, C2, litB) exactly in the passing samples. C1's
length, C3's length, L48, and every distance come from MANB
structure, not from bits. That is why this is a partial grammar
for one block family, not the CTAB grammar — and it sharpens
W2's blocker: in the general grammar, the first copy op of a
block and the block-final copy op must get their lengths from
somewhere other than a per-op segment of the form searched so
far (a block-level field — the uninterpreted 11-bit head is the
only unassigned per-block field found, and §3 shows it does not
encode C1's length on these samples).

## 5. Smallest failing unit

Single copy-op segment: **the C9 segment of the P3 sbd1→sbd2
token** (`a0 fe 00 00 40 01 f0 ff ff ff ff ff 0f`), region bits
25–35. Under the partial grammar it must be `0^9` followed by
`1` (litB) and `0^3` (C3 seg); actual bits are `0^1 1 0^11` —
one 1-bit displaced exactly 8 positions toward the block start,
zero total conserved. Smaller than W2's token-level unit by the
whole token: one bit position in one segment is the smallest
known violation of the best partial grammar.

## 6. What would crack it (ranked, updated)

1. Same as W2 #1 — a phase-locked sample where a copy's distance
   varies at fixed length (rkof cluster, needs its plain-side
   anchor): the MANB region provably contains no distance field
   in the copy segments, so the distance encoding — if any —
   must be visible only where distance varies.
2. A non-terminal sbd-class block (or a third bundle) to decide
   whether sbd1→sbd2's displaced bit is terminal-block flush
   behaviour or a phase-model error: if flush, the +8-zero C3
   segments in lpda/bver tokens are the same phenomenon at other
   phases and the head field's zero positions are its readout.
3. The 11-bit head field (9 ones, 2 zeros, transition-dependent
   zero positions, bundle-invariant) is the only unassigned
   per-block field: identifying what it counts (cf. PG's header
   block 0x36/0x37 count field) is now the shortest path to the
   block-level part of the grammar.

## Files in this directory

- `RESULTS-PK-W3.md` — this report.
- `pk_w3.py` — segment extraction, controlled diffs, candidate
  tests (a)–(d), mechanical decoder + byte verification.
- `segments.json` — segment table for all 15 extractable tokens
  + per-sample decode results (machine-readable deliverable).
- `pk_w3_output.txt` — full run output of `pk_w3.py`.
- `explore1.py`, `explore2.py` — rotation/RLE exploration that
  produced the canonical segmentation.

Skipped: no ctab-tool integration (per brief — coordinator
integrates); no re-run of W2's refuted grid; table-section decode
not attempted under this grammar (no distance field exists in it
to attempt with).

Token-savers: rtk 3 calls, ctx 0 calls
