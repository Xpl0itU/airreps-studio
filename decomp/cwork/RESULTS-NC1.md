# RESULTS-NC1 — Programme NC Stage 1: C conversion of the 34 asm AUDIO records

Date: 2026-12-29. Base: origin/main 6a70439e5 (headline at base 7,331 in
C of 11,228). Population: the 34 asm records of the NC0 audio census
(`nc/nc-audio-census.json`). Two batches: NC1-A (21 coverage-partial
records, branch nc1a tip 45c28b696) and NC1-B (13 special-mechanism
records, branch nc1b tip 5ba9fce09), integrated by the coordinator
(payloads `adjudication-nc1a.json` + `adjudication-nc1b.json`, merge
script `nc/nc1_integrate.py`).

## Daemon discipline (both batches)

Daemon built in each worktree via `tools/ae2run/build.sh`; the iv4-wt
binary was never used. Where the GV admission path failed
environmentally under box load (PGO stall / parity-sample candidates
living only in the main checkout), each batch pinned a private copy of
its own worktree-built daemon (A: md5 b6b4e55f…; B: md5 c05477e1…) via
AE2RUN_BIN + AE2RUN_HOST_OFF — the MF/MU-B remedy — and cross-validated
before gating: LN smoke controls reproduced exactly (0x0827f430 →
coverage-partial, 93 comparable, 11/12, joint 5; 0x08346a0c →
C-semantic, 56 comparable, 7/7, joint 3). Daemon adjudication only; no
Python adjudication anywhere.

## Counts (34 attempted)

| outcome | n |
|---|---|
| converted (PROMOTE C-semantic) | **7** |
| improved (more blocks, still partial) | 2 |
| unchanged, figures refreshed | 22 |
| coverage-worse (corrected figure below standing) | 1 |
| comparable-worse (coverage held, fewer comparable) | 1 |
| FAIL restated with new mechanism | 1 |
| **total** | **34** |

Zero FAIL verdicts against candidates in batch A; zero ERRORs in either
final tally (transient load ERRORs deleted and re-run, LN precedent).

**Converted (7):** 0x081d895c (CONTROL, 16/29 → 29/29, 113 comparable),
0x0828e460 (CONTROL, 5/12 → 12/12, 109 comparable), 0x0828f5bc
(CONTROL, 9/12 → 12/12, 95 comparable), 0x081d0004 / 0x081d003c /
0x081d00fc (DSP-IPC FV trio, 36 comparable each, 4/4), 0x0825dc38
(CONTROL, 35 comparable, 1/1).

**Improved:** 0x0822600c (51/81 → 62/81), 0x082350fc (10/35 → 16/35,
non-return shown to be original-side on the formed corpus).

**Worse, reported plainly:** 0x082fbfb0 (ANC-MIC) — the HB standing
34/37 measures 32/37 on the current chain (agreeing with GU's own
earlier measurement); STAY restatement, nothing forced. 0x08289b0c —
coverage holds 18/60, comparable 78 → 61; STAY.

## Mechanism verdicts (batch B)

- **FV trio — environment artefact, PROVEN.** The Ghidra candidates
  render the pool load as a double dereference; GCC emits a base+offset
  load whose literal pool word is overlaid by the candidate's own blob,
  so the candidate reads its own flash instead of the MMIO page. The
  gen_band sim candidates of record render the MMIO address directly
  and pass the full gate → PROMOTE on those. Full write-up:
  RESULTS-NC1B §2.
- **CCNI ISR 0x081d0074 — HE conviction reproduced.** Candidate faults
  after `blx r3` into its own oversized blob; purely environmental
  placement asymmetry, gate does not pass as-is, no promotion forced.
  Named fix remains paired per-case indirect-call modelling.
- **0x081d92f8 (audio-init) — blocker nailed.** Not entry-state
  derivation: the DSP-ready poll needs a stateful callee-return
  SEQUENCE from 0x08309770 (2 then 3) that the single-value call model
  cannot express. 206/206 original non-return stands explained.
- **RACE slices** (0x081f915c/76/ec): generator refuses `ldr pc`
  jump-table spans (sim "load into r15"); slice entries' states
  underivable (original faults / non-returns on all 206 formed entry
  states). Regenerated candidates byte-identical to standing.
- **0x082f85f8 (OUTPUT)** — FR non-return gone (21 pass), but one joint
  FAIL remains (callee-saved r4 model asymmetry on the bhi exit) and
  coverage 2/5; STAY restated with the new mechanism.
- **0x08289248 / 0x082ff52c** — generator-support refusals refreshed
  (`ldr pc` class; s-register mov-sp provenance class).

Batch A's remaining uncovered blocks sit in the previously diagnosed
classes (no-operand gates on callee returns / fixed-address seeded
memory); a traced worked example (0x0823710c) shows no entry-state
invariant proves any arm dead, so no UNREACHABLE ARM variant was
claimed anywhere in Stage 1. Nothing was forced.

## Integration verification (coordinator)

- Sample check ≥10%: 5 payload rows (0x081d895c, 0x0828e460,
  0x082fbfb0, 0x081d0004, 0x081d0074) re-read against the batches' raw
  checkpoint files — all figures match (0x081d0004's payload figures
  are the sim-candidate run in nc1b-fvsim-raw.json; the Ghidra run's
  FAIL is the artefact the mechanism write-up convicts).
- Record-diff: exactly the 34 payload rows changed, `c_conversion`
  field only; no dissolved row touched; no STAY overwrote a C row
  (all 34 were asm at base; 0 of the 34 had been touched by other
  programmes since 8e3cd0234 — verified by ledger diff).
- Staged sources: the 7 PROMOTE candidates staged at
  `decomp/src/app/<page>/app_fn_<addr>.c` with LN-shape proof headers;
  all 7 pass `arm-none-eabi-gcc -fsyntax-only` (cortex-m4) as a set.
- Confinement: `build_segment.py --model 865 --baseline custom` →
  `"confinement_pass": true`, 8,012 diff bytes inside the change set,
  0 outside (standing figures, segment sha 3996c307… unmoved).
- Headline recount: **7,331 → 7,338 in C of 11,228** (+7).
- Audio set standings now: 135 = 107 C-semantic, 1 C-byte, 27 asm.
- Name scrub: 0 over payloads, RESULTS files, staged sources, and the
  ledger diff.

## Residue for later stages

27 audio records remain asm, every one with a named mechanism above
(sequence-valued call model, paired indirect-call modelling, `ldr pc`
generator support, slice-entry seeding, no-operand gate classes). They
are chain/tooling blockers, not evidence gaps in the records
themselves; Stage 2 ports the 108 in C and Stage 3's bug hunt takes
the r4-model asymmetry (0x082f85f8) as a named lead.
