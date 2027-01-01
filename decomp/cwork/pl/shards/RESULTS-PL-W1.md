# RESULTS-PL-W1 — the 8-bit phase-slip test, exhaustive over all sampled token sections (Task PL, worker 1)

Date: 2027-01-01. Worker under PL coordinator. Local analysis only, nothing
flashed, no package built, no ledger changes, no branch commits. Blanket
authorization (the maintainer, 2026-12-29): "I authorize everything, there
are no execution risks at all."
Inputs: RESULTS-PK.md, RESULTS-PK-W3.md, `pk_w3.py`, `segments.json`,
`oplists.json`, `manb_phase.json` (read in full). Coordinator hint (mod-8
predictor candidate) tested as a hypothesis, not assumed.

## Verdict

**A phase-slip law survives — in a sharper form than PK's, with two
manifestations. The naive within-region form (i) is contradicted as a
universal law; the between-block form (ii) is contradicted as the
mechanism. The surviving form (iii):**

> **φ-law.** Let φ(token) = pre48 mod 8 (pre48 = bits before the 1^48 run).
> φ is **slip-invariant** (an 8-bit slip changes pre48 by a multiple of 8)
> and advances exactly **+1 per MANB transition** in both bundles, anchored
> φ(phyb→rkof) = 0. Then:
> **C3 segment = 0^3 iff φ ∈ {0,1,2,3}; C3 segment = 0^11 iff φ ∈ {4,5,6,7}.**
> Prediction: **12/12 exact** on every W3-parsed token, plus the final zero
> run of the one 3-run token (P2 aopf→bver). No parsed token contradicts it.

Manifestations of the +8 when φ ≥ 4 (they differ, and the difference is
load-bearing for the decoder):

- **M1 — region-conserved (locked tokens):** the +8 zeros in C3 are borrowed
  from C2's segment: C2_seg = C2_true − 8, litB sits exactly 8 positions
  early, region stays 36 bits, all other runs exact. Sole witness:
  P3 sbd1→sbd2 (φ=4). Free re-segmentation search (every start offset
  0..39) finds **no** offset at which sbd1's region parses with C2_seg=9 —
  the borrowing is in the bits, not in the segmentation.
