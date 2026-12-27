# RESULTS-HO — boot-region tranche 5: the fragment families + extent splits

Task HO, 2026-12-27. Boot track only (separate ledger
`decomp/ledger-bootregion.json`; the main census ledger is
untouched). Per-row records:
`decomp/cwork/results-bootregion-ho.json`. Working files:
`decomp/cwork/boot-ho/`.

## Headline

**+44 rows converted. Running total: 9 C-byte + 103
C-semantic = 112 in C of 154; 42 remain asm.**

The denominator moved 150 → 154: the two recorded extent
splits were executed (0x080065f4 → 2 pieces, 0x0800b16c →
3 pieces) plus one further split of the 0x08006692 piece at
the routine boundary 0x080067e0. All splits are byte-neutral
(`bootregion_build.py --verify` PASS after each).

Of the 82 asm rows at tranche start: 73 were in scope, 8
were the out-of-scope set (parser 0x08006ba8, sysram dispatch
0x080045e0, MMIO poll 0x0800bb28, GPT poll 0x0800c008,
busy-wait 0x0800b5e8, trampoline 0x08003048, stub+table
0x08008c80, callee-cleanup 0x08008a2a), and 0x08008a28 was
blocked by the out-of-scope 0x08008a2a body it presets.
Outcome: **44 rows promoted** (42 of the 73 in-scope rows
plus 2 of the 4 new split rows) and **34 stay records**
(31 in-scope rows, the blocked 0x08008a28, and 2 new split
pieces), each with per-row evidence in the ledger.

## The shared-body rule (as applied)

A fragment family sharing one body is converted as ONE unit
at the whole parent extent. Every recorded entry point is
proven as an entry (the probe driven per entry, each entry's
cases kept separate in the proof record); coverage is
accounted over the union body. No fragment is promoted on
another entry's proof alone; an entry whose cases fail stays
asm without blocking siblings.

Grouping: CFG closure per asm extent over the probe baseline
(capstone descent, BL not followed, TBB via the probe's
bounded parse); families are the connected components of asm
extents under intra-routine flow, with out-of-scope extents
as boundary nodes. **56 families cover the 74 in-scope asm
rows** (73 scope rows + the 0x08005e64-boundary soft-float
cluster counted once). Entry rule: an extent is an entry if
it has call/pointer/entry evidence, or a prologue start not
reachable by fall-through from a sibling member; the 7
entry-flag consumers (0x080031b0, 0x08004a44, 0x080084b6,
0x0800ac72, 0x0800b6be, 0x0800b84e, 0x0800ba4e) are members
by definition (entered with live flags set by the preceding
fragment) and are covered by their head entries' union
coverage.

Probe support added (backwards-compatible):
`semantic_check_nonleaf(..., entry=, cand_addr=, cand_entry=)`
drives one entry over a unit span; coverage records gain
`hit_addrs` for union accounting; directed cases key on the
entry.

## Promotions (44 rows)

Unit families (head entry + members in parentheses):

- 0x080031a0 (+0x080031b0) — 104 cases, 5/5 blocks.
- 0x08004a3e (+0x08004a44) — 106 cases, 13/13, directed
  cases for the 0x08000000 adjust arm and the planted
  table walk.
- 0x080084b4 (+0x080084b6) — 32 comparable cases, directed
  size-0x18 arm.
- 0x0800ac70 (+0x0800ac72) — 105 cases, directed mode-5
  gate arm.
- 0x0800b6bc (+0x0800b6be) — 109 cases, directed index/op
  arms incl. the table scan.
- 0x0800b84c, 0x0800b8c0 (+0x0800b84e) — head 106 cases,
  15/15. 0x0800b8c0 lands on union coverage: its own
  differential agrees on all 105 cases; the arms outside
  its reachable set are proven unreachable from it (it
  enters the body only by the tail branch with r0 == 0x36
  fixed) and are covered by the head's proof.
- 0x0800ba4c (+0x0800ba4e) — 106 cases, directed arms.
- 0x0800a3d0, 0x0800a400 — both entries 104 cases, full
  coverage; the family's flow into the out-of-scope
  busy-wait is a stubbed call, symmetric on both sides.
- 0x0800b684, 0x0800b686 — preset-entry pair, both 104
  cases full coverage.
- Soft-float cluster 0x080060dc, 0x080060e6, 0x08006106,
  0x08006152, 0x0800616c, 0x0800617c — entries into the
  shared body inside the promoted head 0x08005e64's extent.
  Each entry's differential agrees on all cases (174/114
  incl. directed float specials). The blocks no entry
  covers are the body's double-precision arms, covered by
  the head's Task CN proof (41/41) and unreachable from
  these entries under their entry-state invariants
  (r1 == 0 at the body join; preset exponent base in r4).
  This is the one place the union-coverage clause does
  real work; it is stated in each row's proof text.
- 0x0800326c — preset entry of the promoted 0x0800326e;
  114 cases, full coverage, directed hex-digit arm.
- 0x08008b1c — preset entry of the promoted 0x08008b28;
  36 comparable cases, full coverage.

