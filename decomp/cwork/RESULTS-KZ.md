# RESULTS-KZ — the derive literal-provenance fix,
its measured reach, and the 1–2-block-tail pilot

Task: fix the gen_band.derive (ft_formed.derive)
literal-provenance bug Task KS phase 3 root-caused,
measure its reach over the 621 same-diag payload
entries, and run a first 1–2-block-tail pilot on the
fixed chain. All adjudication on the ae2run daemon;
Python/Unicorn used for derivation measurement and
diagnosis only, never as a verdict (JR discipline).

## 1. The fix (ft_formed.derive only)

One file changed: decomp/cwork/tools/ft_formed.py
(+106/−1). derive's provenance sweep is linear
(address order); KZ adds branch-join reconciliation
inside that sweep, exactly KS's fix shape:

- at every direct branch (b<cc>/b/cbz/cbnz; bl/blx
  are calls, bx indirect — excluded), the sweep
  snapshots the provenance map for the branch's
  in-span target;
- when the sweep reaches a target, it reconciles
  BEFORE the instruction is processed:
  - target not reachable by fall-through (previous
    instruction cannot fall through — unconditional
    b/bx, pop/ldm with pc, mov to pc; helper
    _kz_can_fall_through, conservative): provenance
    IS the merge of the branch snapshots; snapshots
    that disagree on a register resolve it to None
    (unknown), never to one sibling path's value;
  - target also reachable by fall-through: provenance
    is the merge of the linear state and the branch
    snapshots, same disagreement rule.
- No gate, threshold, budget or solver rule moved:
  the fix changes WHERE the solver pokes, not WHAT
  counts as a pass. It applies identically to the
  base sweep (structure/globals) and the sites sweep
  (joint-solver operands), with GI_EXT on or off.

Named residual limits (also in the code comment):
back-edge targets keep the linear state (a snapshot
is recorded when its branch is swept, so only
forward targets reconcile); the HA sp_delta and GI
stack-slot linear states are not snapshotted; and a
block that is ALSO an indirect-dispatch (tbb/tbh)
target — a class derive does not enumerate — could
in principle take a branch-only reconcile that does
not describe the dispatch entry. The 45 daemon
re-runs below (switch-heavy records included)
produced zero FAILs and zero coverage regressions,
which bounds the practical risk; it is recorded,
not claimed eliminated.

## 2. Regression evidence (test_kz.py, JR style)

decomp/cwork/tools/test_kz.py — synthetic Thumb
blobs assembled with the toolchain; derive is a
static sweep, T1–T3 need no daemon:

- T1 (the proven pattern: pool load, sibling
  `movs r3, #1`, beq-only use): PRE-FIX FAIL —
  globals carried the phantom 0x00000001, the
  gate-2 site keyed ('gld', 1). POST-FIX PASS —
  globals {0x0402445c, 0x040244c4}, site lhs
  ('gld', 0x0402445c).
- T2 (positive control, same function without the
  sibling redefinition): PASS before and after —
  the fix loses no legitimate derivation.
- T3 (diamond: two arms load different pool
  pointers into one register, the join loads
  through it): PRE-FIX FAIL — the join keyed the
  linearly-last sibling's global 0x0402455c.
  POST-FIX PASS — the join keys neither sibling's
  global (provenance unknown at a genuine join).
- T4 (daemon, end-to-end): 0x08346a0c re-run under
  the Task GU configuration converts (see §3).
- Full suite on the fixed code: 4/4 PASS.
  gi_smoke.py (GI structure stability + allocation
  replay over its sample) also passes unchanged.

## 3. The index case: 0x08346a0c CONVERTS

Re-run on the fixed chain (gu_run, GU config,
14.8 s warm): **C-semantic, 56 comparable cases,
zero failures, coverage 7/7** (standing was 6/7).
The joint solver now draws the case KS predicted:
glob0x40244c4=0x1 + glob0x402445c=0x8 enters
0x08346a4c and passes (a third case at value 0x9
covers 0x08346a5c). The block was reachable and
the candidate's arm correct all along; only the
poke address was wrong. PROMOTE row in the payload.

## 4. Reach measurement

Counting, re-derived from the payloads (KS's 621
was under KS's own selection; the rates below do
not depend on the difference): 1,955 (file,
address) payload entries carry the diag string
"a further condition on the path is not modelled"
in a joint_diag; 678 distinct addresses; of those,
8 have since converted and 27 are not ledger rows
(unit heads), leaving a **population of 643
still-asm standings**. (Likely reconciliation of
KS's 621, flagged as inference: 643 − 21 entries
whose standing already shows 0 uncovered blocks
− the index case KS had itself restated = 621.)

Tier 1 — derivation census (all 643; cheap, so no
sampling at this tier): ft_formed.derive run
pre-fix (git HEAD) vs post-fix, GI_EXT on,
comparing globals/fields/args and every compare
site's operand provenance. **440 of 643
derivations differ (poisoned); 203 are byte-
identical — those 203 standings were definitively
NOT mis-poked by this bug**; their diag has another
cause. Zero derive errors. Poisoned by standing
uncovered-count: 1-block 95, 2-block 46, 3-block
38, 4-block 36, 5-block 19, ≥6-block 206.

