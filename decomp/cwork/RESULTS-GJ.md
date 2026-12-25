# RESULTS-GJ — Band 5: the 128–511 B never-adjudicated stratum

Task GJ, 2026-12-25. Population: S865 census rows with no
`c_conversion` entry and 128 ≤ size < 512, derived from
`decomp/ledger.json`: **1,950 rows** (the parent's count,
confirmed). Of the 3,312 never-adjudicated rows, this tranche
takes 1,950; band 6 (below) takes the remaining 1,362.

**Headline: 605 promotions to C-semantic, 1,353 stays, every
row adjudicated.** Payload `adjudication-gj.json` carries
1,958 rows: the 1,950 census rows, 4 non-census Ghidra unit
heads stood up by extent adjudication, and 4 census rows whose
census sizes are corrupt (outside the band rule) but whose
adjudicated extents made them members of band-5 units (§5).
Projected S865 census after integration: 5,497 + 605 =
**6,102 in C of 11,276 (54.1%)** — the integration itself is
the parent's step.

## 1. Triage (before any probing)

Ghidra overlay (FU census diff, true body ranges per GC):
entry-point rows 929, inside-a-larger-Ghidra-body 57,
Ghidra-unseen 964 (unseen is not suspect: GE proved most
Ghidra-unseen rows are real functions). Census confidence:
probable 1,551, heuristic 203, confirmed 196; 979 rows have
caller_count > 0; all rows are non-leaf; sizes 128–510,
median 200.

Census extent shape: gap-after 1,682, overlaps-next 174,
exact-to-next 94; fragment-suspect 199. Extent adjudication
(FR/FS method, `gj_extent.py`): 11 units closed by the ladder
(3 heads are census rows, 8 non-census), 16 container heads
already adjudicated (members went individual), 80 rows
swallowed by an adjudicated unit or a single claiming head
(unit verdicts, §5). Row classes: closes-in-census-span
1,698, merged 138, swallowed-by-single 72, closes-early 28,
unit-head 3, undecodable 3. Probe pool: **1,878 entries**
(`population-gj.json`).

## 2. Chain

The full modern chain in one pass, no coverage-pending
backlog: gen_band candidate (linked build per GH, never
section-extracted) → probe → 128-case verify + coverage →
steering (FZ joint + GI_EXT extensions where the gates need
them) → formed inputs (FW build fixes + FRAME_RELATIVIZE +
ENTRY_APSR=0 + JOINT_STEERING + GI_EXT, joint depth 12,
budget 48) for the partial / no-comparable residue.

Deviation from FP §1.6, recorded: the 6 decompiled-to-C rows
inside this population (0x081d6d98, 0x0820bc84, 0x08245650,
0x08283a08, 0x082c5a2c, 0x0832954e) were adjudicated on the
chain's gen_band candidate, not on the reference Ghidra C —
their own headers state no equivalence proof route was
established for the decompiled source, and FV measured the
Ghidra-candidate route's marginal yield at 3 of 3,048.

Probe (1,878 pool records, complete): 1,614 C-semantic
winners, 264 asm, 0 C-byte — the stratum produces no
byte-exact candidates, consistent with FP's calibration for
callee-dependent functions.

## 3. Outcomes by deciding stage

| stage | promotions |
|---|---|
| std verify (128-case, full coverage) | 289 |
| steering (FZ joint + GI_EXT) | 88 of 1,316 partials |
| formed chain | 228 |
| **total** | **605** |

Verify over the 1,614 probe winners: 289 confirmed, 1,316
coverage-partial (extended PASS), 5 extended-inconclusive,
4 extended FAIL. Steering confirmed 88 (6.7% of partials —
lower than GI's 14%, expected at 20–40 blocks per function);
the remaining 1,228 partials went to the formed chain
together with the verify 0-coverage cases and the probe-asm
no-comparable records (formed work set 1,435).

## 4. Stay classes (1,353)

| class | count |
|---|---|
| coverage-partial (blocks named per record, joint_diag carried) | 1,047 |
| no-comparable (seeder ceiling) | 93 |
| unit — swallowed by an adjudicated unit head (§5) | 80 |
| divergence (extended or formed differential FAIL) | 64 |
| no-candidate (generator produced none) | 34 |
| tooling-error, deterministic (§6) | 12 |
| thin — formed, fewer than 4 comparable cases | 8 |
| extended-inconclusive | 5 |
| probe-timeout (600 s + 1,500 s retry) | 5 |
| candidate-invalid | 3 |
| probe-stay | 2 |

## 5. Extent adjudication, size corrections, units

149 rows carry a declared `size_correction` (census span vs
adjudicated span; the proof ran over the adjudicated span).
The extreme case: 0x082abc2c, census span 153,748 B — a
corrupt census extent — adjudicated at 52 B and **promoted**
on the corrected span.

80 swallowed rows received unit verdicts keyed to their
head's outcome. **Dissolution candidates flagged (never
dissolved by this tranche): 5 rows** that sit inside a
promoted unit's adjudicated span (heads 0x08308656,
0x08311f54, 0x08312f94, 0x0832953a and one further unit) —
each verdict states the row is not a distinct function
entry and its bytes convert with the head; flagged as
band-X dissolution records with the per-record evidence in
the payload.