Singles (own-extent proofs): 0x0800304e (AAPCS compare;
the leaf runner's r1 divergence was scratch residue),
0x0800402c, 0x0800406c, 0x08004ea0, 0x08005118,
0x0800533c, 0x08005954, 0x08005d64, 0x08005d96,
0x080086b4, 0x080087e0, 0x08008880, 0x08004db2,
0x0800b910. Several needed directed cases (planted flags,
steered callee returns, planted argument structs), now
recorded in the probe.

Splits: 0x080065f4 proper (158 B, __truncdfsf2) — 109
cases, full coverage. Row 0x08006692 (entries 0x08006694,
0x0800669c, 0x080066a0 — the __addsf3 family) — all three
entries PASS (195/195/174 cases) after directed float
specials incl. the saturation arm. Row 0x080067e0
(conversion stubs into the promoted 0x08006834 body) —
entries 0x080067e0, 0x08006800, 0x08006808, 0x08006824,
0x0800682c all PASS; block 0x08006818 is a continuation of
the 0x08006800/0x08006808 routines (fall-through with r3
preset), covered by their proofs — as a putative entry it
diverges on entry-r3 bits, confirming it is not callable.

0x080031fc's second routine (the HN open question): the
extent evidence supports an entry at 0x08003216 (complete
routine, bx lr exit, pool-based; the 0x08003214 bx lr is a
2-byte return stub between the routines). Proven as an
entry (104 cases, full coverage); its source is appended
to `boot_080031fc.c`. The row was already C-semantic; its
conversion is now complete over the whole extent.

## Stays (34 rows, evidence in the ledger)

- **Candidate/generator divergences (4):** the
  double-precision family 0x080061d0 (r0 divergence),
  0x08006424 (r0 divergence; adc/sbc/rrx carry chains) and
  the residue pair 0x080063ac / 0x08006592 (semantics agree;
  the originals leave computed residue in callee-saved r5,
  which a compiled C candidate cannot reproduce under the
  gated AAPCS compare).
- **Data extents (5):** 0x08008bc4, 0x08008bc6,
  0x08008c08, 0x08008d3c, 0x08008e62 — undecodable bytes
  inside the extents; not adjudicable as code under the
  track's evidence rules.
- **Parser-entangled (2):** 0x080068b0, 0x080068e0 — the
  generated descent reaches data at 0x08006c90 inside the
  out-of-scope parser extent; deferred to the parser
  tranche.
- **Startup (2):** 0x08003000 (loads SP, never returns),
  0x08003044 (self-call hang).
- **Harness-limit (3):** 0x08008564, 0x08004c54 (arms
  gated on caller-stack / callee-filled buffer bytes the
  candidate-side frame model cannot be steered into;
  differentials agree on all seeded cases), 0x08004fe8
  (21/23; 0x0800508c proven unreachable by the r5
  invariant, recorded; 0x080050c8 unsteered).
- **Coverage-partial multi-routine extents (10):**
  0x08004a9c, 0x080032fc, 0x08003720, 0x080053bc,
  0x08005564, 0x08005658, 0x08005780, 0x08005984 —
  differentials agree on every case; per-entry family
  treatment deferred. Plus 0x08004d80 / 0x08004d98
  (1 comparable case each; planted-table families
  needed).
- **Split pieces, magic-gated (3):** 0x0800b16c,
  0x0800b1ac, 0x0800b358 — seeded inputs hang in the
  entry assert (object magic pair); directed valid-object
  cases complete and agree (2 comparable) but cover only
  entry blocks. The split itself stands.
- **Non-completion under the stub model (3):**
  0x08004ce0, 0x0800a40c (candidates do not return where
  originals complete), 0x0800b8d4, 0x0800c140
  (0 comparable; poll/timer class) — counted as 4 rows:
  0x08004ce0, 0x0800a40c, 0x0800b8d4, 0x0800c140.
- **Blocked by an out-of-scope body (1):** 0x08008a28,
  preset entry of the unpromotable 0x08008a2a body.

## Tooling changes (with regressions)

- `bootregion_probe.py`: per-entry proof form (above);
  ~90 directed cases for the HO entries (float specials,
  planted tables/objects, callee steering); `cfg_blocks`
  now treats `ldr pc, [sp, ...]` as a return (the stacked-LR
  epilogue form) instead of an incomplete CFG — the five
  wrapper rows (0x0800402c, 0x0800406c, 0x08005118,
  0x08005954, 0x08005d64, 0x08005d96 — six with 0x080086b4's
  sibling form) were full-agreement but unprovable before
  it. Regression: the HN pair (0x08003110, 0x0800a360)
  re-probed after the change, both still C-semantic PASS.
- `gen_band.py`: `umlal`/`smlal`/`umaal` long
  multiply-accumulate emission (was `Unsupported: alu
  arity`); needed by the fp cluster's candidates. The two
  r0-divergent fp stays above may partly live here — named
  suspects in their ledger records, not chased further in
  this tranche.

## §gates

(a) Promotion proofs re-derived from the shipped sources:
every promoted entry was re-probed from its final
`decomp/src/boot/` file (44 entries: 37 direct PASS,
7 landings on the stated union-coverage basis — 0x0800b8c0
and the six soft-float entries). (b) Counts re-derived
from the ledger after integration: C-byte 9, C-semantic
103, asm 42, total 154. (c) Shipped sources compile as a
set under gcc13@-Os (the final re-probe compiles each
unit file whole). (d) Name scrub: 0 hits across the new
sources, records and this file. (e) `bootregion_build.py
--verify` **PASS** after integration (byte-identical to
the corrected re-capture and to the reconstruction);
emulator bootregion tests **3/3 PASS**.
