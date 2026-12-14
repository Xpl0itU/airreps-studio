# Task CQ — stk seeds + constraint propagation, and the ≥512 B band

Date: 2026-12-14. Worker: `decomp/cwork/tools/cp_recovery.py`
(CP machinery + CQ additions), driver `cq_driver.py`, staging
`stage_cq.py`. All work in the snapshot copy; nothing pushed.

## Headline

- Machinery: both CP-recommended additions built — the **stk
  seed family** and **channel-sharing constraint propagation
  with conflict-directed backjumping** — plus raised search
  caps, a strengthened Phase D differential, and a Unicorn
  error guard (below).
- Band (221 functions ≥512 B, the last unattempted band of
  the 999): **18 C-semantic, 0 C-byte, 203 asm.**
  - 6 confirmed by verify_band's extended adjudication alone;
  - 12 recovered by the CQ machinery (of 195 attempted);
  - 143 CQ stays on coverage, 38 on steered differential
    FAIL, 2 on worker error (OOM, root-caused below);
  - 20 never got a candidate (generator skips).
- CP residuals re-tested (5): **none promoted** under the
  strengthened, reproducible configuration — see the
  residuals section; one earlier apparent recovery was a
  case-selection artefact and its candidate FAILS the
  strengthened differential.
- **Programme totals vs the 999: 150 C-byte + 227
  C-semantic + 255 asm + 367 unattempted** (counted from
  `decomp/ledger.json` after staging; the 367 are exactly
  the <32 B residue). CQ moved C-semantic 209 → 227 and
  closed the ≥512 B band: 0 unattempted remain at ≥512 B.

## 1. The stk seed family

`cp_recovery.py`, ObjAI + SeedLayout:

- ObjAI no longer skips `('stk',)`-rooted accesses. SP's
  displacement from its entry value is tracked through
  push/pop/stmdb/ldmia/vpush/vpop (`_sp_shift`) and SP
  arithmetic, so every stack-relative access resolves to an
  entry-SP offset (frame fields sit at negative offsets,
  e.g. the `[sp,#0x2f]` slot after `push.w {9 regs}` +
  `sub sp,#0x34` records as field −41).
- SeedLayout materialises the frame object **in place at
  the harness's fixed entry SP** (`VMA_STACK + 0x8000`),
  fill spanning the negative offsets, clamped to the stack
  window; stack slots holding pointers become links to
  synthesised child objects, so locals pointing at
  heap-shaped structures are steerable like argument
  objects. Seed construction is recorded per function in
  the result's `seeds` field, like the other families.
- Validation on CP's named stk residual 0x08219828: the
  stk fields are now recorded and seeded (CP's blocker
  note "field of unseedable root ('stk',)" is gone). The
  function still stays — correctly: its three uncovered
  blocks sit behind a byte at `[sp,#0x2f]` that the
  function zeroes and a **callee then writes through the
  pointer argument** (`add.w r0, sp, #0x2f; bl …`). No
  initial-memory value survives the function's own store,
  so the gate is the steered-callee model's inability to
  express callee stores through pointer arguments — the
  same model class as 0x08275c98's documented special
  case, not a seed-family gap.

## 2. Propagation, backjumping, caps

- `propagate()`: arc consistency over each path's per-edge
  options before the search — an option dies when a channel
  value it demands (arg register / poke address+size / seed
  field) is one no option of another edge sharing that
  channel can agree with; self-contradictory options are
  dropped too. Soundness unchanged: `assemble()` still
  validates every combination tried.
- `assemble()` now returns the conflicting edge pair;
  `attempt_path` backjumps to the later conflicting edge
  (resetting deeper choices) instead of stepping the
  odometer chronologically through combinations that all
  contain the same conflicting pair.
- Band totals across 195 functions: **24,054 options
  pruned, 26,901 assemble conflicts, 26,818 backjumps**,
  65,625 coverage runs. On 0x0829598c propagation proved
  the last block's first path jointly inconsistent without
  a single run (verdict unchanged: stay).
- Caps are CLI parameters (`--paths 6 --pathlen 30
  --max-iter 200 --budget 1400` for this band; defaults
  still reproduce CP).

## 3. Two discipline hardenings found by the re-tests

- **Seed plans are primary differential cases now.** First
  CQ re-tests of 0x08274a30 disagreed between worker runs:
  one promoted it on contributing/identity cases while
  another run's top-up reached a seed case (cl2, seq fill)
  on which orig and candidate diverge (r0 0x03FFFFF1 vs
  0x63). Root cause: the seed plans were only top-up
  filler in Phase D, so case selection decided the
  verdict; search order also varies per process through
  Python hash randomisation over abstract-value sets.
  Fixes: every seed shape Phase S uses (chain lengths
  2/3/1 × zero/seq fills × 4 base cases) is now always in
  the primary differential set, and `cq_driver.py` pins
  `PYTHONHASHSEED=0` in the worker environment. Under the
  strengthened, reproducible configuration 0x08274a30's
  verdict is **stays asm: steered differential FAIL**
  (reproduced twice, identical diverging case) and
  0x0827cd28's is **stays asm: coverage incomplete**
  (1 block, 1,282 runs, 38 compared cases clean).
- **Unicorn error guard.** A poke/seed write to an address
  the harness does not map raised `UcError` out of
  `run_steered` and killed the worker (0x0830603e). Such a
  run now yields no coverage / an unusable diff case and
  is recorded in the result's `run_errors`; the function
  then adjudicates normally (0x0830603e: stays, coverage,
  8 recorded run errors).
- Process note: an early staging of the two residuals was
  made from a premature background-run report and was
  **reverted in full** (ledger records restored from the
  pre-staging snapshot, staged sources removed) before the
  authoritative re-runs above. Final staging was verified
  by ledger diff population (exactly the 221 band
  addresses).

