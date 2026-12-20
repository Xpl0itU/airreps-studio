# RESULTS — Task FQ: S865 band 1 continuation (full-census programme)

Date: 2026-12-19/20. Tree: fork-rewrite, `decomp/`. Generation:
local only for the first part of the run; the maintainer's
2026-12-19 delegation ruling arrived mid-task — §6 states where
the external route was and was not used. The maintainer's
personal name appears nowhere in this task's products.

## 1. Band 1 closes: 501 of 574 rows in C

| outcome | rows |
|---|---|
| PROMOTE C-semantic (Task FP, already merged) | 40 |
| PROMOTE C-semantic (Task FQ, this payload) | 461 |
| STAY asm | 73 |
| **total** | **574** |

FQ's 461 = 456 verify_band confirmations (full 128-case
extended PASS + full block coverage) + 5 steering confirmations
(§2.4). Every FQ promotion is staged at
`src/app/<band>/app_fn_<addr>.c` with an FG2-form proof header
and passed an arm-none-eabi syntax check. The payload is
`adjudication-fq.json` (FP shape; promotions carry `source`).

Census position after the parent merges this payload: S865
stands at **1,381 functions in C of the 11,650-row census
(11.9 %)**, up from 920 (7.9 %) before FQ. Band 1's own stratum
(574 rows) closes at 87.3 % in C.

The 73 stays, by class (fresh FQ figures in every payload
entry):

| class | rows | disposition |
|---|---|---|
| no-comparable-cases | 42 | the original faults / never returns on all synthetic inputs; formed-input ceiling (§4) |
| non-function | 12 | data decoded as code; band-X dissolution candidates (§4) |
| divergence | 8 | candidate diverges on seeded cases, unconvicted |
| fragment | 6 | mid-function fragments; band-X unit work |
| coverage-partial | 5 | extended PASS, arms unreached even after steering (§2.4) |

No record remains in the "coverage adjudication pending"
state FP left: all 198 pending winners were adjudicated —
197 confirmed (the steering-confirmed among them included),
1 coverage-partial stay (§2.4) — and 0x081ccc78, one of
FP's raw-checkpoint downgrades, was re-probed under a
convicted generator fix (§2.2) and confirmed. The 274
unprocessed rows went probe → adjudication in one pass, as
tasked.

## 2. Convictions

### 2.1 Pool-relocation harness class — CONVICTED, fixed, swept

FP's two big probe-stay classes were one harness shape.
`pipeline.py:semantic_check` relocates code to 0x10000000 and
zero-fills past the census span, so a literal-pool word
OUTSIDE the span reads as 0 for the original while the
candidate materialises the true constant: false FAIL.
Census of the classes: 31/31 r0-address records and 19/20
register records carry a PC-relative pool target outside
their span (the 20th is the fragment 0x081ca49a, §4).
Direct-VMA re-runs of sampled records PASS.

Fix (`ae2_probe.py`, mechanism-scoped): `_pool_outside_span`
capstone scan; on a pipeline FAIL with a pool word outside
the span, the faithful VMA runner's verdict decides —
mirroring the existing INCONCLUSIVE-retry structure. Sweep:
all 51 class members re-probed → **50 C-semantic winners**,
all 50 later verify-confirmed. The same fix fired inside the
remaining-274 pass (72 pool-class stays there → 38 winners
on re-probe; the rest are §4 classes).

### 2.2 Nat register-shift generator defect — CONVICTED, fixed

0x081ccc78's extended-FAIL (32-case PASS, 128-case FAIL),
minimised: at r0=2 the original shifts by a table-loaded
byte value 198; ARM register-specified shifts use the low
BYTE of the shift register and yield 0 (lsl/lsr) for amounts
≥ 32, but gen_band's Nat backend rendered them masked to 5
bits (`<< (v & 31u)`) — a wrong result instead of 0. The
defect sat in the Nat lsl/lsr/asr register forms only
(operand-register shifts elsewhere raise Unsupported;
memory shifts are immediate-only). Fixed in place with
guarded ternary forms matching the architecture. The Sim
candidate for 0x081ccc78 is correct and now carries the
record: re-probed C-semantic, verify-confirmed. Census:
exactly 1 band-1 Nat winner carried the defective render
(0x081ccc78 itself); a precise-pattern grep over the
promoted `src/` tree finds 0 occurrences (loose `& 31u`
hits are ror renders, where masking is correct); the
S705/S605 batch trees carry none either.