Tier 2 — daemon sample of the 440 (stratified by
uncovered count; quotas u1 10 / u2 6 / u3–5 6 /
u6+ 6; random.Random(20261228) over sorted
addresses; all 28 re-adjudicated on the fixed
chain under the uniform GU config — KS reproduced
GU- and FM-origin standings under this config
exactly, but config differences in non-GU
standings remain a stated confound):

| stratum | pop. | n | converted | improved | frontier-moved | same |
|---|---|---|---|---|---|---|
| 1 uncovered | 95 | 10 | 3 | 0 | 0 | 7 |
| 2 uncovered | 46 | 6 | 4 | 0 | 1 | 1 |
| 3–5 uncovered | 93 | 6 | 1 | 1 | 0 | 4 |
| ≥6 uncovered | 206 | 6 | 0 | 1 | 0 | 5 |
| total | 440 | 28 | 8 | 2 | 1 | 17 |

- Zero FAILs, zero coverage regressions in 28.
- Of the 17 same-coverage records, 9 still changed
  comparable count and/or joint_diag (proof
  refreshed by restatement rows); 8 reproduced
  their standing identically in every figure.
- 14 of 28 records still carry the diag string on
  the FIXED chain — on the corrected derivation it
  now reports a genuinely unmodelled condition.
  KS's warning stands confirmed: the string is the
  solver's generic fallback, not a bug signature.
- Proven mis-pokes (standing changed on re-run):
  the 11 outcome-changing sample records, plus the
  index case. Stratified point estimates over the
  440, small-n and labelled as estimates, not
  counts: ≈75 conversions (u1 ≈29, u2 ≈31,
  u3–5 ≈16, u6+ 0 observed in 6) and ≈132 standing
  changes in total if the whole poisoned set were
  re-run. The remaining poisoned standings are
  expected to reproduce (poisoned derivation, but
  the drawn cases changed nothing measurable).
  Standings not re-run are not impugned.

## 5. Pilot: the 1–2-block tail (KS queue item (a),
second half)

Population re-derived: **1,224 still-asm records
whose best formed-chain entry (any tranche
payload) sits at 1–2 uncovered blocks** — 922 at
1, 302 at 2. (KS's 904 was under KS's counting
rule; the rule difference is stated, the batch
below is drawn from the re-derived set.) Batch:
the first 16 by (uncovered, address), all
1-block, excluding the index case and the reach
sample; run on the fixed chain under the GU
config (population-kz-pilot.json).

Yield, honestly: **1 conversion of 16** —
0x081ccab8 (9/10 → 10/10, 132 comparable). The
other 15 stay at exactly 1 uncovered block: 14
reproduced their best-entry outcome identically
in every figure, 1 (0x081cc3c4) restated with
refreshed comparable/diag at the same 7/8. The
tail's last blocks are mostly gated by conditions
other than this bug (the no-operand / accumulator
classes of KS phase 3); the fix's yield
concentrates in the diag-carrying population of
§4, not in the general tail. The remaining 1,208
tail records are the follow-on queue, in the
same (uncovered, address) order.

## 6. Payload

adjudication-kz.json: **23 rows** — 10 PROMOTE
C-semantic (index case 0x08346a0c; reach sample
0x08209de0, 0x0820c1c4, 0x0822a2e4, 0x0823d728,
0x08277764, 0x0827a0c8, 0x082a2b40, 0x083451e8;
pilot 0x081ccab8) and 13 STAY restatements with
corrected figures/diags (reach 12, pilot 1).
Every PROMOTE: full coverage, zero failures, on
the daemon. Records whose re-run reproduced their
standing identically carry no row. The ledger is
untouched; integration is the parent's gate.

## §gates

- Name scrub: 0 matches for the pattern in
  ~/workspace/.scrub-name across RESULTS-KZ.md,
  adjudication-kz.json, test_kz.py,
  population-kz-reach.json, population-kz-pilot.json,
  kz-08346a0c-raw.json, kz-reach-raw.json,
  kz-pilot-raw.json (pattern read from the file,
  never printed).
- Ledger: untouched by KZ. Confinement build is
  the parent's integration gate.
- Adjudication discipline: every verdict above
  comes from the ae2run daemon chain (gu_run /
  gi_formed). The derive pre/post comparison in
  §4 tier 1 is a static derivation measurement,
  not an adjudication; the synthetic tests in §2
  exercise derive only.
- Counts re-derived from raw outputs: payload
  tallies from the checkpointed raw files
  (kz-08346a0c-raw.json, kz-reach-raw.json,
  kz-pilot-raw.json), census tallies from the
  derive-diff run. Both batch wrappers were
  OOM-killed by the host AFTER printing
  "shard done" (box load 13–17 throughout; the
  reach run's first record also absorbed the
  daemon's ~15 min cold recovery after a host
  reboot) — the checkpoint files are complete
  (28/28 and 16/16) and are the record of truth.
- No standings forced; no gate weakened; the
  IF §3 dispatcher-stub class was not touched.