## 4. CP residual re-tests (all stay asm)

| function | CQ verdict | note |
|---|---|---|
| 0x08219828 | coverage incomplete (3 blocks) | stk seeds work; true blocker is a callee store through a pointer argument (§1) |
| 0x08274a30 | **steered differential FAIL** | seed cl2 seq case: orig r0=0x03FFFFF1, cand r0=0x00000063 — candidate genuinely diverges on a seed-shaped input |
| 0x0827cd28 | coverage incomplete (1 block) | 1,282 runs under pinned hash seed; the block's joint assignment was not found within caps |
| 0x0829598c | coverage incomplete (1 block) | propagation proved path 1 jointly inconsistent; remaining paths exhausted |
| 0x08275c98 | coverage incomplete (1 block) | documented special case (intervening-callee rewrite); not forced, unchanged |

Ledger: all five keep form asm; a `cq_recovery` sub-record
was added to each (verdict, runs, diff, stats).

## 5. Generator extensions (gen_band SIM renderer)

The ≥512 B band initially skipped 73/221 functions.
Renderer cases added: ADDW/SUBW (wide-immediate add/sub),
SMULxy/SMLAxy halfword multiplies, SMULWx, UMULL/SMULL
long multiplies, UXTAH/SXTAH, standalone ROR. Skips fell
73 → 20; candidates 150 → 203 (201 SIM + 2 NAT). The
remaining 20 skips: operand kind ×6, UDF arity ×2, mov
into sp ×2, LDMDB ×2, SMLAWx ×2, predicated sp-changing
×1, sp-relative register index ×1, VFP (VCVT/VMOV) ×3,
UXTAB ×1. Every generated candidate still faces the full
ladder + adjudication discipline; a wrong rendering fails
differentials and stays asm.

## 6. Band pipeline and yield

Pipeline: `gen_band` (203 candidates, 20 skipped) →
`ae2_probe` ladder in 4 size-balanced shards (164
C-semantic tier, 37 asm tier, 0 C-byte — the byte tier
stays collapsed at this size, as in tranches 2–3) →
`verify_band` extended adjudication of the 164
(6 confirmed, 153 coverage downgrades, 4 extended
differential FAIL, 1 inconclusive) → CQ recovery over the
195 non-confirmed (baselines: adjudication
blocks_uncovered; for the 37 ladder-asm functions,
`cq_baseline.py` over verify_band's own case set;
0x083011c0's baseline is all-348-blocks because the
coverage runner segfaults on it — conservative
direction).

CQ recoveries (12), all full coverage + steered
differential agreement, no frame-address caveats:
0x081d20bc (39 cases), 0x081d235c (39), 0x081d4efc (40),
0x0822c6c4 (21), 0x08243cdc (50), 0x08263b64 (38),
0x082694a4 (38; baseline already full — recovered on the
strengthened differential), 0x0826b1f0 (40), 0x082c462c
(43), 0x082c6f90 (43), 0x082c7780 (45), 0x082e4de0 (41).

Stays (203):
- 20 generator skips (above).
- 143 coverage-incomplete after CQ (median 25 blocks
  still uncovered; only 5 are 1-block stays, 17 are ≤3 —
  at 30–350 blocks per function the conjunction search
  over up-to-6 paths × 200 iterations is the binding
  constraint, not single-edge solvability).
- 38 steered differential FAILs — candidates that diverge
  under steered/seed inputs (incl. 0x0824c12c, which
  verify_band's extended differential also failed; the
  other three verify-FAIL functions stayed on coverage /
  worker grounds — no cross-check conflict arose).
- 2 worker errors: 0x082f5fc4, 0x08302f88 — worker
  OOM-killed at ~4.5 GB peak RSS; root cause measured:
  ObjAI/SeedLayout complete in 37 MB, the blowup is in
  steered runs whose demand-mapping follows wild-write
  paths without a memory bound. No verdict reached; stays
  asm on worker grounds. (Bounding the runner's mapped
  memory is steer_recovery work; changing it mid-band
  would have moved the evidence basis for the other 193.)

Cost: ladder ≈ 25 min wall (4 shards + NAT, incl. one
restart after an `llvm-nm` PATH miss — cprobe's gcc entry
uses a bare `llvm-nm`; shards relaunched with the LLVM-ET
bin dir on PATH); verify_band ≈ 2.7 h wall across three
resumed runs; CQ recovery 65,625 coverage runs across 4
shards ≈ 3.4 h wall (several service restarts; drivers
resume per function). Baselines: 37 functions × 128 runs.

## 7. Files

- Tools: `cwork/tools/cp_recovery.py` (stk family,
  propagation/backjumping, caps, Phase D strengthening,
  UcError guard), `cwork/tools/cq_driver.py` (new),
  `cwork/tools/cq_baseline.py` (new), `cwork/tools/
  stage_cq.py` (new; stage_band adapted), `cwork/tools/
  gen_band.py` (renderer extensions).
- Records: `cwork/results-band4.json`,
  `cwork/adjudication-band4.json`,
  `cwork/baseline-uncovered-band4.json` (+ `-asm`),
  `cwork/adjudication-cq-band4.json` (195),
  `cwork/adjudication-cq-residuals.json` (5),
  `cwork/cq-list-band4.json`, `cwork/staged-cq.json`,
  band inputs/logs under `cwork/band4/`.
- Sources: 18 staged under `decomp/src/unassigned/`
  (listed in `cwork/staged-cq.json`).
- Ledger: `decomp/ledger.json` — diff population verified
  to be exactly the 221 band addresses, plus
  `cq_recovery` sub-records on the 5 re-tested CP
  residuals (form unchanged).
