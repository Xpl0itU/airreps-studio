# RESULTS-CX — Freebuff residue batch 2 proof gate + batch-1 directed re-run (2026-12-14)

Population: the 245 Freebuff-generated candidates for the <32 B
unattempted residue (batch 2; candidates copied to
`cwork/residue2/`, manifest `cwork/residue2-manifest.json`, scratch
origin `~/workspace/freebuff-scratch/residue-batch2/`), plus one
directed re-run of batch 1's 0x0825c4bc. Candidates treated as
untrusted external output: nothing promoted without the programme
ladder.

Ladder (identical to Task CV): `ae2_probe.py` byte-compare across
GCC 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 clang ×
-Os/-O2/-O1/-O0, then the pipeline semantic check → `verify_band.py`
adjudication for **every** non-C-byte candidate (132 of 245;
128-case VMA differential on AAPCS-observable state + basic-block
coverage over the coverage case set). Records:
`results-residue2-chunk{0..4}.json` (probe),
`results-residue2-full.json` (merged), `adjudication-residue2.json`
(merged from the three verify shards `-a`/`-b`/`-c`),
`dispositions-residue2.json`, `staged-cx.json`; staging tools
`tools/stage_cx.py` and `tools/stage_cx_rerun.py`; directed re-run
tool `tools/verify_cx_directed.py`, record
`adjudication-cx-0825c4bc.json`.

## Outcome — batch 2 (245)

| Tier | Count |
|---|---|
| C-byte | 113 |
| C-semantic (verify_band-confirmed) | 112 |
| stays asm (reason recorded) | 20 |
| **total adjudicated** | **245** |

Probe tiers before adjudication: 113 C-byte / 53 C-semantic /
79 asm. The adjudication confirmed 113 of the 132 non-C-byte
candidates (63 of them probe-tier asm — pipeline-model FAILs that
the AAPCS-observable-state differential re-proved, the CV
pattern — and 50 of 53 probe-tier C-semantic) and downgraded 19
(16 probe-tier asm, 3 probe-tier C-semantic).
One further candidate was downgraded by CX override (below).
17 pipeline PASSes were near-vacuous (≤5 comparable cases); all
17 were re-proven by verify_band's own case families at full
block coverage and stand on that record, not on the pipeline PASS.

## Stays asm (20), by reason class

- **Extended differential INCONCLUSIVE (14)** — no proof either
  way: the original faults / does not return on every synthetic
  input family, or the candidate faults where the original
  completes. 0x081f99ae, 0x08217088, 0x082331d8, 0x082336dc,
  0x08258f30, 0x08287cb0, 0x082c076a, 0x082d2f80, 0x082d32a0,
  0x083046e8, 0x08342928, 0x0834328e, 0x08347d26, 0x08362888.
  Several are bare epilogue fragments (e.g. 0x081f99ae:
  `add sp, #0x10; pop {r4, pc}`) whose behaviour is defined by a
  caller's frame the synthetic families do not reproduce.
  0x083046e8 is the `vsqrt.f32 s0, s0` fragment (candidate also
  mis-models s0 as a0).
- **Extended differential FAIL (2)** — candidates wrong on
  AAPCS-observable state: 0x08318dcc (case 1: r4 differs),
  0x08334fea (case 3: r6 differs). Rejected on proof.
- **Semantic PASS but coverage-incomplete (3)** — 1/3 basic
  blocks unexercised by the coverage case set: 0x082817f4,
  0x0828b2e4, 0x082d2604. Stay per discipline; each is closable
  with a directed case for its uncovered block.
- **CX adjudication override (1)** — 0x08305330, the
  fn_08303ab0 artefact class: the original is defined over the
  VFP register d0 on entry (`vmov.w r0, r1, d0; vmov.w r2, s0;
  bic.w r3, r1, #0x80000000; vmov.w d0, r2, r3` — returns entry
  s0, clears s1's sign bit in d0). The candidate models s0/s1 as
  constant-0 locals and returns 0 unconditionally. The VMA runner
  starts both sides with VFP state zeroed and compares no VFP
  registers, so its PASS is a model artefact; the pipeline-model
  differential FAILed (case 0: r1 differs). Stays asm; a faithful
  candidate needs an FP-register-aware signature/model.

## Directed re-run — 0x0825c4bc (batch 1)

**Promoted to C-semantic.** Task CV held it on coverage alone
(the return-3 block 0x0825c4d0, taken iff a0 == a1 == 0, was
unexercised — verify_band's directed sweep never zeroes two
argument registers at once). The CX re-run
(`tools/verify_cx_directed.py`) added 16 directed a0 == a1 == 0
cases: 128-case VMA differential PASS, directed differential PASS
(16/16, observable state identical), block coverage **5/5**
(144 completed coverage runs). The `__builtin_clz` translation is
differential-verified on all blocks, as CV recorded. Its ledger
record supersedes the Task CV asm record.

## Programme totals

Against the Task CV baseline (171 C-byte + 242 C-semantic +
259 asm + 327 unattempted = 999):

| Tier | Before | CX delta | After |
|---|---|---|---|
| C-byte | 171 | +113 | **284** |
| C-semantic | 242 | +112 batch 2, +1 re-run | **355** |
| asm | 259 | +20 batch 2, −1 re-run | **278** |
| unattempted | 327 | −245 | **82** |
| **sum** | 999 | | **999** |

The 82 remaining unattempted are the never-drafted residue
(fall-through/overlapping fragments the self-contained rule
excludes) — no candidates exist for them yet.

Ledger verification: exactly 246 records carry `by: Task CX`
(245 batch-2 + the 0x0825c4bc re-run), population-checked against
the batch-2 manifest plus the re-run address; form counts
113 C-byte / 113 C-semantic / 20 asm. (The work copy's ledger
held 246 C-semantic records before CX staging, 4 more than the
242 quoted baseline — pre-existing records from later residual
work; CX's own deltas above are exact against both baselines:
ledger-wide post-stage forms are C-byte 284, C-semantic 359,
asm 278 over the full census.)

All 226 staged sources (225 batch-2 + the re-run) pass
`arm-none-eabi-gcc -fsyntax-only` (Cortex-M4/Thumb).

## Notes

- Environment root cause found at start: the ladder's clang-sys
  backend shells out to bare `clang`/`llvm-nm`; this shell's PATH
  lacked the LLVM bin dir, so the first probe launch died with
  `FileNotFoundError: 'llvm-nm'`. All runs used
  `PATH=/usr/lib/llvm-23/bin:$PATH`. No verdicts were affected
  (the failed launch produced no records).
- One verify shard process died mid-run with no traceback after
  39/44 adjudications (concurrent memory pressure suspected);
  verify_band's per-function checkpointing meant a plain re-run
  resumed and completed the remaining 5 with no verdict repeated
  or lost.
- The three coverage-incomplete stays (0x082817f4, 0x0828b2e4,
  0x082d2604) are the natural next directed-case targets, same
  pattern as the 0x0825c4bc re-run.
