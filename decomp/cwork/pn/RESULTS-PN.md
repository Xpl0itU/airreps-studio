# RESULTS-PN — CTAB grammar: blob1 parse, Pro 2 verdict, table op model, four-sample cross-check

Date: 2027-01-01. Coordinator + 3 workers (W1 blob1 parse,
W2 Pro 2 cluster, W3 table op model); coordinator cross-check
in `shards/crosscheck.py`. Branch `pn-decoder`, worktree
`~/workspace/airreps/pn-wt`, scratch
`~/workspace/airreps/pn-scratch/{w1,w2,w3,coord}`. Local
analysis only; Apple material never left the box; nothing
flashed, no package built, no ledger standings changed, no
other branches touched. Blanket authorization (the
maintainer, 2026-12-29): "I authorize everything, there are no
execution risks at all."

Shard reports: `shards/RESULTS-PN-W1.md` (job 1),
`shards/RESULTS-PN-W2.md` (job 2), `shards/RESULTS-PN-W3.md`
(job 3). Inherited ground truth: PM RESULTS-PM.md (branch
`pm-decoder`), PL, PK, PG — see STATE-PN.md.

## 0. Headline

**All three jobs landed, and the fork PM named is now
decidable — it resolves against further work on this
material.** Job 1: blob1 is parsed encoder-true, uniquely
(W1). Job 2: the Pro 2 cluster block is parsed encoder-true
and the deferred-field hypothesis **dies** — blob3's
449-field stands alone, 1 of 4 parsed string blocks (W2).
Job 3: the table op model is corrected — **minimum copy
length is 1**, difflib's boundaries were off by one zero byte
at two internal boundaries, and under the corrected model
sbd/ls/b3 parse completely in both bundles (W3). The
coordinator's cross-check (§4) then tests every candidate
derivation/inclusion rule against all four encoder-true
string parses and the six table pins: **no rule in the
tested space reproduces the unlisted sets, and the deficit
candidate that survived W3's table parses is killed by the
Pro 2 block.** What remains unknown is exactly what PM said
would remain if jobs 1–2 settled the op model without
isolating a rule: the distances of non-unique copies are
located nowhere in the material, and the single observation
that would locate them is a cross-revision differential —
a different-build CTAB the programme does not hold (§5).
**This chain is therefore parked with its unblocker named,
per PM §5 and the task's own close condition.**

Success ladder, claimed exactly as reached:

- (a) **REACHED.** blob1 encoder-true (unique parse, §1) +
  the Pro 2 verdict (hypothesis dies on forced facts, §2).
- (b) **NOT REACHED as stated; its op-model half is
  delivered.** The corrected op model (§3) is a real result:
  it parses blocks that never parsed before and settles PM's
  load-bearing doubt. But no derivation or inclusion rule
  reproduces every unlisted set and pin (§4) — every
  candidate is killed by a named sample.
- (c) **NOT REACHED.** No table block decodes end-to-end
  from its token alone. The corrected parses are existence
  proofs for the op model: for every non-unique copy they
  *choose* a feasible distance; nothing located *selects*
  one. (The table region also carries no DGST, so digest
  verification has nothing to attach to there.)
- (d) **NOT REACHED.** ctab-tool unchanged (DGST verify
  10/10 only, branch `pg-tranche`).
- (e) sbd thresholds / B2P ids stay **UNKNOWN**; CLHE
  retest stays **NO MATCH** (no readable payload changed).

## 1. Job 1 — blob1 is parsed encoder-true, uniquely (W1)

The search space was stated before searching: front bits
32..144 read as 24 maximal unary runs (1-runs sum 80 =
literal section; 0-runs sum 32); span = 112 + Σdeficits with
deficits multiples of 8; span ends at 0x24F48C (blob2's
proven start). Of the 12 window starts only two survive the
arithmetic (0x24F404 needs +24, 0x24F40C needs +16); all 12
were searched anyway with a checkpointed, resumable DP
(state persisted per start; re-invocation verified to skip
completed starts — the property PM's timed-out grids
lacked). **Exactly one complete parse exists: start
0x24F40C, span 128 B, 24 ops, front 144/144 bits, literal
section 80/80, tail exactly the three pins (8,11), (18,32),
(7,30) in op order.** Independent rebuild from the ops alone
is byte-identical to the FTAB span (128/128). The other
arithmetic survivor dies at run 0; five more die at run 0,
five at run 1 (named death points in W1 §4).

Two corrections to inherited ground truth, both byte-proven:

- **A deficit of 16 in a string blob.** Pinned copy #2
  (run 12) sits at a forced position with run **2** and true
  length **18** (dist 32 pinned): the branch set {run, run+8}
  cannot express it. The unique solution's total deficit is
  exactly this one copy's 16. PM's "string class attests
  deficits only 0 and 8" is superseded: string class now
  attests {0, 8, 16}. (W2 and W3 were re-briefed in flight
  and searched with deficits {0, 8, 16}.)
- **PM's "content-unique ⇒ listed (8/8)" is
  counterexemplified.** blob1 run 0, C7 `te\0FSM `, has a
  feasible-distance set of exactly [10] (its content occurs
  exactly twice in the whole FTAB) and is **unlisted** — in
  a unique parse, so no assignment ambiguity attaches. It
  is the block's first copy, matching blob3's `case`
  positionally — but blob1's front has zero surplus bits,
  so its distance is carried nowhere (see §2).

blob1's unlisted set, complete: run 0 (above) + eight len-1
copies. Its listed set: the three pins. The string cluster's
three Pro 3 blobs now all have pinned, contiguous spans
(128 B / 128 B / from 0x24F50C).

Scope limit (W1 §3): ops are one per maximal front run;
run-splitting re-segmentations were not searched. Within the
stated model the parse is unique.

## 2. Job 2 — the Pro 2 block, and the field hypothesis dies (W2)

PM's token location and tail were right (front CT
0x437B7D..0x437B90, 19 B; tail re-read from the bytes =
[12, 819, 20, 107, 34, 4997, 10], verified exactly). Its
span and literal split were wrong, byte-proven: the block's
plain is **FTAB 0x542A08..0x542A88 (128 B)** — Pro 2's
cluster block boundaries are shifted +48 B relative to
Pro 3's — and its literal section is **one contiguous 68 B
section after the tail** (CT 0x437BA4..0x437BEC). The bytes
PM took for a "before" literal part are the previous block's
literal tail; there is no split. dp_p2 timed out parsing the
wrong span against the wrong literals; with the corrected
span the DP finishes in 122 states. A 6-byte gap at CT
0x437B9E..0x437BA4 (`9c 25 40 0d 3a 0f`) is unassigned —
named, not explained.

The parse: 28 ops, literals 68/68, tail 7/7 in op order,
rebuild byte-identical; deficits used 0 and 8 only.

**Verdict: the deferred-field hypothesis DIES, on forced
facts only.** The achievable end-bit set over *all* valid
parses (split runs allowed, deficits {0, 8, 16}, any
re-segmentation) is exactly {152}: **152 = 32 head + 120
op-run bits + 0 surplus + 0 terminator.** No field window
exists. Yet a forced unlisted len ≥ 4 copy is present in
every one of the 20,000 enumerated parses: C9 `commands\0`
@rel47, run 1, deficit 8, nearest distance **5749** — and
5749 appears nowhere. The four-block table:

| block | front surplus | unlisted len ≥ 4 copy | unlisted len ≥ 4 first copy |
|---|---|---|---|
| Pro 3 blob1 (W1) | none (144/144) | yes — run 0 C7, dist forced [10] | yes — run 0 itself |
| Pro 3 blob2 (PM W3) | none (152/152) | yes — `\0btm_` (5), `%02X` (4) | no |
| Pro 3 blob3 (PM W3) | **14 bits @147–160, high 9 = 449** | yes — `case` (4, 449) | yes — `case` |
| Pro 2 @0x542A08 (W2) | none (152/152, end-bit forced) | yes — `commands\0` (9, nearest 5749) | no — first copy is C1 `c` |

**blob3 stands alone, 1 of 4.** If a deferred field exists
at all, it is blob3-local, not the general route for
unlisted distances. The Pro 2 block's first copy is a len-1
`c` whose listed/unlisted status the bytes genuinely do not
decide (two constructed parses swap the d12 assignment
between `c` and `\0conv`, whose feasible set is the
singleton [12]) — so the blob1/blob3 positional pattern
(unlisted len ≥ 4 first copy) does not hold here either.

Caveat (W2 §6): this block is the token's block but not a
span-for-span blob3 counterpart (boundaries shifted +48 B);
it discriminates the hypothesis, which was the job. The
preceding block (its literal section ends at CT 0x437B7D)
is the obvious next sample of the same kind — see §5 for
why it is not commissioned.

## 3. Job 3 — the table op model, corrected (W3)

