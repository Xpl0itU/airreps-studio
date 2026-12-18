# RESULTS-FC — Task FC: the coverage-partial tail FA2 left
at the head of the class

All work in `verify_ej.py` in place; no new runner. Every
figure below is a fresh full-chain run from this tranche
(std PASS, gen + gen2 generic corpora, bespoke corpus)
with zero failures unless stated. No candidate defect was
found anywhere in FC: every chased gate resolved into a
steering gap or a corrected misread (the d180 pool word,
§2). Payload: `adjudication-fc.json` (7 entries). The
ledger was not touched.

## 1. Fresh baselines (all FA figures reproduced)

| record | FA best-known unc | FC fresh baseline | chain |
|---|---|---|---|
| 0x0824ff04 | 95 | 26/124 (unc 98) | std PASS, 148+96, bespoke 5 (CQ) |
| 0x081e8c34 | 85 | 14/99 (unc 85) | std PASS, 148+96, bespoke 0 |
| 0x0823e4c0 | 77 | 7/84 (unc 77) | std PASS, 148+96, bespoke 0 |
| 0x08289610 | 72 | 18/90 (unc 72) | std PASS, 79+66, bespoke 0 |
| 0x0826d85c | 60 | 16/76 (unc 60) | std PASS, 148+96, bespoke 0 |
| 0x082cd9a0 | 53 | 9/62 (unc 53) | std PASS, 148+96, bespoke 0 |

0x0824ff04's fresh generic baseline (26/124) sits 3 blocks
below its FA best-known complement (29/124): the best-known
figure rested on the CQ corpus's band-era replay, and the
current chain's 5 CQ cases land 3 blocks short of it (the
callee-treatment shortfall class named since EV). The
other five records reproduce exactly. 0x08289610's reduced
generic counts (79 + 66 compared) are its recorded
behaviour since Task ES.

Incidents, no verdicts lost: two of FC's four chain
attempts on 0x08289610 and one steering_synth run
(0x081e8c34) died on intermittent Unicorn segfaults (the
Task ES incident class); every affected record was re-run
to a completed, consistent verdict. One service restart
wiped /tmp scratch mid-run; baselines already recorded
were unaffected and later logs were kept under ~/fc-logs.

## 2. 0x0826d180 — PROMOTED under the dead-arm gate (94/95)

