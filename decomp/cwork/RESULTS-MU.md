# RESULTS-MU — the coverage-partial 1–2-block tail,
re-adjudicated on the current chain

Task MU, 2026-12-29. The lead C-conversion front under
the maintainer's priority steer (2026-12-29 10:54:
"first focus on porting over to C then rust
optimization and cleanup"). Every still-asm record
whose standing is coverage-partial with 1–2 uncovered
blocks and which had NOT already been re-adjudicated
on the current (post-KZ-fix) chain was re-run on the
ae2run daemon chain, GU configuration, provenance-
fixed derivations only. Payload:
`decomp/cwork/adjudication-mu.json`. Integration is
the coordinator's (record-diff asserted, c_conversion
only); this file is the tranche record.

## §1 Census — the asm population, fresh from the ledger

Live ledger at the census commit (11,650 rows):
7,330 in C of 11,228 active census (7,313 C-semantic
+ 17 C-byte; 5 further C-semantic rows are
out-of-census), 3,893 asm, 422 dissolved. (The
brief's 3,898 asm was stale by 5; the fresh count
governs.) Class census of the 3,893 asm rows, by the
row's OWN class token (RESULTS-KS rule — a unit row
whose reason embeds its head's coverage-partial
outcome is a unit row, not a tail record):

| class | n | census B |
|---|---|---|
| coverage-partial | 2,004 | 515,812 |
| unit-alternate | 574 | 326,254 |
| no-comparable (+71 formed-input) | 476 | 116,626 |
| fragment | 348 | 36,702 |
| no-candidate | 135 | 310,492 |
| divergence-convicted | 88 | 201,306 |
| other (nontermination 51, non-function 28, candidate-invalid 19, thin 24, probe-timeout 10, extended-inconclusive 7, probe-stay 7, unparsed 114, misc 8) | 268 | 30,182 |

Builder: `decomp/cwork/tools/mu_population.py`;
artefact: `decomp/cwork/mu/census-mu.json`.

## §2 Population

Coverage-partial rows whose ledger figures sit at
1–2 uncovered blocks: 868. Of those, 133 were
already re-adjudicated on the fixed chain (Task LN
population 452 ∩ tail, KZ pilot 16, KZ reach sample)
and are excluded — their standings ARE current-chain
measurements. **Run population: 735** (520 at 1
uncovered, 215 at 2), every one with a harvestable
standing prior (probe_source / probe_semantic_build
/ size_correction from the origin tranche's payload,
gu_population pattern); all 735 candidate files
sha256-recorded in `mu/borrowed-candidates.json`
from the shared tree's uncommitted stratum (the
copies are inputs, never committed — MM precedent).
Split by (uncovered, address) parity into shards A
(368) and B (367): `population-mu{-a,-b}.json`.

## §3 Method

One instrument: `tools/gu_run.py` driving
`gi_formed.adjudicate_sized` on the ae2run daemon,
GU config (FW build fixes, PREFIX_MOD4_2, VMA_LINK,
FRAME_RELATIVIZE, ENTRY_APSR=0, JOINT_STEERING,
JOINT_MAX_DEPTH=12, JOINT_BUDGET=48, GI_EXT on) —
the LN configuration, unchanged. No Python
adjudication anywhere (maintainer directive
2026-12-25); the frame-address side paths stay
closed. Promotion gate: the formed verdict itself —
comparable > 0, zero failures, full block coverage
(C-semantic). No dead-arm conversions were taken in
the sweep (no per-block unreachability invariants
were constructed; that remains bespoke follow-on
work, KS phase-3 shape).

Daemon discipline: built in-worktree via
`tools/ae2run/build.sh`; the iv4-wt pin was never
used. Cross-validation before each shard's run, on
both daemon variants used (see §5): the three LN
records 0x081d1260 / 0x081e4e34 / 0x081ea6ec
reproduce LN's recorded figures digit-exact
(coverage-partial; 120 comparable 10/25; 113
comparable 4/8; 108 comparable 14/16).

## §4 Results

Final assembly over the full population of 735
(`tools/mu_assemble_final.py` — the original
assembler's missing-row copy, +9 lines injecting the
one un-run record through the tool's own ERROR class;
the original `mu_assemble.py` asserts raw == pop and
is untouched):

| class | n |
|---|---|
| converted (C-semantic) | 60 |
| improved | 8 |
| refreshed | 237 |
| coverage-worse (restated, form unchanged) | 27 |
| identical (no payload row) | 401 |
| FAIL conviction | 1 |
| ERROR (no payload row) | 1 |
| **total** | **735** |

Raw verdicts behind the classes: 60 C-semantic,
673 coverage-partial, 1 FAIL, of 734 adjudicated.
Shard B (367): 33 converted, 333 coverage-partial,
1 FAIL — 0x08265a68, joint steering reaches the
previously uncovered block and convicts the candidate
(memory writes differ, 113 comparable, 5/7).
Shard A (335 + 32): 27 converted, 340 coverage-
partial. The last 33 A records were run by a
continuation worker after two coordinator losses
(§5): 2 converted (0x083539c4 126 comparable 14/14;
0x0835e8d4 54 comparable 10/10), 30 coverage-partial,
and 0x0833d920 ERROR-hang (below). Payload:
`decomp/cwork/adjudication-mu.json`, 333 rows
(60 C-semantic + 273 asm restatements).