Method: a front-constrained DP mirroring the proven string
parser (head 32, LSB-first, deficits {0, 8, 16} after W1's
correction, ±2 zero-run split freedom mirroring the walk),
validated against the b3 control before any other result was
read: with difflib's spans the DP failed on **all** blocks
including b3; with the corrected spans it reproduces b3's
proven walk exactly (end bit 149, leftover `00000001000`,
D12 def8, pin C3@0x1d6 exact).

**Minimum copy length is 1.** Every parsed block parses at
min-copy 1 and **fails at min-copy 2 and 3 — including the
b3 control in both bundles.** PM W1 §2.2's len 1–2 zero
spans are covered by standalone C1/C2 ops in the corrected
parses, not by extending adjacent runs: the DP carried full
split freedom at min 2/3 and still failed. Boundary
extension alone is thereby disproven as the whole
explanation. PM's load-bearing doubt resolves as: the
difflib parse was wrong in both boundaries and op
granularity; the table class has len-1 and len-2 copies,
like the string class.

**Corrected spans:** difflib's plain boundaries are off by
one zero byte at two internal boundaries — sbd starts at
0x88 (not 0x87), ls at 0x108 (not 0x107); the bytes at 0x87
and 0x107 are 0x00 in both bundles. Per-block results
(min-copy 1; full tables in W3 §2):

| bundle block | head | front bits | end bit | leftover | status |
|---|---|---|---|---|---|
| pro3 sbd | 32 | 127 | 159 | 1 (`0`) | parses |
| pro2 sbd | 32 | 127 | 159 | 1 (`0`) + 41 post-front | parses, residual § below |
| pro3 ls | 32 | 127 | 159 | 1 (`0`) | parses; copy set identical to difflib 15/15 |
| pro2 ls | 32 | 127 | 159 | 1 (`0`) | parses; two D3 token-overlap artefacts removed |
| pro3 b3 | 32 | 117 | 149 | 11 (terminator) | parses (control) |
| pro2 b3 | 32 | 117 | 149 | 11 (terminator) | parses (control) |
| pro3 header | 35* | 124 | 159 | 9 | *conditional only — see below |
| pro2 header | 35* | 124 | 159 | 9 | *conditional only |
| pro3 b4 | — | — | — | — | **no parse** in any searched variant |
| pro2 b4 | — | — | — | — | **no parse** |

Copy-set diffs vs difflib are named per block in W3 §2
(sbd pro3's D8@0x98 re-segments to C1@0x94 + C2@0x97 +
C5@0x9b — a literal byte sits inside difflib's copy span;
b3 has three ±1 copy shifts; ls pro3 is unchanged 15/15).

Two residuals, named and not rounded up:

- **Header does not parse under the common model.** At
  head 32 the DP dies at op 0–2 for every plain shift in
  ±3 (bit 32 is 0, forcing a copy at plain 0–2, and the
  first ff-run has no earlier source). A parse exists at
  **head 35** in both bundles and reproduces the @0x5b pin
  exactly (C6, dists [32]) — but with **8 split ops** vs
  ≤1 in every other block. Reported as conditional: either
  header's descriptor is 35 bits with genuinely split-dense
  preamble encoding, or header remains unparsed. It is not
  quoted as "header parses" without both qualifiers.
- **pro2 sbd's carved 25 B window has a 5-byte post-front
  section** (CT[0x91:0x96] = `08 00 14 00 c0`) that is not
  front and not literal section. It cannot hold sbd's 13
  distances (≥104 bits needed at ≥8 bits each; 41
  available). Unexplained; flagged as a new object the
  no-tail finding did not cover.

**b4 does not parse** in any searched variant (token
lengths 19–25, lit ±4, span shifts ±4). Its two pins stand
on content adjudication only, exactly as PM left them.

**The six pins all survive.** b3 @0x1d6 comes out exactly
C3/dists [16] in the control parse; header @0x5b comes out
C6/dists [32] in both conditional parses; the b4 pins are
untested by parse (no b4 parse) and stand on content. No
corrected parse breaks a pin.

