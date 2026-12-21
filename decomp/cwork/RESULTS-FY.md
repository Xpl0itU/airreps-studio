# RESULTS-FY — Task FY: the FX r0-divergence class, convicted

Date: 2026-12-21. Population: the 84 band-4 records Task FX
left as unconvicted formed-input divergences. Ledgers
untouched — verdicts in `adjudication-fy.json` (84 rows);
promoted sources staged under `src/app/<band>/` in FG2
layout with FY proof headers naming each record's convicted
shape. The maintainer's personal name appears nowhere in
this task's products.

FX's measurement going in: 68 of 84 differ only in r0 on
the diagnostic case (memory, SP, callee-saved registers
equal); explicitly NOT the FW fragment exit-state shape
(zero matches — Ghidra-confirmed whole functions). Method
per the FW pattern: minimise → single-shape hypothesis →
test across the class → fix at the source → regression
sweep → re-adjudicate.

## 1. The class statement

The 84 are three compare-environment shapes the formed
chain never modelled, plus five individually diagnosed
records. None of the three shapes is a candidate-render
defect; all three are places where the formed chain's
compare environment differed from the environment the
candidate was built for.

1. **Frame-delta shape (71 records).** The compiled
   candidate's frame sits deeper in the stack window than
   the original's (its rendered `_frame` array plus
   prologue), so every stack-frame pointer the function
   returns, stores, or leaves in a register is the same
   pointer translated by one constant delta. Measured on
   each record's first failing case (`tools/fy_classify.py`):
   `ae2_probe.frame_delta_explains` — the std chain's
   Task DY compare rule, with its soundness conditions
   (SP exactly equal; every differing compared register
   and every differing non-stack memory word a
   stack-window pointer on both sides at the one delta) —
   explains 71 of the 84 outright. Deltas cluster at the
   candidate frame-depth offset: 0x410 ×32, 0x418 ×34,
   0x420 ×4, 0x408 ×1. The formed chain (`ft_formed.run_case`)
   compared raw and never applied the DY rule the std
   chain has carried since Task DY. Proof records:
   0x08277cac (orig exit r0 0x20007ff7, cand 0x20007bdf,
   delta 0x418), 0x08205368 / 0x082963fc / 0x0825252c
   (delta 0x410). The shape also covers most of FX's
   memory-diff records (an escaped frame pointer stored
   to memory is a differing memory word at the same
   delta; e.g. 0x083462e8) and the records whose diag
   case agreed but a later case diverged (the failing
   case is frame-shaped too; e.g. 0x081ed944, 0x08201074).
2. **Entry-flag shape (1 record).** 0x081ca9e8 (18 B):
   `bl` to an abstracted callee, then `ite eq` /
   `moveq r0, #1` / `movne r0, #0`. The original consumes
   the APSR before any in-span instruction sets it, so
   under the harness it reads the entry APSR — which is
   Unicorn's reset value 0x40000000, i.e. Z=1 (traced:
   entry APSR 0x40000000 at every in-span instruction;
   the abstracted call leaves flags untouched). The
   candidate render's simulated flags initialise to zero,
   and compiled candidate behaviour is entry-APSR-
   invariant, so the candidate takes the NE arm. Orig
   exit r0 = 1, cand = 0. The reset-Z is a harness
   artefact, not a modelled environment: no caller model
   in the programme enters a function with Z deliberately
   set.
3. **Entry-LR escape shape (7 records).** The function
   stores its entry LR into compared memory (e.g.
   0x08347138: `mov r5, lr; …; str r5, [r4, #-8]`). The
   harness enters both sides with LR = VMA_SENTINEL|1, so
   the original stores 0x70000001; the gen_band render
   initialises its `lr_` model to 0, so the candidate
   stores 0x00000000 (measured word-for-word in the
   memory dumps, `tools/fy_diag2.py`). The programme
   already owns the model for this: the Task FI
   ENTRY_REGS declaration, under which the render seeds
   `lr_` (and r4–r12) from the runner's entry-register
   page whose tenth word is the entry LR. Regenerating
   the 7 candidates with the declaration makes the
   diagnostic case pass strictly on all 7 — including
   0x0824274c, FX's lone candidate-nonreturn record: its
   nonreturn was downstream of the same zero `lr_`, and
   the regenerated candidate returns and passes.

