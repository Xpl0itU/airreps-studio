# RESULTS-DY — C-conversion tranche 8 (2026-12-15)

Harness/sim unblocks first (items 1–2), the proven-unreachable
class closed (item 3), then the coverage-partial remainder
(item 4). Relaxed behavioural-equivalence standard throughout;
every promotion individually verified on a fresh run this
tranche (verify_dy.py; per-record evidence in
cwork/adjudication-dy.json). Staged uncommitted in both trees
by stage_dy.py; the ledger record-diff is confined to
c_conversion (43 records: 6 promotions, 37 stay-reason
replacements; 0x08252600 carries no c_conversion entry, so its
disposition lives here and in the adjudication file, per the
Task DR precedent for such rows).

Baseline (DW integration): 286 C-byte + 432 C-semantic +
223 asm + 58 unattempted = 999 (census tier), raw C-semantic
462.
After DY: **286 C-byte + 438 C-semantic + 218 asm +
57 unattempted = 999**; raw C-semantic 468 (plus the 4 rows
labelled "C-semantic (out-of-census)"). Yield: 6 promotions,
41 records re-adjudicated with fresh evidence.

## 1. IT live-flag sim semantics (gen_band fix)

Root cause (DW, PC-trace proven): the Unicorn original
evaluates each IT-block arm against the LIVE flags; a
flag-setting arm (compare/test class always; 32-bit S forms;
16-bit non-compare S forms are suppressed in IT, the DR rule
already in render_insn) updates the flags later arms see.
gen_band's Sim backend latched a snapshot (`_itf*`) at the IT
instruction (a Task AR reading) — wrong whenever a non-final
arm sets flags.

Fix (cwork/tools/gen_band.py): arm conditions now always read
the live flag variables; the `_itf` snapshot assignment and
declarations are gone; the IT instruction renders as a
comment recording the semantics. The NAT backend never
supported IT blocks; its message now says so plainly.

Regression gates, all fresh:
- Re-render of 0x082db53c (span 968, DW regression record):
  byte-identical pre/post fix.
- Re-render of 0x0828a3dc (span 2256): diff confined to two
  single-arm IT blocks (`_itfZ` → `fZ` plus comment/decl
  lines) — provably semantics-neutral, nothing executes
  between an IT instruction and its sole arm.