**Parse-dependent eliminations, re-run under the corrected
parses (W3 §4):** front-runs-carry-lengths-only **holds**
(every corrected copy: run == len or len − 8; the sole def8
is b3's D12 in both bundles; no def16 in the table parses;
the only other run≠len ops are the ≤1-per-block zero-boundary
splits, which carry no second field); byte-pair **stands**
(the pinned pairs (12,16), (3,16), (6,32) are absent from
their tokens in both orders); (len, offset) and 8-bit
absolute-offset **stand as content proofs, explicitly not
re-derived** — the kill rests on the b4 @0x278 pin, and b4
has no corrected parse to re-derive it from. Parse-
independent eliminations (head-as-content, distances-in-
head arithmetically, no-tail, adjacent-CT) were not re-run,
per the brief — with one note: pro2 sbd's post-front section
is a new object the no-tail finding did not cover, and it
is arithmetically too small to be a distance list.

**The mod-8 tier reading is killed (W3 §5).** The corrected
parses contain three len-9 copies with run 9 / deficit 0
(b3 @0x1da in both bundles, b3 @0x1ea pro2, sbd pro3 @0xfa),
so (len 9, run 1, tier 8) and (len 9, run 9, tier 0) are
both attested: tier is not a function of (len, run), and no
front decoder state W3 could construct (copy ordinal, plain
position, op history) separates the deficit copies.

## 4. Coordinator cross-check — every candidate rule, four samples

Method: `shards/crosscheck.py`, run over the four
encoder-true string parses (blob1 §1, blob2 PM W3, blob3
PM W3 core rows, Pro 2 §2) with the known assignment
ambiguities carried as alternatives (blob2's d11 swap,
blob3's two commands readings, Pro 2's d12 swap) — no rule
below is killed by an ambiguous row alone; each kill names
an ambiguity-free sample. PM's feature space (len, dist,
occurrence count, source region/position, op position, bit
phase) plus the new samples' rows.

**Listing rules (which copies get a tail entry):**

| candidate | verdict | killing sample (ambiguity-free) |
|---|---|---|
| len ≥ 3 (or ≥ 4) ⇒ listed | KILLED | blob1 run 0 (len 7, unlisted); blob2 `\0btm_` (5), `%02X` (4); blob3 `case` (4); Pro 2 C9 (9), C4 ×3 |
| content-unique ⇒ listed | KILLED | blob1 run 0: feasible set exactly [10], unlisted, unique parse |
| first copy unlisted, rest by len | KILLED | blob2 `\0btm_`, `%02X` (mid-block, unlisted); Pro 2 C9, `ers\0` (mid-block) |
| rep-distance (dist == previous copy's) ⇒ unlisted | KILLED | blob3 `case` and blob1 run 0 (first copies, no previous); Pro 2 C9 (previous dist 20 ∉ feasible {5749, …}) |
| dist already used earlier in block ⇒ unlisted | KILLED | blob1 run 0, blob3 `case` (first copies); Pro 2 C9 (feasible ∩ earlier listed {12, 819, 20} = ∅, yet unlisted) |
| dist ≤ threshold ⇒ listed | KILLED | `case` unlisted at 449 vs `ands\0` listed at 530, `ead\0` at 933, `signal` at 4997 |
| listed ⟺ content-unique (both directions) | KILLED | blob1 run 0 (unique, unlisted); Pro 2 `c` listed under (a) with feasible [9, 12, 26, …] |
| listed ⟺ (not) the block's longest copy | KILLED both directions | blob1 run 12 is longest AND listed; blob3 `case` is not longest and unlisted |

The proven invariants that remain are one-way only: every
listed copy uses its nearest occurrence; no len ≤ 2 copy is
listed; every content-unique copy in PL's original eight
pins is listed — and blob1 run 0 now bounds even that: a
ninth content-unique copy, in a later-parsed block, is not.
**No function of the tested features reproduces all four
tails. The listing mechanism is unidentified on
encoder-true data** — a stronger negative than PM's, which
rested on two encoder-true parses and two subsequence
parses; all four are now encoder-true.

**Deficit rules (which copy's run reads short):**

- W3's surviving candidate — "the deficit applies only to
  the block's listed / content-unique copy" — is **KILLED
  by the Pro 2 block's C9** (deficit 8, unlisted, feasible
  set {5749, 68227, 163568, 164081} non-singleton, secured
  parse), a sample W3 did not have when it formulated the
  candidate. blob3 reading (ii) kills it too; reading (i)
  abstains (the deficit copy is listed, uniqueness
  unknown); b3's D12 does not kill it (unique, and table
  blocks have no tail to be listed in).
- "Deficit ⟹ the block's longest copy" **survives all
  attested rows** (blob1 len 18, blob2 len 9, blob3 len 9/8,
  Pro 2 len 9, b3 len 12 — each its block's longest copy,
  each the sole deficit copy in its block). It is a
  necessary condition only.