The brief's experiment, run: entry 0's table callback
(0x0826bad5) intercepted under the FB indirect-call model
(`vdz.INDIRECT_CALL["0x0826d180"] = 0x0826bad4`, registered
in verify_ej beside the other records' registrations) by
one new HAND case (seed 79410, a clone of FA's walk case
79408 declaring `"indirect_call": [0x03fffff2]`).

One correction to the record first: FA's entry named the
magic as 0x060417ab. The compare at 0x0826d604 loads the
pool word at 0x0826d6e0, which reads **0x03fffff2** off the
image; 0x060417ab is the neighbouring pool word at
0x0826d6e4. FC trace evidence (trace_run on the original):
the model fires with either declared value (mechanism
check passes, no violation), and only 0x03fffff2 reaches
block 0x0826d60a. With it, the full chain compares clean
— the candidate's own function-pointer call passes the
mechanism check and follows the same magic-gated path —
so the block is honestly covered, not papered over.

Result: **94/95, zero failures** (std PASS; gen 148 +
gen2 96; bespoke 20). The one uncovered block,
0x0826d5e6, is proven dead by FA's recorded invariant
(it executes only when a matched entry's callback word
is zero; the 71-entry table census at 0x0832bdd0 contains
no zero callback word). The record therefore promotes
under the maintainer's 2026-12-18 dead-arm gate — gate
text verbatim in the staged proof header, dead arm
reproduced as unreachable C with an
`/* UNREACHABLE ARM -- block 0x0826d5e6 */` banner.
Staged source `decomp/src/unassigned/func_0826d180__
0826d180.c` is code-identical to the proven candidate
modulo comments (comment-stripped diff clean) and
`arm-none-eabi-gcc -fsyntax-only` clean.

## 3. The six queue records after FC steering

steering_synth ran on all six (corpora in synth-ei/):
0x082cd9a0 2 cases, 0x0826d85c 10 cases, 0x0824ff04 11
cases; 0 cases for 0x08289610 and 0x0823e4c0; no corpus
for 0x081e8c34 (segfault, §1). FC HAND builders were
added in place for the two dispatch-shaped records.

- **0x0824ff04 — 55/124** (unc 95 → 69). Synth +11
  (37/124); the FC HAND sweep +18: the 17-opcode TBH
  entry sweep with formed entry pointers (r0 out-struct,
  r2, r3 code pointer in scratch), plus opcode 2 swept
  over the second-level halfword codes the compare chain
  at 0x0824ff72.. discriminates (probe-verified on the
  original via trace_run before the corpus was written).
  Ceiling: the residual 69 blocks sit inside arms gated
  on per-arm callee-return choreography and formed
  callee-written state beyond the entry formation — the
  class FA closed record-by-record on the sibling
  dispatchers (0x082fdc7c took 217 HAND cases).
- **0x082cd9a0 — 41/62** (unc 53 → 21). Synth +5
  (14/62); FC selector cases +27: the 0x40 arm formed
  (record = r1 + [r1]h, out = r2 + [r2]h, [record+8] in
  {1,2} × [record+9] counts) and the 0x87 arm formed
  (SYSRAM context fields at 0x14242dcc +0x38/+0x64/+0x68
  poked to formed scratch objects, +0x50 byte variants).
  Ceiling: the residual 21 blocks are the 0x40 arm's
  inner per-entry loop arms and the 0x41 arm's table
  walk (0x082cda6c onward), which read records formed
  through the walk's own callee calls — per-occurrence
  callee modelling (ext_082d05f8 / ext_082d17e0 return
  choreography).
- **0x0826d85c — 26/76** (unc 60 → 50). Synth only:
  10 cases / 25 hit blocks, +10 net. Ceiling: residuals
  behind unknown-provenance gates (the EI-named residual
  class: deep formed-state / callee-write provenance).
- **0x081e8c34 — 14/99** (unc 85, unchanged). No synth
  corpus (segfault, §1), no HAND builder attempted.
  Ceiling unchanged from Task ES: unknown-provenance
  class; needs per-block hand formation.
- **0x0823e4c0 — 7/84** (unc 77, unchanged). Synth 0
  cases. Ceiling unchanged from Task ES.
- **0x08289610 — 18/90** (unc 72, unchanged). Synth 0
  cases. Ceiling unchanged; the record additionally
  carries the intermittent-segfault note in its payload
  entry.

All six stay asm (coverage-partial) except as noted;
every stay's payload verdict carries its fresh figure
and named ceiling. Zero failures on every completed run.

## 4. Port-closing statement (updated from RESULTS-FA §5)

On parent merge of `adjudication-fc.json`:

- **S865: 816 in C / 183 asm of 999** (was 815 / 184 at
  FA2 close): FC +1 promotion (0x0826d180, under the
  dead-arm gate). No proven-dead blocks remain in the
  asm population (d180's one dead block converted with
  the record).
- The coverage-partial class's best-known uncovered sum
  moves **996 → 926** (−70), itemised: 0x0824ff04
  95 → 69 (−26), 0x082cd9a0 53 → 21 (−32), 0x0826d85c
  60 → 50 (−10), 0x0826d180 2 → 0 (−2, converted);
  0x081e8c34 (85), 0x0823e4c0 (77), 0x08289610 (72)
  unchanged.
- What remains of the coverage-partial tail, by
  best-known uncovered: 0x081e8c34 (85), 0x0823e4c0
  (77), 0x08289610 (72), 0x0824ff04 (69), 0x0826d85c
  (50), 0x08248a44 (35, the case-39 saved-LR ceiling —
  not steering), 0x082cd9a0 (21), then the small-figure
  tail FA §5 lists (0x08364ea8 14, 0x082c648c 11,
  0x082f59d4 10, 0x08306904 9, and below) — plus EW's
  justified stays, the 38 closed no-extent fragment
  rows, and the small held populations (boot-region
  remainder, hook-containing and Task U holds),
  unchanged in kind.
- The three records FC could not move (0x081e8c34,
  0x0823e4c0, 0x08289610) share the unknown-provenance
  ceiling: their gates were not reached by synthesis,
  mining, or the generic corpora, and closing them is
  per-block hand formation work of the FA kind, not a
  new mechanism. 0x0824ff04 and 0x082cd9a0 are part-way
  down that same road (their dispatch layers are now
  covered; the callee-choreography layers remain).

## 5. Files

- Model code, in place: `decomp/cwork/tools/verify_ej.py`
  (FC HAND builders `_cases_0824ff04` — 17-opcode sweep
  + opcode-2 code sweep — and `_cases_082cd9a0` —
  selector formations; the 0x0826d180 FC case inside
  `_cases_0826d180` + its `vdz.INDIRECT_CALL`
  registration). No other runner touched;
  `decomp/ledger.json` untouched.
- Synth corpora: `decomp/cwork/synth-ei/0x0824ff04.json`,
  `0x0826d85c.json`, `0x082cd9a0.json` (loaded by the
  chain's synth dirs; the two zero-case synth outputs
  were removed as noise).
- Staged source: `decomp/src/unassigned/
  func_0826d180__0826d180.c` (dead-arm gate header +
  banner; comment-stripped diff vs the proven candidate
  clean; syntax check clean).
- Payload: `decomp/cwork/adjudication-fc.json` (7
  entries, composed verdicts, `source` on the
  promotion).
