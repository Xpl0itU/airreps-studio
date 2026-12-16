# Task EJ — hand-steering depth work over the coverage-partial remainder + EC's cap-confirmation re-runs

Scope: bespoke steering at DQ–EI depth over the
smallest coverage-partial records (synthesis is
measured-exhausted on residuals, per Task EI §4),
plus the three cap-confirmation re-runs Task EC
owed. Relaxed behavioural-equivalence standard, no
assembly as a resting state, every promotion
individually verified on a fresh run. Baseline at
EI integration: 286 C-byte + 455 C-semantic + 201
asm + 57 unattempted = 999, +4 labelled
out-of-census.

## 1. Item 1 — EC's cap-confirmation re-runs (all three complete)

All three runs finished inside the tranche; every
verdict below rests on a completed run.

- **0x082204f0 — cap artefact CONFIRMED end-to-end.**
  Under verify_ec.py at the declared 3,000,000
  standard cap: standard seeded differential PASS
  (35 cases compared of 128; the original completes
  in those 35 at that cap, all compared identical);
  generic directed corpora 146+56, zero failures;
  block coverage 33/42. No divergence exists at the
  declared cap. Stays coverage-partial; the 9
  uncovered blocks are named in the ledger reason.
- **0x0830603e — cap artefact CONFIRMED end-to-end.**
  Standard PASS at the declared 3,000,000 cap (32
  cases compared of 128, all identical); generic
  36+42, zero failures; block coverage 45/69 on
  this run's corpora (the EA/EB union figure of
  53/69 stands as the coverage record — this run's
  smaller directed corpora reach fewer blocks, a
  corpus-size effect; every compared case is
  clean). Stays coverage-partial.
- **0x08289b0c — the case-107 "divergence" is
  CLOSED as a cap artefact.** At the declared
  600,000 directed cap the generic corpus compares
  113 cases with zero failures: case 107 compares
  identical (the original's hot loop iterates an
  index up to the seeded halfword [obj+2] = 0x3000,
  ~330k instructions; the candidate's gen_dp
  frame-zeroing prologue pushed it past the
  300,000 cap mid-loop, and the partial state
  compared as a divergence). Standard PASS (128
  cases); generic 113+96, zero failures; block
  coverage 47/60 (EA/EB figure 43/60). Stays
  coverage-partial; 13 uncovered blocks named in
  the ledger reason. This was the last member of
  EC's genuine-divergence suspect class — the
  class is now empty: all three were cap
  artefacts.

## 2. Item 2 — hand steering: 7 promotions

Tool: cwork/tools/verify_ej.py — appends to the
verify_ec chain's builders (no earlier corpus
dropped), adds synth-ei/synth-eg cases, EJ hand
corpora below, EI frame-poke conversion for
FP_RECORDS, and one new RELATIVIZE declaration.

- **0x0821d7c8, 13/25 → 25/25.** Every residual
  gate is an entry-register mode or a callee
  return: ext_0821d780 → 2 takes the bmi arm;
  the deep path is driven by the ext_082186b8
  return sequence [0, H, 0, H, H] over a formed
  handle, ext_081ff2dc → 1, ext_08215684 → H;
  the (5,0)-call → 0 reaches the last block with
  r5 == 0. One bespoke case initially FAILED on a
  scratch write: byte-diff root cause — the deep
  path stores, through the handle, an
  sp+0xc-derived pointer live across the
  abstracted ext_08218ca0 call (orig 0x20007fc4
  vs cand 0x20007b9c at [H+0x1c], exactly the
  constant frame delta 0x428). That is the Task
  DY relativization class; the record is
  declared in verify_ej.py's RELATIVIZE set and
  the re-run is fully clean (bespoke 3/3).
- **0x082934ac, 29/43 → 43/43.** Message dispatch
  on byte [r1+6] with sub-code [r1+0xa]: 22 hand
  cases sweep the TBB sub-codes 1..13, the
  type-0x10 sub-codes 2/3, type 0x20 both senses,
  types 0x11/0x40/0x41/0x50/0x74. Two gates are
  local stack slots written by the entry memcpy
  callee (abstracted): halfword [sp+0xa], byte
  [sp+0x14] — formed via the frame-poke model
  (record in FP_RECORDS).
- **0x08274a30, 11/26 → 26/26.** The last four
  parameters are CALLER stack arguments ([SP0],
  [SP0+4], [SP0+8], byte [SP0+0xc]), formed
  through the frame-poke caller region (record
  added to FP_RECORDS): arg6/arg7 non-null open
  their byte-load blocks; byte [arg5+4] swept
  0..5 closes the config arm incl. the default
  exit.
- **0x082d1b4c, 26/40 → 40/40.** Record parser:
  formed handle from ext_082d0d34; the [H] == 0
  arm reads the global 0x14242dcc ([G+0x38]
  poked to a formed object, [G+0x80] and
  [obj+5] & 0xf0 selecting the arm); the
  [H] == 1 arm is steered by [H+0xf] bit 0 (the
  lsls #0x1f sign test — one case corrected from
  0x80 to 0x81 on gate re-audit), [H+0xfc],
  trailer byte and [r6+2].
