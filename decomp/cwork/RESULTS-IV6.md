# RESULTS — Task IV6: Rust idiom-standard-v2 adoption, batch 4 (final body-failure batch)

Date: 2026-12-28/29. Scope: all 23 eligible body-failures
left by the IV3 audit after IV3 (50 keeps), IV4 (49 keeps,
1 discard) and IV5 (50 keeps), refactored to idiom standard
v2 (`docs/rust-idiom-standard.md` + the IX compatibility
table). Deliverables: the 23 rewritten sources staged in
`decomp/src/rust/`, `decomp/cwork/adjudication-iv6.json`
(keeps only), the batch tables
`decomp/cwork/iv6/table-c1..c4.json`, per-keep statistics
`decomp/cwork/iv6/keep-stats.json`, and this file. The
ledger was not touched; integration is the parent's.

## 1. Population and selection

State of record entering the batch, re-derived from
`iv3-audit.json`, `adjudication-iv3.json`,
`adjudication-iv5.json` and the IV4 payload in git commit
73b86636: 199 audited pre-v2 ports; 183 failures = 173
body-failures + 10 naming-only records (clean names never
decided, `is_name_decision: null` — out of this batch, the
IT/IS line's remit); 16 ports already v2-clean. IV3–IV5
refactored 149 of the 173 body-failures, leaving **24**:
23 eligible + 1 excluded for cause.

Excluded for cause: **0x081fcf2c** — IV4's discard was a
comparability property of the chain (89 comparable vs
baseline 80, with strictly stronger evidence; the exact
keep rule requires comparable EQUAL), not a code defect;
re-running it under identical rules only re-discards it.
It stays out of this batch, named here and in §3.

Eligible: all 23, attempted. All carry "partial"
understanding and build `gcc13@-Os`. These are the larger
spans of the original 173 (158–454 B), never attempted by
IV3–IV5. Split into four chunks of 6/6/6/5 by span
ascending (`iv6/sel-batch.json`, `iv6/sel-c1..c4.json`).

## 2. Headline result

**23 keeps, 0 discards, 0 refusals, 0 daemon aborts.**
Every keep is an exact hold against a baseline re-measured
fresh in this batch: tier equal (C-semantic throughout),
comparable equal, 0 failures, block coverage equal.
Candidate .text delta: **+0 B on 21 records**, +4 B on
0x082dd6a0 and +2 B on 0x082de898 (**+6 B total**; neither
record is in the placed set, and the built segment sha is
unmoved, §gates (e)). Unsafe lines across the 23:
**1490 → 514 (−65.5%)**; unsafe blocks 24 → 369 (the
standing ports carry roughly one function-wide unsafe
block each; v2 splits it into scoped single-operation
helpers, the same shape IV3–IV5 reported). Axis-2
(unsafe-rust-review grading, `iv3/audit_axis2.py`):
unjustified blocks **0 → 0** across the batch, after one
correction — fn_082edba0's first variant text left 2
blocks unjustified under the grader (FFI results cast
inline inside the block); the text was restructured to
bind each result before casting, with FFI-scope comments,
and its variant leg was re-run on the restructured text
(`iv6/table-one.json`): the keep reproduced with identical
figures (35 comparable, 0 failures, 4/4 blocks, 318 B).
The staged text differs from that re-run text only by two
comment lines.

Process notes: the batch ran as a detached four-chunk
pipeline (`iv6/pipeline.sh`, baselines then variants per
chunk, table written per record). The first launch was
killed by a runtime restart after 3 of 6 chunk-1
baselines; the pipeline was relaunched and resumed from
its tables, and every decision below is read from the
tables, not re-decided. Staging and the §gates builds ran
in a scratch worktree on origin/main (ea2586048) because
the shared tree was mid-rebase with other tranches' work
in flight; before staging, all 23 standing sources on
origin/main were verified byte-identical to this batch's
`before/` snapshots, so the baselines measure exactly the
text origin/main carries.

## 3. Series closing census (exact)

Of the **199** audited pre-v2 ports, **188 now stand
v2-clean**: the 16 already clean at audit time + **172
refactored** (IV3 50 + IV4 49 + IV5 50 + IV6 23).

Remaining: **11**, each with its named blocker:

- **0x081fcf2c (1)** — excluded for cause, above. Its
  blocker is a keep-rule decision, not a rewrite: the
  port's strongest measured standing (89 comparable)
  exceeds its baseline (80) under strictly stronger
  evidence, and the exact keep rule requires comparable
  EQUAL. Clearing it needs the rule amended to accept
  stronger-evidence standings, or a chain change that
  restores comparability; no source rewrite can.
- **10 naming-only failures** — their bodies were never
  at issue; clean names were never decided
  (`is_name_decision: null` in the audit). Blocker: name
  decisions are the IT/IS line's remit, and this series
  does not invent names.

188 + 1 + 10 = 199. ✓ The body-failure population is
exhausted: every body-failure that the exact keep rule
can adjudicate has been refactored and re-proven.

Series aggregate unsafe reduction, per batch RESULTS
(IV3 §2, IV4 table, IV5 §2, IV6 §2 above; lines are the
exposure measure — block counts rise by design, one
function-wide block becoming many scoped blocks):

| batch | ports | unsafe lines | unsafe blocks |
|---|---|---|---|
| IV3 | 50 | 626 → 331 (−47%) | 151 → 253 |
| IV4 | 49 | 1228 → 416 (−66%) | 80 → 314 |
| IV5 | 50 | 1503 → 562 (−62.6%) | 50 → 388 |
| IV6 | 23 | 1490 → 514 (−65.5%) | 24 → 369 |
| **series** | **172** | **4847 → 1823 (−62.4%)** | **305 → 1324** |

Axis-2 across the series: the audit found 25 unjustified
blocks, all in 4 ports; IV4 took those ports first and
drove them 25 → 0; IV5 and IV6 graded 0 → 0 on their
batches. No staged port in the series carries an
unjustified unsafe block under the grader.

## 4. Rewrite discipline

Per record, same as IV3–IV5: scoped `#[inline(always)]`
volatile helpers with named mechanical offset constants;
register-style parameters renamed from data flow only;
control flow in safe code; frame zeroing as one scoped
volatile pointer-walk block; `MaybeUninit` frames kept;
volatile access order, FFI call order, and the
plain-vs-volatile distinction preserved verbatim (the
gate compares behaviour; order and access kind are part
of it); chain-REFUSED idioms absent (no
`copy_from_slice`, `fill`, `sort_unstable`, dynamic slice
indexing, zero-init array literals when read, `unwrap`,
`get_unchecked`); entry names and file stems unchanged
(v2 changes bodies, not identities). Helpers are
self-contained per file, following the IV3/IV4 precedent
for this series; adoption of JD's shared Rust module by
these ports is a separate per-record gated pass (JD2),
not folded in here.

Batch-specific notes: the plain/volatile mix is preserved
per file where the standing port has one (fn_081de474's
plain +52/+136 cells against its volatile +116 cell;
fn_08220810's plain buffer stores against its volatile
zeroing and table accesses; fn_083536a4's plain leading
frame stores against its volatile trailing ones;
fn_082006a4's plain 56-byte-frame stores). Unaligned
accesses keep `read_unaligned`/`write_unaligned` helpers
(fn_08257b20, fn_08274d3c). Where a body repeated one
step, it was factored into one scoped helper with the
sequence preserved (fn_0827902c's five segment copies →
`copy_segment`; fn_081fb48a's repeated seed-slot stores →
`store_slot`); fn_0829afd0's closures became documented
helpers with the frame pointer passed explicitly.
Executed-instruction deltas are deferred to IU snapshot 2
per the standing benchmark cadence; no timings are
claimed here.

## 5. Per-keep table

Comparable and coverage are baseline → variant (identical
on every row by the keep rule); unsafe is lines then
blocks, before → after; size is the candidate .text delta
in bytes.

| address | comp. base | comp. var | cov. base | cov. var | unsafe lines | unsafe blocks | Δ.text |
|---|---|---|---|---|---|---|---|
| 0x081d6d98 | 79 | 79 | 3/3 | 3/3 | 51→15 | 1→9 | 0 |
| 0x081de474 | 103 | 103 | 5/5 | 5/5 | 47→19 | 1→19 | 0 |
| 0x081e7abc | 63 | 63 | 10/10 | 10/10 | 60→30 | 1→12 | 0 |
| 0x081fb48a | 22 | 22 | 6/6 | 6/6 | 61→34 | 1→28 | 0 |
| 0x081fea6c | 108 | 108 | 14/14 | 14/14 | 60→28 | 1→22 | 0 |
| 0x082006a4 | 83 | 83 | 20/20 | 20/20 | 152→73 | 1→39 | 0 |
| 0x08220810 | 105 | 105 | 10/10 | 10/10 | 48→24 | 1→18 | 0 |
| 0x0822d1fc | 87 | 87 | 13/13 | 13/13 | 115→63 | 1→50 | 0 |
| 0x08257b20 | 83 | 83 | 8/8 | 8/8 | 49→22 | 1→16 | 0 |
| 0x08263814 | 103 | 103 | 7/7 | 7/7 | 88→16 | 1→10 | 0 |
| 0x08274d3c | 113 | 113 | 10/10 | 10/10 | 51→25 | 1→12 | 0 |
| 0x0827902c | 56 | 56 | 3/3 | 3/3 | 41→8 | 1→8 | 0 |
| 0x0829afd0 | 38 | 38 | 3/3 | 3/3 | 68→16 | 1→10 | 0 |
| 0x082b99c8 | 36 | 36 | 4/4 | 4/4 | 49→8 | 1→8 | 0 |
| 0x082cac18 | 79 | 79 | 13/13 | 13/13 | 62→23 | 1→17 | 0 |
| 0x082cd3b8 | 134 | 134 | 26/26 | 26/26 | 84→17 | 1→17 | 0 |
| 0x082dd6a0 | 72 | 72 | 15/15 | 15/15 | 38→11 | 1→11 | +4 |
| 0x082de898 | 28 | 28 | 1/1 | 1/1 | 71→12 | 1→12 | +2 |
| 0x082edba0 | 35 | 35 | 4/4 | 4/4 | 33→8 | 2→8 | 0 |
| 0x083536a4 | 63 | 63 | 5/5 | 5/5 | 88→29 | 1→16 | 0 |
| 0x083610fc | 8 | 8 | 1/1 | 1/1 | 92→21 | 1→15 | 0 |
| 0x0836382c | 28 | 28 | 1/1 | 1/1 | 19→4 | 1→4 | 0 |
| 0x083652c8 | 35 | 35 | 5/5 | 5/5 | 63→8 | 1→8 | 0 |

## §gates

(a) Payload figures vs the raw chunk tables: recomputed
programmatically from `table-c1..c4.json` and
`keep-stats.json` (`iv6/build_payload.py`) — 23 rows, 23
keeps, every comparable and coverage pair equal, total
.text delta +6 B, unsafe lines 1490 → 514, axis-2
unjustified 0 → 0. ✓
(b) Counts re-derived: the census arithmetic in §1/§3
closes (172 refactored + 16 clean + 1 excluded + 10
naming-only = 199; 173 body-failures − 149 refactored by
IV3–IV5 = 24 = 23 attempted + 1 excluded); chunk tables
carry 6/6/6/5 baseline + variant rows. ✓
(c) `make rust` clean with all 23 keeps staged (run log
`iv6/make-rust.log`): 458 ports compile, exit 0.
Per-object symbol audit on the 23 touched ports,
compiled with the Makefile's own configuration: exactly
one T entry symbol per object, zero references to
`__aeabi_memcpy`/`__aeabi_memset`/`__aeabi_memclr*`,
`panic_bounds_check`, `unwrap_failed`, `copy_from_slice`
or sort symbols. ✓
(d) Name scrub over the staged sources, the payload and
this file: 0 hits (pattern read from the scrub file,
never printed). ✓
(e) Confinement: `build_segment.py --model 865
--baseline custom` → `"confinement_pass": true`, built
segment sha
`3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
the standing sha, unmoved. ✓