### 2.3 FP observation tier — BUILT (the EK/FP refusal class)

The 4 no-candidate records of the FP sample are VFP float
functions returning in s0 (`vmov`/`vcvt`/`vldr`/`vmul`/`bx
lr`), which the probe could not observe at all: Sim refuses
FP arithmetic without a declaration, Nat crashes, and
neither runner compared FP state. Built under the
established discipline (mechanism-checked, per-record,
declared in the PASS text):

- `fp_probe.py`: the generator's own FP refusal is the
  declaration evidence; declared records join
  `gen_band.FP_HARD` and are stamped `fp_hard`.
- `ae2_probe`: the VMA runner captures s0; `observe_s0`
  compares it bit-exact.
- probe + verify compile FP_HARD records hard-float behind
  the Task FI mechanism check (no __aeabi FP libcalls + VFP
  arithmetic present, else the option is void) and gate
  them on VMA+s0 only (the pipeline runner observes no FP
  state; its PASS would be vacuous).
- Candidates: Sim renders model FP in integer locals, so
  their architectural s0 stays 0 and they FAIL the new gate
  — correctly. Hand-written natural C candidates (the FP
  hand route) PASS all 4 and are verify-confirmed.
  Negative control: the same candidate with the pool
  constant +1 ULP FAILs on s0 at case 1 — the gate bites.

Pool constants of record: 0x08242f74 → 0x3D79DB23,
0x08242f8c → 0x3E79DB23, 0x08242fa4 → 0x408C0000,
0x08242fbc → 0x428C0000.

### 2.4 Steering treatment for coverage-partials

`tools/fq_steer.py`: from the extended-PASS state, a directed
grid (argument registers swept over small values × scratch
bases, one- and two-register variations, seeded random pairs)
searches for cases that complete on the original and hit
each uncovered block; every found case is strict-compared
orig-vs-cand with no completion models. Applied to all 10
coverage-partials (2 FP downgrades + 8 FQ downgrades):

- **Confirmed (5):** 0x081cc090 (12/12; carries the
  span-extension `size_correction`: census 24 B, adjudicated
  span 54 B — the census extent truncates the TBB jump
  table), 0x081cfd7c (9/9; the arm needs r1==1 ∧ r0==0,
  which the standard sweep never co-varies), 0x082547d4,
  0x0835f164, 0x08364400.
- **Stay (5):** 0x0825d024 (3/6), 0x0827e08a (4/5),
  0x082d0ab0 (3/4), 0x082d0b84 (4/5), 0x082e5fbc (3/4) —
  extended PASS, but no completing case exists in the
  register-value grid for the remaining arms; the reaching
  conditions are likely memory-content-dependent. Named
  ceiling in each payload entry.

### 2.5 The "win" memory-write class — mislabel resolved

FP's 1 memory-write stay (0x081f081e) and 2 more in the
remaining 274 (0x082eb2a6, 0x082eb2e2) are not the FI
generator class: all three are mid-function fragments
ending in a branch out of span (minimised by disassembly
inspection). The win-window divergence is the enclosing
body executing past the fragment in the original. They sit
in the fragment class (§4) with per-record notes.

## 3. The remaining 274 rows

Probed in two shards (171 C-semantic / 103 asm before
corrective passes), then the corrective census ran under
the fixed tools: 72 pool-class stays re-probed (38 winners),
11 no-candidate + 1 Nat-defective winner regenerated
(3 winners: 0x082e6dd4, 0x082e6dec, 0x082af5a8). Every
winner went to verify in the same pass — no new pending
backlog. The 9 regenerated stays that produced no candidate
are non-functions (§4), confirmed by direct backend-refusal
inspection (undecodable spans; NEON/coprocessor/bkpt
shapes; no prologue/epilogue pairing).

## 4. What remains in band 1, and why

- **42 no-comparable-cases.** The seeded generator's
  synthetic inputs never let the original return. These
  functions' contracts need formed inputs (valid pointers
  to formed structures, state machines primed) — the
  band-4 formed-input problem, not a band-1 defect. They
  stay with the ceiling named.