- **0x082b3600, 39/49 → 49/49.** All 10 residuals
  in the type-0x1b message arm ([M] == 1,
  [M+1] == 0x1b): state global 0x14242404 poked
  to a formed state; ext_082d2ac4 returning a
  handle vs 0 selects the arm; the arithmetic
  arm's three outcomes formed by
  ([state+0x94], [H2+2]) = (4,4) / (2,4) / (2,5).
- **0x082c744c, 20/39 → 39/39.** TBH dispatch
  (table read from the image); struct pointer in
  the RAM cell 0x14242dcc poked to a formed
  struct; 10 hand cases drive every residual
  case body (case 0 callee/byte gates both
  senses, cases 2/7/8/9/10/11/12).
- **0x082d9840, 36/50 → 50/50.** Sysram
  global-state handler (base 0x04025b98):
  [base+0x2ac] NULL returns at once, starving
  the seeded corpora. Formed current object +
  dispatch byte steered over types 0x22 / 6 /
  0x1c (mode byte 0x14244d3a = 9/4/7) / 0x14
  fall-through into the [base+0x2e0]/[base+0x2e4]
  mismatch arm.

## 3. Slice re-adjudication (13 stays) + 10 not re-run

The remaining slice records were re-adjudicated
fresh under verify_ej.py (all standard PASS, zero
failures in every corpus); stay reasons updated
with the fresh figures: 0x081fdd20 7/29,
0x081fde74 9/35, 0x08201284 11/32, 0x08295798
9/36, 0x082745ac 3/43, 0x081dce68 26/51,
0x082c5dec 24/43, 0x0824d5d4 8/35, 0x08350ed4
25/52, 0x08348098 8/50, 0x08348554 16/49.
Two figures read lower than the EA/EB ledger
figures — 0x082e61a4 12/44 and 0x08295158 8/44 —
because the EA/EB adjudications additionally ran
a 1-case seed-mined corpus, not re-run here; the
union figures (15/44, 10/44) stand as the
coverage records and both ledger reasons say so.
No compared case failed anywhere.

**Not re-adjudicated (10 records):** 0x082f94c0,
0x082388a0, 0x0826c668, 0x0820a0f4, 0x081d8f20,
0x082a3b30, 0x08274788, 0x081e87d8, 0x08246728,
0x081f0f90. From 04:15 a sibling tranche's
six-shard probe held ~4.4 GB of the 8 GB box;
verify runs for the heavier records were
OOM-killed (exit 137) across repeated retries
(0x082f94c0 and 0x082388a0 exhausted 3 tries
each in two separate batches). Their prior
(EA/EI) stay texts stand unchanged; no EJ
verdict rests on an unfinished run. The runs
are plain re-runs of verify_ej.py once memory
frees — no analysis is owed for them.

Process notes: (a) the verify tools need
PYTHONPATH=/home/hatch/.local/lib/python3.12/
site-packages (unicorn/capstone live in the user
site-packages; the shell runs as root) — the
first confirmation batch died on this and was
relaunched; (b) run_unit regenerates the dp
candidate files: the 24 run records' dp files
differ from HEAD only in the frame-zeroing loop
bound spelling (`1024` vs `sizeof(_frame)`);
the staged promotion bodies are byte-identical
to the candidates the fresh EJ runs verified.

## 4. Totals

Promotions: 7 (all C-semantic).
**286 C-byte + 462 C-semantic + 194 asm + 57
unattempted = 999** in-census; raw ledger
C-semantic forms 492 including the +4 labelled
out-of-census records and the identified/bounded
tiers. Ledger record-diff vs HEAD: exactly 23
records, c_conversion only; ledgers byte-identical
across both trees; promoted sources identical
across both trees.

## 5. Remainder, by class

- Coverage-partial steering remainder: ~140
  records (147 at EI close, −7 promoted here).
  The 13 EJ stays are the smallest of the slice;
  their residuals are the same deep-state /
  loop-provenance hand-steering class. The 10
  not-re-run slice records (§3) rejoin this
  class at their EA/EI figures.
- The three cap-confirmed records (§1) stay in
  this class at 33/42, 45/69 (union 53/69),
  47/60, with per-block steering as the named
  next step; the genuine-divergence suspect
  class is empty.
- Justified-stay classes unchanged from EG/EI:
  caller-frame fragments ×10, 3 non-returning
  fatal paths, 0x08305330 FP-protocol, 1 async
  poll loop, 0x0827a380 throughput.
- S705/S605 promotion tranches (Task EF batches),
  boot-region remainder (97 asm of 150), the 7
  hook-containing functions, the 9 held Task U
  functions, the three Xtensa MagicPairing C
  modules, CM audit leftovers — untouched by
  this tranche, as scoped.
