# RESULTS — Task IV5: Rust idiom-standard-v2 adoption, batch 3

Date: 2026-12-28. Scope: the next 50 of the 74 body-failures left
by the IV3 audit after IV3 (50 keeps) and IV4 (49 keeps, 1
discard), refactored to idiom standard v2
(`docs/rust-idiom-standard.md` + the IX compatibility table).
Deliverables: the 50 rewritten sources staged in
`decomp/src/rust/`, `decomp/cwork/adjudication-iv5.json` (keeps
only), the batch tables `decomp/cwork/iv5/table-c1..c5.json`,
per-keep statistics `decomp/cwork/iv5/keep-stats.json`, and this
file. The ledger was not touched; integration is the parent's.

## 1. Population and selection

State of record entering the batch, re-derived from
`iv3-audit.json`, `adjudication-iv3.json` and the IV4 tables:
199 audited pre-v2 ports; 183 v2 body/naming failures = 173
body-failures + 10 naming-only records (clean names never
decided, `is_name_decision: null` — out of this batch, the
IT/IS line's remit); 16 ports already v2-clean. IV3 kept 50,
IV4 kept 49 and discarded 1, leaving **74 body-failures**.

Excluded for cause: **0x081fcf2c** — IV4's discard was a
comparability property of the chain (89 comparable vs baseline
80, with strictly stronger evidence; the exact keep rule
requires comparable EQUAL), not a code defect; re-running it
under identical rules only re-discards it. It stays in the
remaining population, named here.

Eligible: 73. All 73 carry "partial" understanding (the "full"
records were taken by IV3/IV4). Selected: the 50 smallest by
span (58–156 B), ties by address, split into five chunks of
ten (`iv5/sel-batch.json`, `iv5/sel-c1..c5.json`).

## 2. Headline result

**50 keeps, 0 discards, 0 refusals, 0 daemon aborts.** Every
keep is an exact hold against a baseline re-measured fresh in
this batch: tier equal (C-semantic throughout), comparable
equal, 0 failures, block coverage equal, and candidate .text
delta **+0 B on all 50 records**. Unsafe lines across the 50:
**1503 → 562 (−62.6%)**; unsafe blocks 50 → 388 (the standing
ports carry roughly one function-wide unsafe block each; v2
splits it into scoped single-operation helpers, the same shape
IV3 reported: blocks 151 → 253, lines −47%). Axis-2
(unsafe-rust-review grading, `iv3/audit_axis2.py`): unjustified
blocks 0 → 0 across the batch; every surviving unsafe site is
a documented `#[inline(always)]` helper, an FFI-call-only
scoped block, or a comment-justified scoped block (two files,
fn_081dc5ec and fn_082f7fec, needed explicit FFI-scope comments
added before adjudication to satisfy the grader's
justification window; sources as staged include them).

Refactored population after IV5: **149 of the 199 audited
ports** (IV3 50 + IV4 49 + IV5 50), plus the 16 already clean.

## 3. Remaining population (exact)

- Body-failures remaining: **24** = 23 eligible records never
  attempted (the larger spans of the 73) + the excluded-for-
  cause discard 0x081fcf2c.
- Naming-only: **10**, untouched (IT/IS remit).
- 149 refactored + 24 + 10 + 16 already-clean = 199. ✓

## 4. Rewrite discipline

Per record, same as IV3/IV4: scoped `#[inline(always)]`
volatile helpers with named mechanical offset constants;
register-style parameters renamed from data flow only; control
flow in safe code; frame/block zeroing as one scoped volatile
pointer-walk block; `MaybeUninit` frames kept; volatile access
order and FFI call order preserved verbatim (the gate compares
behaviour; order is part of it); chain-REFUSED idioms absent
(no `copy_from_slice`, `fill`, `sort_unstable`, dynamic slice
indexing, zero-init array literals when read, `unwrap`,
`get_unchecked`); entry names and file stems unchanged (v2
changes bodies, not identities). Helpers are self-contained
per file, following the IV3/IV4 precedent for this series;
adoption of JD's shared Rust module by these ports is a
separate per-record gated pass (JD2), not folded in here.
Where a body repeated one step (fn_0833cfc4's pop step,
fn_082b0c40's flag publish, fn_082d4914's inner-halfword
scatter), it was factored into one scoped helper with the
sequence preserved. Executed-instruction deltas are deferred
to IU snapshot 2 per the standing benchmark cadence; no
timings are claimed here.

## 5. Per-keep table

Comparable and coverage are baseline → variant (identical on
every row by the keep rule); unsafe is lines then blocks,
before → after; size is the candidate .text delta in bytes.

| address | comp. base | comp. var | cov. base | cov. var | unsafe lines | unsafe blocks | Δ.text |
|---|---|---|---|---|---|---|---|
| 0x081dc5ec | 103 | 103 | 1/1 | 1/1 | 19→4 | 1→4 | +0 |
| 0x081e5378 | 48 | 48 | 7/7 | 7/7 | 43→16 | 1→10 | +0 |
| 0x081e9ff8 | 79 | 79 | 6/6 | 6/6 | 15→5 | 1→5 | +0 |
| 0x081efe60 | 113 | 113 | 3/3 | 3/3 | 18→7 | 1→7 | +0 |
| 0x081f2e9c | 104 | 104 | 3/3 | 3/3 | 20→6 | 1→6 | +0 |
| 0x08218d80 | 79 | 79 | 13/13 | 13/13 | 41→11 | 1→5 | +0 |
| 0x0821c274 | 29 | 29 | 7/7 | 7/7 | 51→19 | 1→13 | +0 |
| 0x08228ea0 | 113 | 113 | 5/5 | 5/5 | 29→16 | 1→10 | +0 |
| 0x08239dc0 | 52 | 52 | 8/8 | 8/8 | 31→12 | 1→5 | +0 |
| 0x0823ed18 | 114 | 114 | 10/10 | 10/10 | 65→31 | 1→18 | +0 |
| 0x08245a30 | 54 | 54 | 4/4 | 4/4 | 23→7 | 1→7 | +0 |
| 0x08245aa4 | 54 | 54 | 4/4 | 4/4 | 26→7 | 1→7 | +0 |
| 0x0824b16c | 113 | 113 | 5/5 | 5/5 | 19→14 | 1→8 | +0 |
| 0x08255668 | 104 | 104 | 7/7 | 7/7 | 43→17 | 1→11 | +0 |
| 0x0825a0fc | 103 | 103 | 4/4 | 4/4 | 29→16 | 1→10 | +0 |
| 0x0825e0ec | 103 | 103 | 6/6 | 6/6 | 26→14 | 1→8 | +0 |
| 0x0826369c | 123 | 123 | 4/4 | 4/4 | 8→4 | 1→4 | +0 |
| 0x0826378c | 125 | 125 | 13/13 | 13/13 | 20→5 | 1→5 | +0 |
| 0x08264e64 | 88 | 88 | 5/5 | 5/5 | 33→23 | 1→10 | +0 |
| 0x08267e78 | 114 | 114 | 5/5 | 5/5 | 17→2 | 1→2 | +0 |
| 0x0826eba0 | 80 | 80 | 7/7 | 7/7 | 33→19 | 1→13 | +0 |
| 0x082777dc | 103 | 103 | 1/1 | 1/1 | 21→15 | 1→9 | +0 |
| 0x0827ab5c | 82 | 82 | 5/5 | 5/5 | 25→16 | 1→10 | +0 |
| 0x082867b0 | 88 | 88 | 7/7 | 7/7 | 20→7 | 1→7 | +0 |
| 0x0828bf00 | 80 | 80 | 7/7 | 7/7 | 28→6 | 1→6 | +0 |
| 0x0828f704 | 80 | 80 | 4/4 | 4/4 | 18→12 | 1→6 | +0 |
| 0x0829f4e8 | 101 | 101 | 10/10 | 10/10 | 32→9 | 1→9 | +0 |
| 0x0829fe1c | 89 | 89 | 5/5 | 5/5 | 18→7 | 1→7 | +0 |
| 0x082a0d20 | 40 | 40 | 9/9 | 9/9 | 32→13 | 1→13 | +0 |
| 0x082a0fe0 | 34 | 34 | 8/8 | 8/8 | 25→8 | 1→8 | +0 |
| 0x082a5d48 | 44 | 44 | 10/10 | 10/10 | 39→6 | 1→6 | +0 |
| 0x082b0c40 | 36 | 36 | 12/12 | 12/12 | 41→12 | 1→12 | +0 |
| 0x082b54c4 | 28 | 28 | 1/1 | 1/1 | 13→5 | 1→5 | +0 |
| 0x082cacec | 79 | 79 | 9/9 | 9/9 | 21→6 | 1→6 | +0 |
| 0x082d0d90 | 87 | 87 | 15/15 | 15/15 | 35→11 | 1→11 | +0 |
| 0x082d2da8 | 79 | 79 | 13/13 | 13/13 | 38→24 | 1→10 | +0 |
| 0x082d4914 | 22 | 22 | 1/1 | 1/1 | 40→7 | 1→7 | +0 |
| 0x082d4cc8 | 35 | 35 | 4/4 | 4/4 | 32→5 | 1→5 | +0 |
| 0x082de19c | 38 | 38 | 3/3 | 3/3 | 55→10 | 1→8 | +0 |
| 0x082ec204 | 28 | 28 | 8/8 | 8/8 | 35→2 | 1→2 | +0 |
| 0x082f7fec | 28 | 28 | 12/12 | 12/12 | 38→17 | 1→11 | +0 |
| 0x0833a06c | 35 | 35 | 15/15 | 15/15 | 71→34 | 1→14 | +0 |
| 0x0833cfc4 | 29 | 29 | 4/4 | 4/4 | 34→10 | 1→3 | +0 |
| 0x083439e0 | 18 | 18 | 6/6 | 6/6 | 22→5 | 1→5 | +0 |
| 0x0834460e | 36 | 36 | 8/8 | 8/8 | 21→4 | 1→4 | +0 |
| 0x083555cc | 35 | 35 | 1/1 | 1/1 | 22→8 | 1→8 | +0 |
| 0x0836173c | 54 | 54 | 11/11 | 11/11 | 35→2 | 1→2 | +0 |
| 0x08361ab4 | 15 | 15 | 1/1 | 1/1 | 45→35 | 1→15 | +0 |
| 0x08361c0c | 29 | 29 | 1/1 | 1/1 | 18→5 | 1→5 | +0 |
| 0x08365380 | 28 | 28 | 3/3 | 3/3 | 20→6 | 1→6 | +0 |

## §gates

(a) Payload figures vs the raw chunk tables: recomputed
programmatically from `table-c1..c5.json` and
`keep-stats.json` — 50 rows, 50 keeps, every comparable and
coverage pair equal, total .text delta 0 B, unsafe lines
1503 → 562, axis-2 unjustified 0 → 0. ✓
(b) Counts re-derived: population arithmetic in §1/§3 closes
(149 + 24 + 10 + 16 = 199); chunk tables carry 10 baseline +
10 variant rows each. ✓
(c) `make rust` clean with all 50 keeps staged (see the run
log `iv5/make-rust.log`); per-object symbol audit on the 50
touched ports, compiled with the Makefile's own configuration:
exactly one T entry symbol per object, zero references to
`__aeabi_memcpy`/`__aeabi_memset`/`__aeabi_memclr*`,
`panic_bounds_check`, `unwrap_failed`, `copy_from_slice` or
sort symbols. ✓
(d) Name scrub over the staged sources, the payload and this
file: 0 hits (pattern read from the scrub file, never
printed). ✓
(e) Confinement: `build_segment.py --model 865 --baseline
custom` → `"confinement_pass": true`, built segment sha
`3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
the standing sha, unmoved. ✓

Process note: the batch ran as a detached five-chunk pipeline
(`iv5/pipeline.sh`, baselines then variants per chunk, table
written per record); it survived one runtime restart by
relaunch — the chunk-3 variant leg re-ran and reproduced its
8 standing keeps exactly before completing the last two.
Checkpoint commits landed per chunk (setup, then chunks 1–5).
