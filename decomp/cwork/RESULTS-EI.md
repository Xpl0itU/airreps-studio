# Task EI — frame-poke + entry-formation harness models, then synthesis+hand steering over EG's stays

Date: 2026-12-16. Baseline (EG integration, HEAD aba776f):
286 C-byte + 451 C-semantic + 205 asm + 57 unattempted = 999,
plus 4 explicitly-labelled out-of-census C-semantic records.

**Result: 4 promotions. New totals: 286 C-byte + 455
C-semantic + 201 asm + 57 unattempted = 999** (raw ledger
C-semantic forms 485, including the identified/bounded
tier and the 4 out-of-census records). Ledger record-diff
is confined to the `c_conversion` field of exactly 27
records (4 promotions + 23 stay-reason updates); ledgers
byte-identical across the fork and work trees.

## 1. Item 1 — the frame-poke harness model (0x0824e3c8 closed)

EG's finding: steering state formed in a LOCAL stack
buffer (the byte at the original's [sp+0x34]) was
unrepresentable for the candidate, whose locals are a
private zero-initialised `_frame` array.

Model (`cwork/tools/frame_poke.py`, wired into
`verify_dn.dn_run` and `verify_dp.dn_run_cap`, both
default-off; no existing case carries the key, so no
other record's path changes):

- A case may declare `frame_pokes`: {frame_offset:
  bytes}. Offsets use the render model's own mapping —
  original stack address A ↔ frame offset
  FRAME_PAD + (A − SP0), SP0 = 0x20008000. Offsets
  below FRAME_PAD are the function's own frame;
  offsets at/above FRAME_PAD are caller memory.
- The original side receives the pokes at the
  corresponding absolute stack addresses (merged into
  its ordinary pokes).
- The candidate side applies them to its `_frame`
  immediately AFTER its entry zeroing completes and
  BEFORE the first body instruction executes
  (`FramePoker` Unicorn hooks: the zero run is
  detected as ≥64 consecutive ascending single-byte
  zero writes; probe-verified on 0x0824e3c8: exactly
  1,024 writes starting at SP0−0x820 = 0x200077e0).
  Applying them earlier would be erased by the
  zeroing; applying them later would falsify the
  state the body reads first.
- Declared in the case and in the promotion proof,
  like the other environment models (callee stubs,
  environment call/advance models).

Adjudication of 0x0824e3c8: 18/38 → **34/38 on the
model alone** (all 17 synthesis cases compare clean,
zero failures; the 15 formerly-excluded formed-local
cases now count as evidence). Two hand-built cases
closed 3 more blocks (34/38 → 37/38); the record is
adjudicated under the declared frame-pointer
relativization rule (Task DY class; hand case A's
return value is a stack-derived pointer differing by
the constant frame delta 0x420). The one remaining
block, 0x0824e5f6, is **proven unreachable** (the beq
at 0x0824e51c needs r7 == 0; the ite at
0x0824e510..514 assigns r7 = 2 or 1 unconditionally,
nothing between writes r7, the one intervening call
is harness-abstracted and AAPCS-preserves r7, and
there is no fall-through into the block). **Promoted
at the proven reachable set, 37/38.**

Regression gate: the wiring is additive and
default-off; two already-promoted records that use
directed corpora were re-run through the patched
runners (0x08200e04: 36/36 PASS; 0x081d9428: 75/75
PASS) — verdicts unchanged. gen_band was not touched
in this tranche.

## 2. Item 2 — 0x082e87dc: the "entry-flag" attribution was wrong

EG recorded the 6 residual blocks as gated on entry
APSR state. Audit refutes it: no residual gate
consumes entry flags — the first flag-affecting
instruction in the span is the `orrs` at 0x082e87fe,
inside the span. The gates consume **caller stack
arguments**: the entry `push.w` (9 registers) + `sub
0x54` place the loads at [sp+0x78..0x90] onto caller
memory at [entry_sp+0x00..0x18] — exactly the
frame-poke model's caller-memory region. Three
hand-built cases (one gate initially misread: the
0x082e88a8 gate compares register r3 against [sp+8],
both `ldrsh` loads from caller memory; corrected by
trace) close all 6 residuals. **Promoted, 17/17.**
No entry-flag model was needed; the named unblock is
withdrawn.

## 3. Item 3 — 0x081d8aa8: solver provenance loss, not an unsatisfiable edge

The synthesiser's "unsatisfiable" edge at 0x081d8aec
was a provenance loss: it constant-folded entry r1
through its valid-object seed. The real entry gate
chain is entry-register state throughout (r1 ≤ 3,
r2 ∈ {1,2}, r3 bit 7 clear). A 12-case hand sweep
over that chain plus 7 targeted cases forming a RAM
record table (0x1420a14e, stride 6 — byte0/byte4/
byte5/halfword+2 gates; the 0x081d8ca6 halfword reads
are the table's own +2 slots, r8 = the table base,
watch-verified) closed all 19 downstream blocks.
**Promoted, 34/34** (bespoke 22 cases, zero
failures).

## 4. Item 4 — synthesis-first pass over the slice (24 records)

Steering synthesis (budget 260/record, run_synth_ei.py,
corpora in cwork/synth-ei/) over the EG residual sets
of the 24 smallest EG stays, then fresh adjudication
of every record with the combined synth-ei + synth-eg
corpora (verify_ei.py):

- Synthesis yield on the residual sets: **1 new block**
  (0x0827590c, 26/55 → 27/55). The EG residuals are
  precisely the synthesiser's named ceiling classes
  (loop-head provenance, two-level dereferences,
  demand-page values); a second pass over them adds
  almost nothing. Field measurement, cumulative:
  EG 133 reached / 117 adjudicated on fresh territory
  vs EI 1/1 on EG's residuals — synthesis is a
  first-pass tool, not a residual tool.
- Hand steering closed one further record:
  **0x08278ce0, 37/40 → 40/40, promoted** (entry-gate
  analysis named by EG: the loop-count cell and the
  0x08278f2a comparison cell are the same word; one
  formed iteration satisfies both residuals).
- The other 22 records re-adjudicated at exactly
  their EG figures, all standard PASS, zero failures
  in every corpus; stay reasons updated with the
  fresh EI evidence.
- Process note: EI's first slice pass briefly showed
  depressed block counts on 10 records — root cause
  was in verify_ei.py itself (an empty synth-ei file
  shadowed the record's synth-eg corpus). Fixed by
  combining both dirs' cases; the re-run reproduces
  EG's figures exactly. No verdict was affected (the
  depressed runs were never staged).

## 5. Remainder, by class

- Coverage-partial steering remainder: ~147 records,
  of which the 23 EI stays are the smallest; their
  residuals are hand-steering work (deep-state /
  loop-provenance gates), not synthesis work.
- Justified-stay classes unchanged from EG: caller-
  frame fragments ×10, 3 non-returning fatal paths,
  0x08305330 FP-protocol signature, 1 async poll
  loop, 0x0827a380 throughput.
- S705/S605 promotion tranches (Task EF batches),
  boot-region remainder (97 asm of 150), the 7
  hook-containing functions, the 9 held Task U
  functions, the three Xtensa MagicPairing C modules,
  CM audit leftovers — untouched by this tranche,
  as scoped.