- **M2 — region-expanded (early/unlocked tokens):** the +8 zeros are
  additive after litB: C2_seg reads true, litB position is normal, region
  grows by exactly 8 over its bundle baseline, token section grows by one
  byte (13→14 B in P2). Witnesses: P2 bver→lpda, P2 lpda→phyb (region
  51 = 43 baseline + 8; baseline 43 = P2 phyb's raw region), P3 lpda→phyb
  (region 44 = 36 + 8; but litA misreads, see below).

**Decoder re-run (patched, §4): 10 byte-exact, W3 baseline 7** — counted
over the 18 enumerated oplist entries (15 extracted tokens + 3 with no
extractable token; W3's headline denominator was 16, its own results
table lists 18 — the pass-count delta is unaffected). All 7 previously byte-exact
samples still decode byte-for-byte. Flips, all FAIL→PASS, none reverse:
P3 sbd1→sbd2 (M1), P2 bver→lpda (M2), P2 lpda→phyb (M2).

## 1. Formalisation — three forms, stated and distinguished

**(i) Within-region slip (PK's form).** At the C2/litB boundary inside one
token, phase slips by exactly 8: 8 zeros move from C2's run to C3's run,
litB position −8, region total conserved at 36 bits, Z/litA/litB runs
unchanged. Predictor required: none supplied by PK.
*Verdict: TRUE for P3 sbd1→sbd2 only; CONTRADICTED as a universal law* —
P3 lpda (region 44, not 36), P2 bver/P2 lpda (region 51, not 36; litB
position normal, not −8), P2 aopf (no litB run at all). 1 of 5 φ≥4 tokens.

**(ii) Between-block slip.** The phase carried into a block differs by +8
from the +1-per-transition law at certain boundaries; token internals
untouched, absolute positions shift by 8.
*Verdict: CONTRADICTED as the mechanism.* (a) sbd1's defect is internal
(litB displaced inside a 36-bit region) — a carry slip cannot move a bit
inside a token. (b) lpda/bver defects are also internal (Z inflated,
region expanded). (c) Absolute pre48 does not predict the form: lpda is
C3=0^11 at pre48 55 (P3) and 63 (P2) — an 8 apart, same form; φ is 7 in
both. (d) No boundary shows a phase anomaly: consecutive pre48 diffs are
+9,+9,+1,−7,+1,+1,+1 (P3) and +9,+9,+1,−7,−7,+1 (P2), **all ≡ +1 mod 8**,
over all 15 extracted tokens including the unparsed ones. A +8 carry is
mod-8-invisible, so (d) alone cannot kill (ii) — (a)–(c) do.

**(iii) φ-threshold law (surviving form).** The +8 is intra-token, at the
region's end (after litB, or borrowed from C2 when the region is locked
at 36 bits), and it is gated by the token's phase φ = pre48 mod 8:
present iff φ ≥ 4. Phase accounting: the +1-per-transition law is
**unmodified** — the slip is a multiple of 8, so it never shows in φ; what
changes is the region's zero budget, not the phase progression. Where it
occurs: in the C3 segment (M2), or in C2+C3 jointly under region
conservation (M1). Predictor: φ, equivalently transition index from the
phyb anchor (φ: acib 4, aopf 5, bver 6, lpda 7, phyb 0, rkof 1, rkos 2,
rtpf 3, sbd1 4) — see the collinearity caveat in §3.

Predictors tested and **killed**: lead value (lead 5 → C3 0^11 in
P3 sbd1, 0^3 in P2 rkos); bundle (both bundles show both forms);
op values (P3 rkof→rkos and P3 sbd1→sbd2 have identical op lists
C59 L1 C9 L1 C19 L48 and different C3 forms); absolute pre48 (55 vs 63
above); cumulative absolute phase (same failure as absolute pre48).

## 2. Per-segment verdict table (all 15 extracted tokens, both bundles)

Expected = no-slip canonical (C2_seg = C2_true, C3_seg = 0^3). litB pos =
offset of litB run from region start (Z + litA + C2_seg). φ̂ = anchor φ by
transition; φ = pre48 mod 8 measured. They agree on all 15 tokens.

| token | φ (pre48, mod8) | lead | Z act/exp | litA act/exp | C2seg act/exp | litB pos act/exp | C3seg act / H3 pred | region len | verdict |
|---|---|---|---|---|---|---|---|---|---|
| P3 aopf→bver | 5 (37) | — | — | — | — | — | unparsed / 11 | — | UNTESTABLE: non-zero bits after 48-run. φ from first 48-run fits the +1 sequence (5). H3 predicts 0^11 family. |
| P3 bver→lpda | 6 (46) | — | — | — | — | — | unparsed / 11 | — | UNTESTABLE: same failure. φ fits sequence (6). |
| P3 lpda→phyb | 7 (55) | 0 | 21/18 | **2/5** | 6/6 | 29/32 | **11 / 11 ✓** | 44 | H3 PASS (M2, region +8). H1 FAIL (region not conserved). Residual: litA −3 with Z +3 — Z+litA = 23 = exp 23, sum conserved; head anomalous (zeros at 2,10). Decode still fails on litA only. |
| P3 phyb→rkof | 0 (56) | 0 | 19/19* | 4/4 | 6/6 | 29/29 | 3 / 3 ✓ | 36 (45 raw) | PASS, no slip (φ<4). *After stripping phyb's extra 0^9 (pre-existing variant, §3). |
| P3 rkof→rkos | 1 (49) | 2 | 22/22 | 1/1 | 9/9 | 32/32 | 3 / 3 ✓ | 36 | PASS, no slip. |
| P3 rkos→rtpf | 2 (50) | 3 | 20/20 | 3/3 | 7/7 | 30/30 | 3 / 3 ✓ | 36 | PASS, no slip. |
| P3 rtpf→sbd1 | 3 (51) | 4 | 19/19 | 4/4 | 6/6 | 29/29 | 3 / 3 ✓ | 36 | PASS, no slip. |
| P3 sbd1→sbd2 | 4 (52) | 5 | 22/22 | 1/1 | **1/9** | **24/32 (−8)** | **11 / 11 ✓** | 36 | H3 PASS, **M1**: region conserved, C2 borrowed −8, litB −8, head zeros (1,3) vs twin rkof's (2,3). H1 PASS here only. |
| P2 acib→aopf | 4 (44) | — | — | — | — | — | unparsed / 11 | — | UNTESTABLE: non-zero bits after 48-run; ops nonstandard (9 ops, not the 6-op MANB form). φ fits sequence (4). |
| P2 aopf→bver | 5 (53) | 0 | 27/19 | 4/4 | —/6 | — | **final run 11 / 11 ✓** | 42 (3 runs) | PARTIAL — slip family at run level: final zero run = 0^11 as H3 predicts, and Z carries its own +8 (27 = 19+8); but the C2/litB boundary is absent (region RLE `0^27 1^4 0^11`, no litB 1-run at any start offset 0..39). Not a decoder pass; verdict separate from M1/M2. |
| P2 bver→lpda | 6 (62) | 0 | 26/19† | 4/4 | 6/6 | 36/36 | **11 / 11 ✓** | 51 | H3 PASS (M2). H1 FAIL. †Z exp under P2 early baseline is 26 (phyb raw Z) — Z is exact against the bundle baseline; the +8 is entirely in C3. Head has a single zero (pos 3). |
| P2 lpda→phyb | 7 (63) | 1 | 25/18† | 5/5 | 6/6 | 36/36 | **11 / 11 ✓** | 51 | H3 PASS (M2). †Same P2-baseline note: Z exact vs baseline 25. Token section is 14 bytes. |
| P2 phyb→rkof | 0 (56) | 2 | 26/19† | 4/4 | 6/6 | 36/36 | 3 / 3 ✓ | 43 | PASS, no slip. †P2 phyb variant: region 43 = 36+7, Z carries the +7 (P3 phyb: +9, stripped by W3's rule). Separate variant, φ=0, not the slip. |
| P2 rkof→rkos | 1 (49) | 4 | 20/22† | 1/1 | 9/9 | 30/30 | 3 / 3 ✓ | 34 | PASS, no slip. †P2 Z offset −2 vs the P3 formula; pre48 bundle-invariant (49). |
| P2 rkos→rtpf | 2 (50) | 5 | 18/20† | 3/3 | 7/7 | 28/28 | 3 / 3 ✓ | 34 | PASS, no slip. †Same −2 offset; pre48 invariant (50). |

Samples with **no extractable token** (verdict by prediction only, not
counted as passes): P3 acib→aopf (φ̂=4, predicts 0^11 family), P2
rtpf→sbd1 (φ̂=3, predicts 0^3), P2 sbd1→sbd2 (φ̂=4, predicts 0^11
family). On the last: W1's sbd1 caveat — end-anchored, the P2 core sits
exactly **8 bits farther** from the sbd2 DGST anchor than P3's — is
consistent with an M2-style +8 expansion in P2's sbd1 span. Consistency
only; the token is not extractable, so this is not evidence counted
for H3.

## 3. Caveats that bound the claim

- **Collinearity.** On all sampled data φ is a function of the
  transition (both bundles, same φ per transition), so "φ ≥ 4" and
  "transition ∈ {acib, aopf, bver, lpda, sbd1}" are indistinguishable
  predictors here. The φ form is preferred because it is stated in the
  model's own variable (phase), is slip-invariant, and makes a
  prediction for any future sample whose transition sits at a different
  phase; the transition-set form predicts nothing off these bundles.
  A sample with the same transition at a different φ would separate
  them; none exists in current holdings.
- **φ is measured, not derived.** pre48 depends on the extraction
  window; the +1 law and the phyb anchor (pre48 56 in both bundles) are
  what make φ comparable across tokens. The anchor is corroborated
  independently by W1's core shifts (phyb→rkof prefix diff 0, core
  start bit 13 in both bundles).
- **M1 rests on one witness.** sbd1 P3 is the only locked φ≥4 token.
  The M1/M2 split (region conserved vs expanded) is exactly the
  locked/unlocked split in the data; whether locked-ness or
  terminal-ness (sbd1 is the terminal MANB token) drives M1 cannot be
  separated on one witness.
- **P3 lpda's litA** (2 vs 5, Z compensating +3, sum conserved) and its
  head (zeros at 2,10, shared with P2 aopf's head) are a second,
  unexplained anomaly in the same φ≥4 family. H3 does not predict it
  and the patched decoder still fails that sample on litA alone.
- **phyb's extra zeros** (region 45 P3 / 43 P2 at φ=0) are not the
  slip: wrong φ, and present in the C3=0^3 form. Pre-existing variant,
  unchanged from W3.

## 4. Restated phase model + patched decoder re-run

Restated model: canonical segmentation and budget as in W3
(`C1 = 70 − litA − C2 − litB`, C3 = 19, dist 137), phase advances +1 bit
per transition (φ = pre48 mod 8, phyb anchor 0), and: **if φ ≥ 4, the
region's trailing zero budget is 11, not 3** — recovered as C2 += 8 when
the region is conserved at 36 bits (M1), read as-is when the region is
expanded (M2). C3_seg ≠ the φ-predicted value is a decode failure.

Patch (`pl_w1.py`, own copy; `pk_w3.py` untouched): in `decode()`,
compute φ from pre48; require C3_seg = 11 if φ ≥ 4 else 3; on 11 with
region_len == 36 restore C2 += 8. One further fix, in the byte-check
harness only: W3 located gap literals at `gap[13:]`, hardcoding a
13-byte token; M2 tokens are 14 bytes and their literals sit at gap
offset 14 (verified: P2 bver true literals `e3 c1 c8 61 'lpda'` at gap
offset 14, P2 lpda at 14, all 13-byte tokens at 13). The patched check
locates literals immediately after the token bytes found in the gap.
This harness flaw, not the grammar, is why an ops-correct M2 decode
would have reported "bytes differ" under W3's check.

Re-run on all MANB samples (full output: `pl_w1_output.txt`;
machine-readable: `pl_w1_segments.json`):

- **BYTE-EXACT PASS (10):** P3 phyb→rkof, rkof→rkos, rkos→rtpf,
  rtpf→sbd1, **sbd1→sbd2 (new, M1)**; P2 **bver→lpda (new, M2)**,
  **lpda→phyb (new, M2)**, phyb→rkof, rkof→rkos, rkos→rtpf.
- **FAIL (8), unchanged from W3, named reasons:** P3 lpda→phyb (litA
  run 2 ≠ 5; C3/C2 now correct under M2 — the only remaining defect in
  that token); P3 aopf→bver, P3 bver→lpda, P2 acib→aopf (non-zero bits
  after the 48-run — larger stream rotation, unparsed); P2 aopf→bver
  (3-run region, §2); P3 acib→aopf, P2 rtpf→sbd1, P2 sbd1→sbd2 (no
  clean token section extractable).
- **Status changes vs W3: exactly three, all FAIL→PASS** (listed
  bold above). **Zero reversals** — the 7 previously byte-exact samples
  all still decode byte-for-byte, as required.

## 5. What this does and does not settle

Settled: the C3 ∈ {0^3, 0^11} split is a phase-gated +8 zero-budget
effect, predicted exactly by φ ≥ 4 on every parseable token; it is not
a per-token phase-model error (PK's framing) and not a between-block
carry. The MANB partial decoder now covers the terminal token and both
P2 early tokens that carry the +8 form.
Not settled: the mechanism that sets the +8 (why φ ≥ 4 — a byte-phase
threshold in the encoder is consistent but unproven); the M1-vs-M2
driver (one M1 witness); P3 lpda's litA/head anomaly; the unparsed
early tokens' rotation. Sharpest remaining predictor question: **does
the +8 follow φ or the transition identity when the two are pried
apart** — needs a sample (third bundle or a different entry point into
the MANB sequence) where a known transition sits at φ < 4 or ≥ 4
opposite to its value here; sbd1 in P2 (φ̂=4, token unextractable) is
the nearest test and currently unmeasurable.

## Files in this directory

- `RESULTS-PL-W1.md` — this report.
- `pl_w1.py` — patched decoder + per-segment verdict computation +
  phase-law check + full re-run (self-contained; reads W2/W3 data).
- `pl_w1_segments.json` — machine-readable per-segment table (all 15
  tokens: segmentation, φ, expected vs actual runs, H1/H3 verdict
  fields) + patched and W3-baseline decode results.
- `pl_w1_output.txt` — full run output of `pl_w1.py`.
- `explore_pl.py`, `explore_pl_output.txt` — predictor search,
  free re-segmentation search (offsets 0..39), phase-law diffs.

Skipped: no ctab-tool integration, no branch commits, no ledger
changes (per brief — coordinator integrates). Forms (i)/(ii) not
patched into the decoder: both contradicted as stated, §1.

Token-savers: rtk 1 calls, ctx 0 calls
