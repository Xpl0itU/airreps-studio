# RESULTS-EE — parallel C-conversion tranche (disjoint slice)

Task EE, 2026-12-15. Work tree fork-rewrite @ c658650. The ledger
was NOT edited (Task EC owns it this round); verdicts live in
`decomp/cwork/adjudication-ee.json`, promotions carry the full
`c_conversion` record content there for the parent's mechanical
merge. Tooling: `decomp/cwork/tools/verify_ee.py` (new file;
wraps verify_dz.run_unit, registers EE bespoke builders).
Every verdict below is from a fresh verify_ee run in this
tranche.

## Slice

The 30 smallest coverage-partial asm records not in
adjudication-ea.json's 33 entries and not EC's named items
(0x08289b0c, 0x082204f0, 0x0830603e, 0x082f50a0, 0x08297810,
0x0824c12c, 0x0828fb28), spans 604–698. 0x0827a380 (the named
throughput justified stay) was deliberately skipped.

## Yield: 4 promotions

Programme baseline 286 C-byte + 441 C-semantic + 215 asm + 57
unattempted = 999. This tranche: **+4 C-semantic** (→ 445 if
merged as adjudicated), 26 stays, 0 failures of the
standard/generic ladder anywhere in the slice.

| record | span | before | after | bespoke |
|---|---|---|---|---|
| 0x082df6c8 | 664 | 35/44 | **44/44** | 3 cases |
| 0x08202988 | 666 | 31/44 | **44/44** | 6 cases |
| 0x082b7028 | 692 | 40/54 | **54/54** | 7 cases |
| 0x082824b0 | 696 | 34/41 | **40/41 + 1 proven unreachable** | 1 case |

Sources staged in `decomp/src/unassigned/` with proof headers.

- **0x082824b0** — promoted at the proven-reachable set
  (0x08273894 / 0x081ca3b2 precedent): the one uncovered block
  0x08282624 is the fall-through between the paired branches
  at 0x0828261a (cmp r3, r2; bhs → 0x08282690; blo →
  0x08282634); the conditions partition all values, so the
  block is compiler-dead. The bespoke case (level byte
  0x142416F8 == 4 + fake heap chain, via the function's own
  literal slots) covers the live tail 2568/265a/26b8/26d0/
  26f4/2702.
- **0x082df6c8** — two-table walk; bespoke steering through
  the function's literal slots: first-table double mismatch
  drives the cleanup chain (f7a2/f7b6/f7de/f7e4/f7f6), clean
  first table + flagged second-table entry drives the tail
  chain (f870/f882) into the release sequence (f8d4/f900).
  One builder bug found and fixed en route: the flag byte's
  literal sits at the ldr instruction 0x082df8b0, not at the
  deref 0x082df8b2.
- **0x08202988** — feature-init chain; every gate is a callee
  return, modelled per call in order; both mode arms
  (a2 == 1, a2 == 2) covered.
- **0x082b7028** — TBH state machine (0x082b506c family);
  states 0/1/2/4/6 steered with per-call callee models and
  literal-slot flag bytes/objects.

## Stays with bespoke attempts (2)

- **0x082eca14 — 21/23, bespoke FAIL (real divergence, not a
  steering miss).** The 5-case corpus (stack-arg gates +
  0x82ec7f4 per-call models) reaches the target region in
  the original; case A then diverges: final r0 differs
  (orig returns the argD pointer, cand 0), memory writes
  identical on every probed variant (as-is / no-model /
  [7,7]), r1/r3/r12 knock-on diffs. Remaining blocks
  0x082ecc56/0x082ecc58 (the cbe2 compare outcomes) were
  never compared — case A fails first. Named unblock:
  per-call trace of 0x82ec7f4 consumption orig vs cand
  (model misalignment vs genuine candidate divergence),
  then first-divergence diff.
- **0x081e80fc — 19/24, bespoke DIVERGENCE (candidate
  non-terminating loop).** Descriptor steering (callee
  0x81e85e0 writes model at r3) drives the original
  through phase 2 (822e/8246/824e/82be/82c6/8312 hit;
  orig returns in 1,644 insns, loop head ×11); the
  candidate burns the full 300k-insn trace cap in a hot
  cycle through its own 0x81e8114/0x81e8354 and never
  returns. Two steering hypotheses were tested and
  eliminated (descriptor write at r3+24 for candidate
  frame geometry — its reads are in fact at r3+6..;
  writes restricted to the first call). Named unblock:
  candidate frame-slot audit — the [sp+0x24] loop-cursor
  reload at 0x081e822a against the phase-2 frame stores
  in the generated candidate (frame-mapping class).

## Base-ladder stays (24)

All std PASS (128 cases) + generic directed 148+96 compared,
zero failures, on fresh EE runs. Coverage (fresh; DY/DZ prior
in parentheses where it differs):

0x081d8aa8 6/34 · 0x081e87d8 21/50 · 0x081ec670 12/61 ·
0x081f0f90 4/74 · 0x081fab14 4/69 · 0x08210bcc 33/54 ·
0x0821a874 13/58 · 0x0823e0a8 11/45 · 0x08246728 21/61 ·
0x0824e3c8 14/38 · 0x0826bfb0 34/58 · 0x08290670 13/41
(DZ 18/41 incl. 2 mined) · 0x0829c930 25/49 · 0x082a386c
15/46 · 0x082aa388 9/45 · 0x082b3600 25/49 (DY 27/49 incl.
1 mined; EC's fresh run also 25/49) · 0x082c1650 21/39 ·
0x082c61cc 25/42 · 0x082ca640 33/55 (DZ 36/55 incl. 2
mined) · 0x082d9840 33/50 · 0x082e87dc 5/17 · 0x082f4b30
30/88 · 0x083540dc 25/64 · 0x0835c668 21/52.

Every other fresh figure reproduces the DY/DZ figure
exactly. Each stay entry in adjudication-ee.json carries
its uncovered block list and the named unblock (per-record
bespoke steering corpus — the technique that closed four
records here — or seed mining).

## Slice remainder by class

- Promoted: 4 (3 at full coverage, 1 at proven-reachable).
- Bespoke-attempted, candidate-side divergence: 2
  (0x082eca14 return-value divergence on the steered long
  path; 0x081e80fc non-terminating phase-2 loop) — both
  join the programme's genuine-divergence class with a
  named next step each.
- Coverage-partial, base ladder only: 24 — gates are
  callee-return/state conditions the base ladder does not
  form; no failures anywhere.
- Nothing in the slice failed the standard or generic
  ladder; no record was left unrun.