- "Longest copy ⟹ deficit" is **KILLED by pro3 sbd
  @0xfa**: sbd's longest copy (len 9) reads run 9, deficit
  0, in a corrected parse — the same (len 9, longest)
  profile as blob2's C9 (deficit 8) and Pro 2's C9
  (deficit 8). The firing condition is unidentified.
- When the deficit does fire, its tier is
  **8·floor((len−1)/8)** in every attested case under the
  favoured readings (18→16, 12→8, 9→8 ×3). Sole exception:
  blob3 reading (i), which needs a run-0 copy at len 8 and
  is independently disfavoured (PM W3 §3.2). A formula for
  the tier with an unidentified trigger is not a decoder
  rule; it is recorded as the pattern a future sample must
  explain.

**Net of §3 + §4:** the corrected op model is real
progress — the table class parses — but it does not
isolate a distance derivation. In every corrected parse,
the distances of non-unique copies are *chosen* by the
parser from feasible sets of 2–190 members; no located bit
or state variable in the material prefers one. The pins
survive because they are the copies whose feasible sets
are singletons — content pins them, not the encoding.

## 5. The distance question, final form — and the close

Under the corrected op model (min-copy 1; deficits {0, 8,
16} gated by an unidentified condition that fires only on
a block's longest copy; front = lengths only; head = a
per-block constant descriptor, 32 bits in the cleanly
parsing blocks, 35 in header's conditional parse), the
state of the question is:

- **Lengths: solved** (unary front law, all classes, PL).
- **String distances: located for listed copies** (u16LE
  tail, op order); **unlocated for unlisted copies**, whose
  listing rule no tested feature reproduces (§4).
- **Table distances: unlocated for every non-unique
  copy**; located nowhere in head, front, tail, adjacent
  CT, byte pairs, offset readings, or block period (PM §5.1
  + W3 §4 re-runs), and the corrected parses add no new
  location — pro2 sbd's post-front section is the only new
  object and is arithmetically too small.
- **The deficit tier's trigger: unidentified** (§4).

**The single observation that would locate the distance
encoding** (W3 §6, concurred): one encoder-true (len, dist)
pair for a copy whose feasible set has more than one
member, in a block that parses under the corrected model —
realistically a second firmware revision whose plain
differs from 9B47's in exactly one copy's source region (a
cross-revision differential: the changed copy's true source
is pinned by the diff, and whatever token bits change with
it are the encoding), or a bundle whose structured copies
are content-unique by accident. Neither exists in holdings:
the Gen 3 asset has no packed case bundle (PK, proven from
the zip), and the standalone case asset's packed stream is
byte-identical to the bud bundle's over its entire 6,527,748
B common prefix (PM W1, byte-proven). PM's named risk is
therefore the verdict: **the derivation-vs-op-model fork
cannot be resolved further from 9B47 material alone. The
op-model half is resolved (§3); the derivation half is
parked, with the unblocker named exactly: a different-build
CTAB (or any second packed revision of these bundles).**

Named in-holdings residuals, recorded so a future round
that *has* new material sweeps them first — they are not
reasons to continue on this material, because each is one
more sample of a kind the four-sample cross-check already
covers: the Pro 2 preceding block (literal section ending
at CT 0x437B7D; its token unlocated), pro2 sbd's 5-byte
post-front section, header's head-35 anomaly, b4's
unparsed front (searched variants in W3 `search2.py` all
negative), and blob3's 449-field itself (a single
attestation; if a future bundle parses a second field
carrier, the hypothesis revives as a sometimes-mechanism —
W2's verdict bounds it to that).

## 6. What was NOT done

- ctab-tool unchanged; no decoder landed (the string class
  decodes only with a listing rule or a distance
  derivation, neither of which exists; the table class
  lacks distances outright). A partial decoder would
  overclaim — PK/PL/PM's discipline, kept.
- No sbd threshold or B2P id values extracted; both stay
  UNKNOWN. CLHE retest: NO MATCH stands.
- No global CTAB dist-stream search (PM §5.1:
  underdetermined, stated not run — unchanged).
- The Pro 2 preceding block was not parsed, and blob3's
  span-for-span Pro 2 counterpart token was not located
  (W2 §6) — see §5 for why these are residuals, not a
  next round.

Token-savers: rtk 22 calls, ctx 0 calls
(coordinator 11, W1 3, W2 8, W3 0 — self-counted; the bulk of
the evidence was verdict-deciding and read in full directly,
and the workers' computations ran as small direct scripts)
