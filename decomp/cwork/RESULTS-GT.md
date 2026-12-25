# RESULTS-GT — Band 6: the last never-adjudicated stratum

Task GT, 2026-12-25. Population: `population-gj-band6.json`
(GJ's standup): **1,362 rows** — 378 at ≥512 B and 984 below
128 B — minus the 4 rows GJ already verdicted as out-of-band
unit members (0x082abc2c, 0x083084d4, 0x0834f888,
0x08361790, RESULTS-GJ §5): **work set 1,358 rows**. With
this band, the S865 census has zero never-adjudicated rows.

**Headline: 889 promotions (816 C-semantic, 73 C-byte),
470 stays, every work-set row adjudicated.** Payload
`adjudication-gt.json` carries 1,359 rows: the 1,358 census
rows plus 1 non-census Ghidra unit head stood up by extent
adjudication (a stay). Projected S865 census after
integration: 6,102 + 889 = **6,991 in C of 11,276 (62.0%)**
— the integration itself is the parent's step.

By stratum: <128 B — 753 of 984 promoted (76.5%; 680
C-semantic + 73 C-byte). ≥512 B — 136 of 374 promoted
(36.4%, all C-semantic).

## 1. Triage + extent adjudication

Ghidra overlay (GC's true body ranges): entry 599, inside
25, unseen 734. Census extent geometry: gap-after 849,
overlaps-next 440, exact-to-next 69; fragment-suspect 447.
Extent adjudication (`gt_extent.py`, the GJ/FR/FS method):
13 inside-larger groups — 10 container heads already
adjudicated in earlier bands (members took the individual
ladder), 3 units closed (7 rows swallowed). Individual
ladder: closes-in-census-span 880, merged 306 (135 rows
swallowed by a claiming single head), closes-early 16,
undecodable 7, flows-into-next 5, unit-head 2. Probe pool:
**1,217 entries** (`population-gt.json`). 301 payload rows
carry a declared `size_correction` (census span vs
adjudicated span; the proof ran over the adjudicated span).

## 2. Chain

The full modern chain, one pass: gen_band candidate (linked
build per GH) → probe → 128-case verify + coverage →
steering (fq_steer) → formed inputs (FW build fixes +
FRAME_RELATIVIZE + ENTRY_APSR=0 + JOINT_STEERING + GI_EXT,
joint depth 12, budget 48) for the partial / no-comparable
residue. The chain ran on the GS-wired daemon by default
(§6 records where it could not).

Probe (1,217 pool records, complete, 0 timeouts): 915
C-semantic winners, 73 C-byte, 229 asm.

## 3. Outcomes by deciding stage

| stage | promotions |
|---|---|
| probe byte ladder (C-byte) | 73 |
| std verify (128-case, full coverage) | 783 |
| steering (fq_steer) | 12 of 130 partials |
| formed chain | 21 |
| **total** | **889** |

Verify over the 915 probe winners: 783 confirmed, 130
coverage-partial (extended PASS), 2 extended-inconclusive,
0 extended FAIL. Steering confirmed 12 (9.2% of partials).
The formed work set was 257 records (118 verify/steer
partials and no-comparables, 139 probe-asm records with a
usable 0-comparable candidate): 21 promotions, the rest
classed below.

## 4. Stay classes (470)

| class | count |
|---|---|
| unit — swallowed by an adjudicated unit head or a claiming single (verdicts keyed to the head's outcome) | 142 |
| divergence (formed differential FAIL 60; probe-stage divergence the rest) | 96 |
| coverage-partial (blocks named per record, joint_diag carried) | 94 |
| no-comparable (seeder ceiling) | 76 |
| no-candidate (generator produced none) | 49 |
| tooling-error, deterministic (§6) | 4 |
| probe-stay | 3 |
| candidate-invalid | 2 |
| extended-inconclusive | 2 |
| thin — formed, fewer than 4 comparable cases | 2 |

Dissolution candidates flagged (never dissolved by this
tranche): **39 rows** — swallowed rows whose head promoted;
each verdict states the row is not a distinct function
entry and its bytes convert with the head's unit; flagged
as band-X dissolution records with the per-record evidence
in the payload (the GJ §5 pattern).

## 5. Tooling incidents

- **The GS daemon binary SIGILLs on this box (found
  before any GT chain stage used it).** The shipped
  ae2run (md5 6093a64e…, GS's battery-proven build) died
  with SIGILL on every job: gdb showed the faulting
  instruction `vpermt2b %zmm` (AVX512-VBMI) in
  `tcg_context_init_arm` — the VM had migrated to a host
  whose vCPU does not expose AVX512-VBMI. The daemon was
  rebuilt on the current host with the crate's own
  recipe (build-flags wrappers, -march=native + C-side
  PGO, fresh target dir after cargo's fingerprint cache
  refused to rebuild the sys C core in place; 58 training
  .gcda). Rebuilt binary md5 4126a8c3…. Before any chain
  use it passed the admission gates forced fresh: GL
  parity 46/46 (0 bad — verdicts, detail strings, per-case
  snapshots identical to Python) and the GM formed fail
  probe 36/36 MATCH. Verify, steering and the first formed
  shards ran on it.
- **The VM migrated again mid-formed-stage** (now an AMD
  EPYC 7D13 host, no AVX-512 at all): the rebuilt daemon
  died on every job, and three concurrent formed shards
  had already OOM-killed each other's daemons once
  (122 shard entries landed as daemon-death ERRORs and
  were stripped). The 137-record formed residue was
  therefore finished on the **pure-Python fallback**
  (AE2RUN_CHAIN=0, the documented escape hatch), one
  record per process in batches of 20 — GJ's cure for the
  same weather. No verdict rests on a daemon that died
  mid-record: every daemon-death ERROR was re-run to a
  real verdict on the Python chain.
- **Deterministic chain errors (4 stays, each reproduced
  identically in ≥2 independent runs, daemon and Python
  alike — GJ §6's classes exactly):** 2 records trip the
  negative-offset literal parse (`'0x-000000N'`) in the
  formed chain; 1 candidate calls `__aeabi_f2uiz`, an FP
  helper outside the formed chain's ext bindings; 1 record
  raises UC_ERR_WRITE_UNMAPPED as an exception. Named per
  record in the payload; a future chain fix (FP-helper
  bindings, negative-literal format) unblocks 3 of them
  mechanically.
- **0x083615b0 (steering):** repeatedly killed the
  daemon under fq_steer (54 daemon-death lines in the
  shard log across relaunches); it ultimately adjudicated
  as a coverage-partial stay (1/12 blocks unexercised) on
  a run where the daemon survived. No verdict was taken
  from a killed run.
- **Service restarts** killed the probe shards once
  (524/1,217 checkpointed, resumed, nothing lost), the
  verify shards once (102/915, resumed), and the steering
  drivers three times (resumed from their own out files).
  Per-record checkpointing held throughout.
- One extent-stage guard added in `gt_extent.py`: a
  census row whose span decodes to zero instructions is
  classed undecodable instead of crashing the triage
  (band 6 is the first band to contain such a row).

## gates

Ship-It gates, re-derived from the raw chain files by
`gt_gates.py` (final run, after the formed residue
completed):

- (a) header-vs-raw: 109 promotions checked — all 21
  formed-chain mechanism promotions plus a deterministic
  88-row sample of the rest — **0 problems**.
- (b) counts re-derived: promotions re-derived 889 =
  payload 889; population covered 1,358/1,358; swallowed
  rows 142/142; **0 mismatches**.
- (c) staged sources: 889 files, `-fsyntax-only` clean
  as a set.
- (d) name-scrub: 918 files scanned, **0 hits**.
- (e) segment confinement with sources staged:
  `confinement_pass: true`, diff 8,012 bytes (the standing
  diff). Pre-integration caveat: the payload is not in
  the ledger, so the staged sources are inert for the
  build until the parent integrates
  `adjudication-gt.json`; the post-integration rebuild is
  the parent's deciding check.
