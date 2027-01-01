# RESULTS-PL — CTAB packing grammar: phase-slip verdict, both deciding evidences, copy-length grammar

Date: 2027-01-01. Coordinator + 3 workers (W1 phase-slip, W2 evidence (a),
W3 evidence (b)); coordinator probes in `shards/probe*.py`. Branch
`pl-decoder`, worktree `~/workspace/airreps/pl-wt`, scratch
`~/workspace/airreps/pl-scratch/`. Local analysis only; Apple material
never left the box; nothing flashed, no package built, no ledger
standings changed, no other branches touched. Blanket authorization
(the maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all."

Shard reports: `shards/RESULTS-PL-W1.md` (step 1),
`shards/RESULTS-PL-W2.md` (step 2a), `shards/RESULTS-PL-W3.md`
(step 2b). Inherited ground truth: PK RESULTS-PK.md (branch
`pk-decoder`), PG RESULTS-PG-PF1.md.

## 0. Headline

PK's sharpened unknown — how a copy length is encoded in blocks with
no fixed structural budget — is **answered**: copy lengths are unary
in the token bit-front (`0^len` for copies, `1^len` for literal runs),
the same law as MANB's C2, in string blocks and in table blocks.
Distances are **not** in the front. String blocks carry them in a
flat u16LE tail in op order (subset rule below). The phase-slip
hypothesis survives only in a corrected form (the φ-law, §1). The
full unpack (ladder c) is **not** reached: table-block distances are
still unlocated, and two named residuals remain in the string class.
ctab-tool is deliberately unchanged.

Success ladder, claimed exactly as reached:

- (a) **REACHED.** The C9 segment decodes under the φ-law (§1), which
  holds on every sampled MANB segment in both bundles.
- (b) **NOT REACHED** as stated (no block class yet decodes
  byte-for-byte end-to-end from its token section alone). Reached in
  part: the string-cluster grammar is identified in full except two
  named residuals (§3.3); the table class's length law is confirmed
  at every securely aligned op (§3.2) but its distance encoding is
  unlocated (§4).
- (c) **NOT REACHED.** No ctab-tool decoder added.
- (d) **NOT REACHED** beyond standing results: sbd thresholds and
  B2P ids stay UNKNOWN; the CLHE retest stays NO MATCH (no readable
  payload changed that verdict).

## 1. Step 1 — the phase-slip test (W1)

Hypothesis as PK stated it (an 8-bit phase slip at region boundaries)
was formalised in three forms and tested against all sampled token
sections in both bundles (15 extracted MANB tokens):

- Form (i), slip within a region: **contradicted**.
- Form (ii), slip between blocks: **contradicted**.
- Form (iii), the **φ-law**, survives: with φ(token) = (bits before
  the `1^48` run) mod 8, φ is slip-invariant and advances exactly +1
  per MANB transition in both bundles (anchor φ(phyb→rkof) = 0).
  The third copy segment reads `0^3` iff φ ∈ {0..3} and `0^11` iff
  φ ∈ {4..7} — **12/12 exact** on W3-parsed tokens plus Pro 2 aopf's
  final run (φ = 5). Killed predictors: lead length, bundle, op
  values, absolute pre48.

Two manifestations, verdicted separately:

- **M1, region-conserved** (Pro 3 sbd1→sbd2 only — PK's C9 case):
  C2 reads `0^1` against the expected `0^9`, litB sits 8 early, the
  36-bit region and the zero totals are conserved (1+11 = 9+3). The
  borrowing is in the bits: no re-segmentation over offsets 0..39
  yields C2 = 9.
- **M2, region-expanded** (Pro 2 bver→lpda, Pro 2 lpda→phyb,
  Pro 3 lpda→phyb): +8 additive bits after litB, region grows by 8;
  Pro 2 token sections are 14 B (literals at gap offset 14, verified
  byte-for-byte — W3's byte check had hardcoded offset 13).
  Pro 2 aopf→bver is a partial member (final `0^11` as predicted,
  Z +8, no C2/litB boundary; not a decoder pass).

Patched decoder (`shards/` W1 `pl_w1.py`): **10/16 MANB segments
byte-exact, up from PK's 7/16; all 7 prior passes preserved; exactly
3 flips, all FAIL→PASS; zero reversals.** Remaining MANB fails,
named: Pro 3 lpda→phyb (litA 2≠5 only; Z+litA = 23 conserved; head
anomaly unexplained), 3 rotation-unparsed, Pro 2 aopf 3-run region,
3 unextractable. Caveat: φ and transition identity are collinear on
this data; separating them needs a sample with a transition at a
different φ.

## 2. Step 2 — the two deciding evidences: BOTH FOUND

### 2a. Non-periodic anchored string block (W2) — FOUND

Eight copy spans in the Pro 3 rkof string cluster whose content
occurs exactly once in the entire 8,413,184 B plain FTAB before the
span (assertion-verified; flanking literal runs byte-exact on both
sides), pinning (len, dist) uniquely by content:

| block | content | len | dist |
|---|---|---|---|
| blob1 | ` enable\0` | 8 | 11 |
| blob1 | `\0Timestamp latest ` | 18 | 32 |
| blob1 | `sample\0` | 7 | 30 |
| blob2 | `tm_h` | 4 | 11 |
| blob2 | `ry\0b` | 4 | 317 |
| blob2 | `2X%02X\0bv` | 9 | 12 |
| blob3 | `\0dock` | 5 | 18 |
| blob3 | `\0conv` | 5 | 12 |

**The token-section u16LE tail is a flat distance list in op
order.** blob1's tail is exactly [11, 32, 30]; blob2's
[11, 317, 12, 9, 32, 267, 530] and blob3's
[11, 18, 933, 12, 956, 20, 107, 34, 10] contain the pinned distances
in order, plus tail-selected distances of content-ambiguous copies
(each verified as a real match at that distance). Tails carry
distances only, never lengths (blob2's stray 9 is the single
exception, unexplained; it equals the length of blob2's (9, 12)
copy). This refines PG's refuted (len, dist)-pair reading and PK's
tail refutation: pairs were wrong; a dist-only list is right.

Corrections and bounds: blob1's token section is **24 B**
(CT 0x4DB382..0x4DB39A), not the 19 B of PK W1. blob3 start is
0x24F50B or 0x24F50C (1 B ambiguity), end 0x24F587 or 0x24F58E;
blob1 start unpinned within 11 B. No pinned pair is affected (all
eight are internal). Hard encoder facts: **1-byte copies are
forced** (DP proof: no parse of blob3 with min copy ≥ 2 exists),
and greedy-longest-match LZ77 reproduces no block's literal section
(the encoder is not textbook greedy LZ77). Sweep of both bundles:
**0** additional content-unique copy spans outside the cluster
(coverage: all DGST-verified segments; negative bounded by the
≥12 B run filter and ≤96 B CT-gap window, stated in W2 §2). Pro 2's
cluster: identical plain over 323 B, different literal splits, same
tail distances (20, 107, 34) in its blob3-equivalent.

Tail inclusion rule (which copies are listed) is not fully
determined: every content-unique copy in all three blocks **is**
listed, in order; all len ≤ 2 copies are unlisted; some len ≥ 4
copies are also unlisted (`case` len 4 in blob3; `\0btm_` len 5,
`%02X` len 4, `c%c%c%` len 6 in blob2).

### 2b. Table block deleting distinctive non-zero content (W3) — FOUND

Enumeration complete, both bundles. Table region = plain FTAB
[0, first segment offset): Pro 3 [0, 0x280), 37 entries; Pro 2
[0, 0x310), 46 entries; 5 blocks per bundle (header, sbd, ls, b3,
b4). Completeness exact (Pro 3: 315 literal + 325 deleted = 640;
Pro 2: 404 + 380 = 784). Deletions: Pro 3: 75 (41 all-zero, 34
non-zero); Pro 2: 96 (51 zero, 45 non-zero). One candidate refuted
as an alignment artefact (Pro 2 @0x107 `002cc3`).

Six decisive deletions (partition-robust pin test): header block
both bundles @0x5b `000000000061`, **dist 32**, len 3–6; Pro 3 b3
@0x1d6 `7d0000`, **dist 16, len exactly 3**; b4 both bundles @0x235
(Lho0 offset field), **dist 16**, len 3–4; Pro 3 b4 @0x278
`40` + 11×00, **dist 128**, len 3–8.

Constraints landed: (len, offset-from-block-start) is **killed**
(the dist-128 source at plain 0x1f8 precedes its block's plain
start 0x205); an 8-bit absolute-offset field is **killed** (sources
at 0x1c6/0x1f8 exceed 255); **(len, dist) survives all pinned ops**
(dists 16/32/128 fit 8 bits) — this separates the reading PK left
inseparable. But no decisive op appears as a phase-0 byte pair in
its token (zero hits): the constraint holds at (len, dist) value
level, not bit level. The remaining candidates are grid-periodic
(dists {16, 32, 48, …}) and decide nothing.

## 3. Step 3 — the copy-length grammar (coordinator)

### 3.1 String blocks: front law proven on blob3

Bit order is LSB-first per byte (the MANB convention). Walking
blob3's front (21 B, CT 0x4DB454..0x4DB469) against W2's
hand-verified op list with the pure unary law (L→`1^len`,
C→`0^len`): **ops 0–18 decode exactly, 94 consecutive bits, from
bit offset 32** — including the two adjacent listed copies
C6 `ation ` + C6 `detect` merging into one `0^12` run, exactly as
the plain text requires (`…conversation detect commands…`).
Listed and unlisted copies alike use the unary law (listed copies
at ops 3, 5, 9, 13 all matched pure `0^len`). Together with §2a:
a string block = [front: unary op stream][literal section in CT]
[u16LE distance tail for listed copies], lengths in the front,
distances in the tail. MANB is the special class: fixed distance
(137), no tail, C1 implicit via the 36-bit region budget — it
never had a budget-less length problem.

### 3.2 Table blocks: length law confirmed, parse not closed

At every securely aligned table op, the front's 0-run equals the
copy length (coordinator probe3 run-alignment over W3's op lists,
both bundles) — **copy length = `0^len` holds in budget-less table
blocks too.** PK's sharpened unknown is therefore closed in the
negative form PK allowed: the encoding is *not* different there;
MANB's C1 was the special case, not the rule. Two systematic
exceptions, named: Pro 3/Pro 2 b3 D12@0x1c7 shows 0-run 4 against
len 12 (excess −8, dist uniquely 16, neighbours all excess 0) in
**both** bundles — a recurring −8 anomaly at a long copy, not
noise; and Pro 3 b4's tail alignment drifts (excesses −8/−10/+3/
+10), so b4's op alignment there is not secure. A full-token unary
walk of the table tokens fails in both bit orders from every head
≤ 64 (best 2 ops; exception: Pro 3 b4, 22/33 ops from head 29,
LSB) — but the table op lists are difflib-derived (a valid op
list, not necessarily the encoder's; W3's own caution), so the
walk failure convicts the op lists at least as much as the law.

### 3.3 The two string-class residuals

1. **The 32-bit head.** blob3's op stream starts at front bit 32.
   The head bits (`11111111111101111011010001111101`) are
   uninterpreted. Table tokens carry a consistent surplus of the
   same size (token bits − op bits: header 33, sbd 32, ls 32,
   b3 34, b4 37) and all begin `ffff`/`fffe`/`fffb`-ish — a ~32-bit
   per-token head field is likely format-wide, meaning unknown.
2. **blob3's tail region.** Front bits 126..168 (42 bits) carry
   ops L2 C8 L4 C5 L10 C7 (36 bits): L4 `mode`, C5 `\0conv`,
   L10 `_signal\0dl` match contiguously at offset +2 and C7's
   `0^7` closes the front, but L2 ` c` + C8 `ommands\0` do not
   appear as contiguous unary runs, and 4–6 surplus bits sit
   between L10 and C7. W2's narrative op list also overcounts the
   gap region by 1–2 B against span accounting, so part of this
   residual may be op-list error; the rest is unexplained.

blob1/blob2 fronts do not walk cleanly under their subsequence
op lists (no head ≤ 48 gives ≥ 8 matched ops) — those op lists
are not encoder-true, so no verdict on their fronts is claimed.

## 4. The sharper blocker (successor to PK §4)

PK asked: how is a copy length encoded in budget-less blocks?
**Answered: `0^len` unary in the bit-front, all block classes.**
The grammar space now stands:

- Lengths: unary front law (proven: MANB C2; string front 94 bits
  exact; table at all securely aligned ops).
- String distances: u16LE tail, op order, listed subset (proven
  on 8 content-unique pins + tail-selected corroboration).
- MANB: closed by the φ-law at 10/16 (was 7/16).

What still blocks the full unpack, in order:

1. **Table-block distances are unlocated.** No tail exists in
   table tokens; distances are not in the front runs (pinned
   dists 16/32/128 coexist with run == len); the (len, offset)
   and absolute-offset readings are killed (§2b). Remaining
   candidate locations: the ~32-bit head field (too small for
   u16-per-copy; would have to be packed/derived), bits the
   run-alignment skips, or a derivation rule not yet found.
   Block period as the rule is killed (header D6@0x16 dists
   {11..14}; sbd D8@0x98 dists {128..144}).
2. **The ~32-bit head field's meaning** (all classes).
3. **The tail inclusion rule** for string blocks (which copies
   are listed) + blob2's stray tail value 9.
4. **blob3's tail-region surplus** (4–6 bits, §3.3) and the b3
   D12 −8 anomaly (§3.2) — possibly one mechanism (an 8-bit-class
   field intruding at long copies), unproven either way.

**Next deciding evidence, named exactly:** an encoder-true op
list for ONE table block — obtainable from a bundle whose table
entries point at content-unique plain (the way the rkof cluster
pinned string ops), or from the case-bundle line (PF) if its
table blocks repeat the bud patterns with different values. With
one true table op list, the front walk becomes a clean test and
the surplus bits can be regressed against W3's six pinned
(len, dist) pairs. Until then, any table-distance claim would be
fitted to a difflib op list, and PL does not make it.

## 5. What was NOT done

- ctab-tool unchanged (no decoder; its `verify` still stands
  10/10 DGST MATCH from PG).
- No sbd threshold / B2P id values extracted; both stay UNKNOWN.
- CLHE retest: NO MATCH stands (PE/PK); nothing in PL's decoded
  material reaches it.
- Pro 2 cluster: spot-check only (W2 §2); its fronts not walked
  (op lists not encoder-true).

Token-savers: rtk 26 calls, ctx 8 calls
(coordinator + 3 workers, self-counted; workers reported rtk
1 + 8 + 3, ctx 0; window audit 2027-01-01 00:29 UTC: USAGE OK.)