Four census rows outside the band rule on census size were
pulled into the pool by extent adjudication and adjudicated
here (0x082abc2c above; 0x083084d4 732→248 no-candidate;
0x0834f888 512, coverage-partial; 0x08361790 712,
coverage-partial). **All four also appear in the band-6
population file (§7)** — at integration they should be
excluded from band 6's work set; they already carry GJ
verdicts.

## 6. Tooling incidents (all resolved or classed)

- **verify_band FP-hard crash:** shard 2 aborted on
  0x081de5c8 — the probe winner carries `fp_hard` but the
  rebuilt candidate contains no VFP arithmetic, so the
  hard-float option is void and `_check_fp_hard` raised.
  verify_band.py now catches the void-option raise and
  proceeds; the differential + coverage still decide.
  Reproduced standalone before patching (rebuild is
  VFP-free; the flag is a no-op for this candidate).
- **BrokenPipe weather in the formed stage:** 340 formed
  entries first landed as chain errors (328 BrokenPipeError,
  concentrated in one shard and one address region). The
  records are not error-determined — sampled records pass
  standalone in seconds. The failures track box memory
  pressure (the emulator child killed mid-pipe). All 340
  were re-run: first in fresh-process batches of 40, then
  one-record-per-process with a 300 s wall clock for the
  206-record residue. Final formed evidence is complete
  for all 1,435 work-set records.
- **The runaway record:** 0x08294f04's formed adjudication
  does not terminate — the emulator child burned >11 min
  CPU in the batch run and the full 300 s in the singles
  run. It stays as a TimeoutError tooling stay; the formed
  seeder drives the original into a non-terminating path
  on this record.
- **Deterministic chain errors (12 stays, each reproduced
  identically in ≥2 independent runs):** 6 candidates call
  compiler FP helpers (`__aeabi_f2uiz`, `__aeabi_f2iz`,
  `__aeabi_fadd`, `__aeabi_fdiv`) that are not ext bindings
  in the formed chain; 4 records trip a negative-offset
  literal parse (`'0x-000000N'`) in the chain; 1 record
  raises UC_ERR_WRITE_UNMAPPED as an exception; 1 is the
  runaway above. Named per record in the payload; a future
  chain fix (FP-helper bindings, negative-literal format)
  unblocks 10 of them mechanically.

## 7. Band 6 population (stood up)

`population-gj-band6.json`: **1,362 rows** — 378 at ≥512 B
and 984 below 128 B — completing the 3,312
never-adjudicated census (1,950 + 1,362). Four of its rows
are the §5 overlap rows already adjudicated here.

## gates

Ship-It gates, re-derived from the raw chain files by
`gj_gates.py` (final run, after the formed re-runs):

- (a) header-vs-raw: 289 promotions checked — all 229
  formed/unit mechanism promotions plus a 60-row sample of
  the rest — **0 problems**.
- (b) counts re-derived: promotions re-derived 605 =
  payload 605; population covered 1,950/1,950; swallowed
  rows 80/80; **0 mismatches**.
- (c) staged sources: 605 files, `-fsyntax-only` clean
  as a set.
- (d) name-scrub: 644 files scanned, **0 hits**.
- (e) segment confinement with sources staged:
  `confinement_pass: true`, diff 8,012 bytes (the standing
  diff). Pre-integration caveat: the payload is not in the
  ledger, so the staged sources are inert for the build
  until the parent integrates `adjudication-gj.json`; the
  post-integration rebuild is the parent's deciding check.