The remaining 5 records are individually diagnosed stays
(§3). No record leaves as bare "divergence".

## 2. The fixes

- **`ft_formed.FRAME_RELATIVIZE`** (default off): when on,
  `run_case` applies `ae2.frame_delta_explains` to a
  strictly-failing case; the case passes iff the DY
  soundness conditions hold in full. Any other difference
  keeps the fail.
- **`ft_formed.ENTRY_APSR`** (default None) +
  **`ae2_probe._run_vma(..., entry_apsr=None)`**: when the
  formed chain declares an entry APSR (FY uses 0), both
  runs are entered with it written to APSR after register
  setup. The `_run_vma` kwarg defaults to None = register
  untouched, so every existing caller (the whole std
  chain) runs the identical code path as before; the
  sweep's A/B control (§4) proves it.
- **ENTRY_REGS regeneration** for the 7 entry-LR records
  (per-record declaration, the FI mechanism unchanged):
  candidates regenerated into `cwork/fy/cand/` with the
  declaration active, adjudicated against those sources
  with the addresses held in `gen_band.ENTRY_REGS` for
  the run. The FY proof headers and payload entries name
  the regenerated source and the FV source it replaces.

## 3. Re-adjudication of the 84 (`tools/fy_readjudicate.py`, FW build fixes + both FY hooks on; promotion bar ≥4 comparable, zero failures, full coverage)

| outcome | n | note |
|---|---|---|
| PROMOTE C-semantic | 59 | 52 frame-shape + 1 entry-flag (0x081ca9e8) + 6 entry-LR (0x0824274c, 0x0833ef0c, 0x08346f84, 0x08347138, 0x083472a4, 0x08362428) |
| PASS, coverage-partial stay | 20 | zero failures, 28–121 comparable cases each; blocks uncovered after steering (steering-reach ceiling, the FX §3 class) — 19 frame-shape + 1 entry-LR (0x0833f2ac, 44 comparable, 3/7 blocks) |
| Individually diagnosed stays | 5 | below |

Shape totals across the 84: frame 71, entry-LR 7,
entry-flag 1, individual 5.

The 5 individually diagnosed stays (full notes in their
payload verdicts):

- **0x081cd740** — candidate-placement clobber of an
  adjacent inline table: `adr`+`ldrd` loads a 64-bit
  constant pair from a table past the census span
  (0x081cd770/0x081cd778); the original reads the image's
  table (exit r0 0x6be367ff = image word 0x6be36800 − 1,
  verified against the image), the 92-byte compiled
  candidate (48-byte span) overwrites that range with its
  own code and reads its own bytes (exit r0 0xd3081eff).
  A placement artefact of candidate length, not a render
  error.
- **0x08237b24** — frame-pointer escape at sub-word
  granularity: the function stores the low byte of its
  frame pointer (sp+8 = 0x20007fb8 → 0xb8) through a
  global pointer into the 0x14000000 window; the
  candidate stores its own frame byte (0xb0). The DY
  rule works on whole words and excludes this by design
  (the neighbouring bytes are seeded window content,
  equal on both sides, so no word-level pointer pair
  exists). Not extended for one record.
- **0x082af7fc** — frame-delta-mediated data read: the
  return value is a byte loaded through an address
  computed from the frame pointer (`add r3, sp, #0x18;
  add.w r4, r3, r4, lsr #1; ldrsb r0, [r4, #-0x14]`)
  into demand-seeded memory; the two sides read
  different seeded bytes (0x7d vs 0x12) because their
  addresses differ by the frame delta. The differing
  value is data, not a pointer; the DY rule does not
  apply and is not extended to data.
- **0x0821ed08** — FV Ghidra-backend candidate defect:
  original exits r0 = 0x03fffff1 (a pool-loaded
  constant), the adapted Ghidra candidate exits
  0x0821e000 (the page base of the function's own
  address — a DAT_/address artefact of the decompile
  render). The defect is in FV's Ghidra candidate, not
  the formed chain.
- **0x082c08c0** — FV Ghidra-backend candidate defect:
  the original's shared exit applies `uxth r0, r4`
  (traced), returning 0x3c00 on the diagnostic case; the
  adapted Ghidra candidate returns the unmasked
  0x30003c00 — its render of the merged exit block
  dropped the uxth.