Headline: 7,338 → **7,398 in C of 11,228**
(asm 3,885 → 3,825). The 7,338 base is the live
origin/main figure at integration (NB Stage 1 +1 and
NC Stage 1 +7 landed after MU's 7,330 census);
overlap with those landings was checked address-by-
address in the merge dry-validation — none.

Flagged records:
- **0x082eb220 — MW conviction lead.** Task MW's
  Spike 1 solved seed reaches this record's
  previously uncovered block and the C candidate
  DIVERGES there (daemon replay fail; RESULTS-MW
  Phase 3 §4). In this sweep the record reproduced
  its standing identically (coverage-partial,
  24 comparable, 3/4) and carries no payload row.
  It is NOT a promotion candidate: no corpus growth
  may certify it before a defect look at the
  candidate, which MW assigns to the conversion
  line. Its solved seed is replayed first in the
  MU-MW pass (§6) so the divergence is recorded
  through this chain.
- **0x0833d920 — ERROR-hang.** The daemon chain
  consumed ~58 min of CPU on this record without
  completing (killed past the 15-min/record batch
  threshold). No verdict taken; the standing is
  untouched and the record is listed in
  `mu/mu-errors.json`. It needs a dedicated
  singleton slot, not a batch slot.

## §5 Incidents — host migration, SIGILL, drains

The box migrated CPU class mid-tranche. Shard B's
agent root-caused the daemon deaths that hit both
shards: the native ae2run build (md5 f62b722d…)
requires 41 host flags; the post-migration host
lacks 9 (avx512_bitalg, avx512_vbmi2,
avx512_vpopcntdq, avx512ifma, avx512vbmi, clzero,
sha_ni, sse4a, xsaveerptr), so the daemon died with
`Illegal instruction` (rc=132) mid-job and every
subsequent record in the affected window returned
the chain's fail-closed "daemon died mid-job" ERROR.
No verdict was ever taken from a killed run. The
remedy was the chain's own migration-surviving
variant: `build.sh --v2` (x86-64-v2; md5
51ad2e046334ba7131a94dbae42a9a86; requires only
pni/popcnt/sse4_1/sse4_2/ssse3, none missing),
re-pinned at the same non-canonical paths and
cross-validated digit-exact (§3) before any further
verdict was trusted. Shard A ran 286 records on the
pre-migration native build and its remainder on
v2; shard B ran 151 native / 216 v2. Both builds
passed the identical digit-exact cross-validation
gate; the split is recorded here and in the raw
files' run logs. Separately, two shard-A agents and
several coordinator exec sessions were killed by
runtime restart drains and host OOM (the box also
rebooted once); gu_run's per-record checkpointing
made every interruption resumable with no record
adjudicated twice into the tally and none lost.
The continuation repeated the pattern: the first
MU coordinator ended without a report (recovered
by disk audit — nothing integrated, nothing lost),
and one A33 worker was drained after completing
cross-validation but before any verdict (its retry
finished the batch). The only record lost to an
incident is 0x0833d920 (§4), to a daemon hang, not
to a drain.

## §6 MW integration (Task MW, landed 43bac2b90;
RESULTS-MW Phase 3 — folded in by the continuation
coordinator, 2026-12-29)

1. **Adopted route for the coverage-partial
   remainder: per-record Z3 guard-condition solving**
   (Spike 1, adopted 14/20, 20 newly-exercised
   blocks, worst record 0.42 CPU-min). Solved seeds
   enter as ordinary ft_formed cases; the daemon
   adjudicates as usual. Applied to this tranche's
   1–2-uncovered-block remainder first, as the
   MU-MW pass dispatched at this tranche's close:
   MW's existing solved seeds for the 16 spike
   records inside MU's remainder are replayed first
   (0x082eb220 first, §4), then solving extends to
   the next 1-uncovered records in population order,
   checkpointed per record. Fuzzing (Spike 2, 9/20)
   and BSim (Spike 3, 0/30) were NOT adopted and do
   not enter this programme.
2. **Defect finding:** 0x082eb220 — see §4. Treated
   as a conviction lead, not a promotion candidate.
3. **Daemon build: v2-first.** MW's environment
   finding (three host CPU-flag rotations in one
   day, each invalidating -march=native stamps) is
   the same mechanism as §5's SIGILL incident. All
   gating in the continuation ran on the x86-64-v2
   build (md5 51ad2e046334ba7131a94dbae42a9a86),
   cross-validated digit-exact before gating
   (mu/mu-formed-xval-a33.json). The native build is
   not used for gating again.

## §gates

Integration (coordinator, mu-int-wt at origin/main
43bac2b90), all figures re-derived from the outputs
as printed:

- mu_merge.py applied the payload to
  decomp/ledger.json: "headline before: 7338 in C,
  3885 asm / headline after: 7398 in C, 3825 asm /
  rows applied: 333" — its internal guards (payload
  rows currently form "asm", dissolved untouched,
  record-diff asserted, serialization round-trip)
  all passed.
- Independent record-diff of the merged ledger vs
  origin/main: exactly 333 rows changed, the set
  equals the payload's addresses, every change is
  in the c_conversion field only, 0 dissolved rows
  touched.
- Confinement: `build_segment.py --model 865
  --baseline custom` → "diff_bytes_inside_change_
  set": 8012, "diff_ranges_outside_change_set": [],
  "confinement_pass": true; built segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6
  bf5d3087e59e3e681a2148 — the standing figure,
  unmoved.
- Staged sources: 60/60 promoted files present,
  syntax-checked at staging by the assembler and
  independently re-checked in the integration tree
  (arm-none-eabi-gcc -fsyntax-only, MU-ASM's flags):
  60 files, 0 failures.
- Name scrub over payload, staged sources, mu/
  artefacts and this file: 0 hits.
- Landing verified by content after push (commit
  and origin/main recount quoted in the
  coordinator's completion report).
