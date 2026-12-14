# RESULTS-CV — Freebuff residue batch 1 proof gate (2026-12-14)

Population: the 40 Freebuff-generated candidates for the <32 B
unattempted residue (batch 1 of 249 self-contained; candidates in
`cwork/residue/`, manifest `cwork/residue-manifest.json`, scratch
origin `~/workspace/freebuff-scratch/residue-batch1/`). Candidates
treated as untrusted external output: nothing promoted without the
programme ladder.

Ladder: `ae2_probe.py` (byte-compare across GCC 13.2.1 / GCC
15.2.1 / system clang / LLVM-ET 19.1.5 clang × -Os/-O2/-O1/-O0,
then the pipeline semantic check) → `verify_band.py` adjudication
for every non-C-byte candidate (128-case VMA differential on
AAPCS-observable state + basic-block coverage over the coverage
case set). Records: `results-residue.json` (probe),
`results-residue-full.json` (merged), `adjudication-residue.json`,
`dispositions-residue.json`, `staged-cv.json`; staging tool
`tools/stage_cv.py`.

## Outcome

| Tier | Count |
|---|---|
| C-byte | 21 |
| C-semantic (verify_band-confirmed) | 15 |
| stays asm (reason recorded) | 4 |
| **total adjudicated** | **40** |

Programme totals: 150+21 = **171 C-byte**, 227+15 = **242
C-semantic**, 255+4 = **259 asm**, 367−40 = **327 unattempted**;
sum 999. Ledger diff verified: exactly the 40 batch rows changed,
only their `c_conversion` records. All 36 staged sources pass
`arm-none-eabi-gcc -fsyntax-only` (Cortex-M4/Thumb).

## Stays asm (4)

- **0x081cc354** — candidate WRONG, rejected on proof: original is
  `ldr r3, [r0, #0x50]; bx lr` (returns a0 unchanged; the load is
  to scratch r3); the candidate returns the loaded field, following
  the names-registry summary over the listing. Extended
  differential FAIL (r0 differs).
- **0x082c0baa** — extended differential INCONCLUSIVE (original
  faults / no return on every synthetic input family). No proof;
  stays.
- **0x0825c4bc** — extended differential PASS but 1/5 basic blocks
  unexercised (0x0825c4d0, the return-3 block for a0==a1==0).
  Coverage-incomplete; stays per discipline.
- **0x08303ab0** — CV adjudication OVERRIDE of a verify_band PASS
  (see deviations). Stays.

## Deviations adjudicated

- **fn_0825c4bc (`__builtin_clz`)**: the CLZ block was exercised
  by the coverage set and the extended differential PASSed on all
  covered blocks — the clz translation is differential-verified.
  Promotion blocked only by the uncovered return-3 block
  (0x0825c4d0), not by the builtin.
- **fn_08303ab0 (VFP s0 modelled as uint32_t)**: REJECTED on proof
  grounds. Original: `vmov r3, s0; bic r3, #0x80000000; vmov s0,
  r3; bx lr` — its behaviour includes s0 := |s0| in VFP state and
  r3 := |s0| bits. The candidate models s0 as a constant-0 local
  and compiles to a bare return of a0; it implements neither
  effect. The pipeline-model differential FAILed (case 0: r3
  differs). verify_band's VMA runner "confirmed" it only because
  that model observes neither VFP registers nor scratch r3 — a
  model artefact, not a proof. A faithful candidate needs an
  FP-aware signature/model.
- **fn_0827bcec (cosmetic header rendering)**: immaterial —
  promoted C-byte on full-span byte identity at gcc13/gcc15
  (-Os/-O2/-O1); staging regenerated the header in programme
  format.

## Notes

- Nine ladder FAILs under the pipeline model (0x081d4bb8,
  0x08281ee8, 0x083063fe, 0x08361208, 0x081cc200, 0x082e660c,
  0x0834b5c0, plus the two above) differed only in call-clobbered
  scratch registers (r1/r2/r3) with r0 identical; eight of them
  were confirmed C-semantic by the verify_band VMA differential
  (AAPCS-observable state) at full block coverage. Only
  0x081cc354 diverged on observable state.
- Three pipeline PASSes were near-vacuous (0 comparable cases:
  0x08277480; 2 comparable: 0x08282b40, 0x0827898c); all three
  were re-proven by verify_band's own case families at full
  coverage and stand as C-semantic on that record, not on the
  pipeline PASS.
- Remaining residue: 209 self-contained candidates of batch 2
  follow the same route; 0x0825c4bc needs one directed case
  (a0==a1==0) to close its last block.