## 4. Regression sweep (`tools/fy_sweep.py` → `fy-sweep.json`)

- **Verdict refresh:** all 12 Task FT promotions + every
  50th Task FX promotion (29 records — the formed-chain
  promotions whose compare path the FY hooks touch)
  re-adjudicated under the full FY machinery: **41/41
  still promote**. No promoted record's verdict changes.
  (FQ/FR/FS promotions ran on the std chain; the FY hooks
  do not touch its compare path — `ft_formed.run_case` is
  formed-chain only and the `_run_vma` kwarg is opt-in.)
- **ae2 control:** `_run_vma` on 0x08277cac's diagnostic
  case with the `entry_apsr` kwarg absent vs explicitly
  None returns identical results — the kwarg is inert by
  default.
- **ENTRY_REGS control:** rendering the non-declared
  record 0x08277cac with the declared set empty vs
  populated with the 7 FY addresses produces
  byte-identical source — the declaration is consulted by
  address only and changes no other record's candidate.

## 5. Incidents

- **Runtime restarts killed the re-adjudication twice**
  (at 61/84 records checkpointed, and once during the
  sweep's predecessors). Per-record checkpointing
  absorbed both: each relaunch resumed from
  `adjudication-fy-raw.json`, zero records lost — final
  counts re-derive exactly (gate (b)).
- **Gate (a) first run failed on a gate-tool defect, not
  a deliverable defect:** the header-vs-raw regex required
  "formed cases completed" on one line; the FY header
  wraps the phrase across a comment line. The staged
  headers were verified correct by direct read (28 formed
  cases / 6/6 against the raw entry), the regex was fixed
  to allow the wrap, and the gate re-ran green. Recorded
  here so the first red run is not mistaken for a header
  problem.
- **Case-index reproduction subtlety (found during
  minimisation):** the case index seeds the harness's RAM
  windows, so a sweep case only reproduces at its own
  index. 0x082af7fc's failing case (arg1=0x0) passes at
  index 1000 and fails at its true index 1031;
  `tools/fy_diag2.py` reproduces indices exactly via a
  `run_case` call log before drawing any conclusion.

## 6. External generation route — statement

Used nowhere (0 calls). Every record already had FV's
candidate of record; the class was compare-environment
machinery, which candidate search cannot fix.

## §gates — Ship-It gate outcomes (`tools/fy_gates.py`, output `fy-gates-out.json`)

- **(a) Header-vs-raw — PASS.** All 59 promotions checked
  (the mechanisms are new): every staged header's
  comparable-case count and block coverage match
  `adjudication-fy-raw.json`; every payload verify block
  equals its raw entry; no promotion carries a
  fail_detail or partial coverage. 0 problems.
- **(b) Counts re-derived — PASS.** Raw 84 rows = payload
  84 rows; promotions re-derived from the raw file under
  the standing bar = 59 = the payload's 59, exact
  agreement.
- **(c) Staged-source syntax — PASS.** All 59 staged
  sources pass `arm-none-eabi-gcc -fsyntax-only` as a set;
  0 failures.
- **(d) Name-scrub — PASS.** 85 FY product files scanned
  (payload, raw, classify/diag/sweep/gates JSON, tools,
  regenerated candidates, staged sources): the
  maintainer's personal name occurs 0 times.
- **(e) Segment build confinement — PASS, with the
  integration caveat named.** `tools/build_segment.py
  --model 865 --baseline custom` runs clean with the FY
  sources staged in the tree: `confinement_pass: true`,
  all 8,012 diff bytes inside the standing change set.
  The build's promoted set is ledger-driven and FY does
  not touch the ledgers, so the 59 new sources are inert
  for the segment build until the parent integrates
  `adjudication-fy.json` — the post-integration rebuild
  is the parent's check, as with FQ–FX.

**Programme position on the parent's merge of this
payload: S865 = 3,571 + 59 = 3,630 in C of the 11,278
active census (32.2%)** (3,571 = the position after FV +
FX per RESULTS-FX; this population is disjoint from
theirs — it is FX's divergence stay set). The 20
coverage-partial PASS stays join the steering-reach
population; the 5 diagnosed stays are closed as
individually understood, two of them (the Ghidra-backend
pair) being candidate defects of record in FV's Ghidra
renders, not open questions.