- **12 non-functions + 6 fragments.** Census false
  positives of the heuristic tier, exactly as FP §1.4
  predicted for the tail: data regions decoded as code
  (12) and basic-block fragments of larger functions whose
  branch targets leave the census span (6, each verified
  by disassembly). Both classes close as band-X
  dissolution/unit-adjudication work, not conversion work.
- **8 divergences.** Candidates exist and diverge on
  seeded cases (register/memory classes, incl. the
  0x082c0928/2e/34/3a alternate-entry cluster, whose r4
  divergence is the shared-body continuation shape).
  Unconvicted at FQ; they stay with probe figures.
- **5 coverage-partials.** §2.4: extended PASS, arms
  unreached by both the standard sweep and directed
  steering.

## 5. Process notes (for the next tranche)

- The verify phase ran ~464 records at ~150 s/record over
  2–3 shards (RAM-bound, per the standing constraint).
  Background verify processes were killed twice by session
  reaping; verify_band's per-record checkpointing absorbed
  both events. One relaunch overlapped a still-living
  writer and 8 entries were re-adjudicated from
  checkpoints — no verdict was lost or altered (final
  counts re-derived from the raw files at assembly).
- Measured FQ rates for planning: probe ≈ 25 s/record;
  pool re-probe ≈ 35 s/record (VMA-decisive path); verify
  ≈ 150 s/record/process, ~75 s/record effective at
  2 shards; steering ≈ 60–200 s/record.

## 6. External generation route — statement

The maintainer's ruling (2026-12-19: the conversion work
"isn't a sensitive task, so it can be delegated to other
models") arrived mid-task and permits the EH route
(OpenCode/9Router, free-first minimal attempts, paid
burn-down fallback) for candidate generation, firmware
binaries never leaving the box. **It was used nowhere in
band 1, because local resolution closed the
generation-bound set first:** the only genuinely
generation-bound records were the 4 VFP functions (closed
by the FP observation tier + hand candidates, §2.3) and
the 12 regeneration rows (3 winners locally; 9 are
non-functions — there is nothing to generate for a data
region). The two big stay classes were never
candidate-search problems at all: they were a harness
relocation artefact and a generator rendering defect,
and the fixes (§2.1, §2.2) produced 51 winners no external
candidate route could have produced, since any candidate —
local or external — would have failed the same broken
gate. Yield comparison: external 0 calls / 0 candidates;
local fixes + hand route 55 winners from the convicted
classes. The route remains available for band 2+, where
the binding constraint may actually be candidate search.

## 7. Band 2 stood up

`population-fq-band2.json`: the band-1 rule applied
mechanically to the current ledger (unattempted; leaf; no
calls; 32 ≤ size < 128; extent does not overlap the next
census entry) → **598 rows** (confirmed 90 / probable 459 /
heuristic 49; 364 with literal pools). Reconciliation with
FP's stratum count: the unattempted self-contained
32–127 B stratum is 765 rows; 167 of them are
overlaps-next rows, which per FP §2.1 are adjudicated
inside the band that reaches them — band 2's work list is
therefore 598 + the 167 extent-adjudication rows.

## 8. Files

- `adjudication-fq.json` — 574 rows (501 PROMOTE / 73 STAY).
- `src/app/<band>/app_fn_<addr>.c` — 461 staged FQ sources.
- `population-fq-band2.json` — band 2 population (598).
- Raw evidence: `results-fq-grand.json` (574 probe
  entries), `results-fq-{classes,hand,78,negctl}.json`,
  `results-fq-band1-{c,d}.json`, `results-fq-rest-{pool,
  regen}.json`, `adjudication-fq-raw-{a,b,c}.json`,
  `adjudication-fq-steer.json`.
- Tools: new `fq_reprobe.py`, `fq_probe_manifest.py`,
  `fq_steer.py`, `fq_assemble.py`; fixed in place
  `ae2_probe.py` (pool retry; s0 observation),
  `gen_band.py` (Nat register-shift semantics; FP_HARD
  registry), `fp_probe.py` (FP declaration retry),
  `verify_band.py` (FP_HARD routing + s0 gate).