- Sweep over all 748 promoted records (462 C-semantic + 286
  C-byte): 112 are IT-bearing; exactly ONE is semantically
  affected by the latch — 0x08361230, whose `itte eq` block
  has `cmpeq` as a non-final arm (the 64-bit-equality idiom;
  under the latch its movne read the first compare's flags).
  Its staged source is a hand-shaped candidate that already
  expresses the correct live semantics, so no staged source
  changed; the re-rendered unit re-verified fresh: standard
  PASS (128 cases, stack bytes also identical), generic
  148+96 zero failures, blocks 1/1.
- 0x0821ff1c (the Task AR record the latch reading came
  from; IT-bearing, arms never set flags): re-verified
  fresh, standard PASS, generic 148+96, blocks 6/6.
- No promoted record changed verdict.

Adjudication of 0x081ca468 (the record blocked on this gap;
pre-fix repro, fresh: standard FAIL case 0, generic FAIL
case 1, blocks 10/15 — exactly DW's figures): post-fix
standard PASS (128), generic 148+96 zero failures, blocks
10/15 with the same 5 uncovered. The 5 are the shared-body
blocks 0x081ca33c/344/348/366/37e behind the
`subs r4, r4, r3` at 0x081ca330: this entry presets
r4 = 0x380 and r3 is clz-derived, bounded above by 53 in
all cases (clz ≤ 32, +0x20 in the teq-eq arm, −0xb; the
r1 ≠ 0 case gives ≤ 20), so the subs is always ≥ 843 and
the ittt-ge return arm always executes — the 5 blocks are
unreachable from this entry and are covered by the main
entry 0x081ca1ac's proof (§3). **Promoted** as a
multi-entry unit (descent floor 0x081ca1ac) at exactly the
reachable set. Seed mining over the standard families
added no case (0 kept), consistent with the proof.

## 2. Harness frame-pointer relativization

Implemented as a compare rule, default OFF, enabled
per-record (the alternative DW named, frame-base alignment,
was not needed):

- `ae2_probe.frame_delta_explains(o, c, cmp_regs)`: returns
  the delta iff sp matches exactly AND every differing
  compared register and every differing aligned non-stack
  memory word has both values inside the stack window and
  differs by exactly that one constant delta; else None.
- `ae2_probe.semantic_check_vma(..., relativize_frame=)`:
  on a case mismatch, an explained case counts as compared;
  the PASS detail records the delta classes used.
- `verify_dn.compare(..., relativize_frame=)`, threaded
  through verify_dn.directed_run and
  verify_dp.directed_run_cap; deltas recorded per corpus.
- Unit checks (synthetic, 9/9): single-register delta,
  identical states, non-window value, two deltas, sp
  mismatch, register+memory same delta, memory other delta,
  stray byte diff, ungated register ignored.
- Regression argument: the rule fires only when the strict
  compare has already failed, so previously passing records
  are untouched by construction; the §1 sweep ran on the
  strict path (the relativized set contains only
  0x08263328).

0x08263328 adjudicated fresh with the rule on: standard
PASS (128 cases; single delta class 0x428 — the function
returns &[sp+0x50], &[sp+0x80], &[sp+0xa0], spacings
0x30/0x20 identical, entry sp 0x20008000), generic 148+96
zero failures unrelativized, bespoke 1 case (DW's
a2==0/a3==0 steering case) zero failures, **blocks 33/33 —
promoted**. (DW's generic case-19 failure does not
reproduce on the current render; the render diff vs the
old generator is confined to this function's IT condition
prefixes, and DW's adjudication of this record predates
its own bx-wrap predicate fix — either way the fresh
evidence above is what the promotion rests on.)

## 3. Proven-unreachable class — three promotions

Programme decision (a) (RESULTS-DW §5) admits promotion at
exactly the proven reachable set. Fresh runs this tranche:

- **0x0829a12c** (span 604): standard PASS, generic 148+96,
  blocks 3/5. Uncovered 0x0829a156 + 0x0829a16e are `b.`
  hang traps behind write/readback/compare checks; under
  the emulator's store-and-return contract the read-back
  always equals the write — unreachable in the model
  (DW's proof). **Promoted.**
- **0x08273894** (span 384): standard PASS, generic 148+96,
  bespoke 7 (the Task DQ corpus, re-run against the
  current post-fix render for unified evidence), blocks
  33/35. Uncovered 0x0827394a + 0x08273950 sit behind the
  a1 == 0x200a gate, but the entry TBB range gate admits
  only a1 ∈ {0x0C002006..0x0C00200A} (DQ's proof).
  **Promoted.**
- **0x081ca1ac** (span 632): standard PASS, generic 148+96,
  bespoke 30 (DR corpus), blocks 40/41. Uncovered
  0x081ca3b2 proven unreachable by DR's predecessor-chain
  proof. **Promoted.**

## 4. Coverage-partial remainder — 40 adjudicated

Method: base ladder fresh per record (standard corpus,
generic corpora), then deterministic seed mining
(verify_dy.py `mine_cases`: the standard families, greedy
set cover, 260-case budget, early stop after 60 barren
cases; kept cases were compared during mining and are
recorded in the adjudication file), then hand steering
where the gates were legible. Full per-record figures in
adjudication-dy.json; the table is generated from it.

Outcomes: 1 promotion, 1 standard-corpus FAIL, 1
INCONCLUSIVE (harness completion), 37 coverage-partial
stays with fresh figures (one of them, 0x08252600, carries
no ledger entry — see below).

- **0x08200e04 PROMOTED** (span 576): mining +1 block
  (28/36); hand-steered bespoke 3 cases closed the rest —
  the r7 == 0 path through 0x08200eca into the counted
  loop at 0x08200f32 (gated on ext_0822002c returning
  exactly 2, else block 0x08200e4c clobbers the compared
  byte; fp modelled 0x41 so the loop count is
  byte[P1+1] = 7) and the byte[P2] < r4 path to
  0x0820103c (P1/P2 = globals at 0x14231f4c/0x14231f50,
  poked to scratch). Standard PASS (109, 19 skipped),
  generic 129+83, blocks 36/36.
- **0x082b506c stays — standard FAIL case 104**: memory
  writes differ on demand page 0x946af000, r0 agrees;
  generic 148+96 zero failures; blocks 24/42. The
  identical failure reproduces with the pre-DY render, so
  it is not an artefact of the §1 fix. Root cause not
  isolated; named next step in its ledger reason.
- **0x081d9428 stays — harness completion class**: the
  original completes in 1/128 standard cases at the 40k
  cap and 0 generic cases at 300k; verdict INCONCLUSIVE,
  coverage 41/75 from the cases that run. Same class as
  0x0827a380's throughput stay.
- **0x08252600 (deep case) stays at 58/158**: standard
  PASS, generic 148+96, bespoke 144 cases zero failures
  (DR rounds 1–2 + a DY round-3 matrix: full dispatch set
  × six found-object content patterns × both byte gates).
  The matrix covered no new blocks — the remaining ~100
  per-message bodies are gated on state the matrix does
  not vary (aux-object fields, message fields beyond
  +1/+4, other callees' returns). Named next step:
  body-by-body gate analysis, one dispatch value at a
  time. (No ledger c_conversion entry; disposition here +
  adjudication file.)
- Seed-mining gains elsewhere: 0x081d8f20 31→34/57,
  0x082e61a4 12→15/44, 0x08295158 8→10/44, 0x082a3b30
  25→26/58, 0x082b3600 27/49 (first adjudication). All
  other records reproduce their DW/base figures exactly.

| addr | span | std | gen | gen2 | extra | blocks | outcome |
|---|---|---|---|---|---|---|---|
| 0x081d8aa8 | 618 | PASS | 148 | 96 | - | 6/34 | stay |
| 0x081d8f20 | 592 | PASS | 148 | 96 | mined 3 | 34/57 | stay |
| 0x081d9428 | 614 | INCONCLUSIVE | 0 | 0 | - | 41/75 | INCONCLUSIVE stay |
| 0x081dce68 | 516 | PASS | 148 | 96 | - | 26/51 | stay |
| 0x081e87d8 | 614 | PASS | 1 | 0 | - | 21/50 | stay |
| 0x081f0f90 | 628 | PASS | 148 | 96 | - | 4/74 | stay |
| 0x081fdd20 | 282 | PASS | 148 | 96 | - | 7/29 | stay |
| 0x081fde74 | 342 | PASS | 148 | 96 | - | 9/35 | stay |
| 0x08200e04 | 576 | PASS | 129 | 83 | bespoke 3 | 36/36 | PROMOTED |
| 0x08201284 | 410 | PASS | 148 | 96 | - | 11/32 | stay |
| 0x0820a0f4 | 586 | PASS | 148 | 96 | - | 6/34 | stay |
| 0x0821a874 | 650 | PASS | 148 | 96 | - | 13/58 | stay |
| 0x0821d7c8 | 392 | PASS | 148 | 96 | - | 13/25 | stay |
| 0x082388a0 | 540 | PASS | 148 | 96 | - | 9/59 | stay |
| 0x08246728 | 614 | PASS | 148 | 96 | - | 21/61 | stay |
| 0x0824d5d4 | 530 | PASS | 148 | 96 | - | 8/35 | stay |
| 0x08252600 | 2668 | PASS | 148 | 96 | bespoke 144 | 58/158 | stay |
| 0x0826c668 | 580 | PASS | 148 | 96 | - | 35/57 | stay |
| 0x082745ac | 456 | PASS | 148 | 96 | - | 3/43 | stay |
| 0x08274788 | 598 | PASS | 148 | 96 | - | 9/36 | stay |
| 0x08274a30 | 392 | PASS | 148 | 96 | - | 11/26 | stay |
| 0x082934ac | 532 | PASS | 148 | 96 | - | 29/43 | stay |
| 0x08295158 | 522 | PASS | 148 | 96 | mined 1 | 10/44 | stay |
| 0x08295798 | 444 | PASS | 148 | 96 | - | 9/36 | stay |
| 0x0829c930 | 654 | PASS | 148 | 96 | - | 25/49 | stay |
| 0x082a386c | 654 | PASS | 148 | 96 | - | 15/46 | stay |
| 0x082a3b30 | 594 | PASS | 148 | 96 | mined 1 | 26/58 | stay |
| 0x082b3600 | 610 | PASS | 148 | 96 | mined 1 | 27/49 | stay |
| 0x082b506c | 646 | FAIL | 148 | 96 | mined 1 | 24/42 | FAIL stay |
| 0x082c5dec | 528 | PASS | 148 | 96 | - | 24/43 | stay |
| 0x082c744c | 556 | PASS | 148 | 96 | - | 20/39 | stay |
| 0x082d1b4c | 560 | PASS | 148 | 96 | - | 26/40 | stay |
| 0x082d9840 | 604 | PASS | 148 | 96 | - | 33/50 | stay |
| 0x082e61a4 | 518 | PASS | 148 | 96 | mined 1 | 15/44 | stay |
| 0x082e87dc | 650 | PASS | 148 | 96 | - | 5/17 | stay |
| 0x082f94c0 | 536 | PASS | 148 | 96 | - | 5/34 | stay |
| 0x08348098 | 550 | PASS | 148 | 96 | - | 8/50 | stay |
| 0x08348554 | 578 | PASS | 148 | 96 | - | 16/49 | stay |
| 0x08350ed4 | 534 | PASS | 148 | 96 | - | 25/52 | stay |
| 0x081ca468 | 578 | PASS | 148 | 96 | - | 10/15 | PROMOTED |

(0x081ca468 appears in the table as item-1 work; its row is
the §1 adjudication. 0x08200e04's row shows the worker
base+mining run; the promotion rests on the hand-steered
run in the adjudication file's replacement entry — blocks
36/36, bespoke 3.)

## 5. Remainder, scoped by class

Census (999): 218 asm + 57 unattempted remain.

- Coverage-partial stays: 156 asm records whose reason
  names coverage (37 refreshed this tranche with exact
  uncovered-block lists in adjudication-dy.json; the rest
  carry DQ/DR/DW figures). Each needs per-record bespoke
  steering; mining alone closes almost none of them — the
  uncovered blocks are gated on constructed state
  (globals, object fields), as 0x08200e04's hand steering
  showed.
- Mechanism stays refreshed this tranche: 0x082b506c
  (standard FAIL, case-104 write divergence to isolate),
  0x081d9428 (harness completion), 0x08252600 (deep case,
  out-of-census row).
- Justified stays (unchanged, do not retry): caller-frame
  fragments ×10, 3 non-returning fatal paths, FP-protocol
  signature 0x08305330, 1 async poll loop, 0x0827a380
  (harness throughput).
- Untouched populations: 57 unattempted census rows;
  S705/S605 promotion tranches; boot-region remainder
  (97 asm of 150, separate ledger); 7 hook-containing
  functions; 9 held Task U functions; 3 Xtensa
  MagicPairing C modules.
- One stale ledger reader remains outside the build path:
  decomp/tools/gen_asm_vma.py:540 still subscripts
  ["functions"] (candidate-generation tool, untouched).

## Tooling changes (both trees, byte-identical)

- cwork/tools/gen_band.py — IT live-flag semantics (§1);
  NAT IT message reworded.
- cwork/tools/ae2_probe.py — frame_delta_explains +
  semantic_check_vma relativize_frame (§2).
- cwork/tools/verify_dn.py — compare relativize_frame,
  threaded through directed_run; frame_deltas_used log.
- cwork/tools/verify_dp.py — directed_run_cap threads the
  flag.
- cwork/tools/verify_dy.py — new: tranche runner (builder
  aggregation, IT scan, seed mining, relativized set,
  DY builders for 0x08200e04 and 0x08252600 round 3).
- cwork/tools/stage_dy.py — new: this tranche's staging.
