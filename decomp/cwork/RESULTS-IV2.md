# RESULTS-IV2 — Rust quality refactor, batch 2

Task IV2, 2026-12-28. Population: the 89 unattempted
shortfalls from the Task IV audit (`iv/iv-audit.json`)
after batch 1's 50, IT's 3 pilot records excluded as
before. Batch: the 60 smallest by record size (54..132 B),
all partial-understanding, none carrying an IS/IS2 entry
name decision. Method and gate identical to batch 1:
baseline = the current port's standing measured fresh
through `fw_opt_driver_rs.py`; keep iff the refactor's
tier ≥ baseline, comparable equal, 0 failures, blocks
covered ≥ baseline. A refactor that does not hold is
discarded and the current port stands. The ledger is
untouched; keeps are restated in
`decomp/cwork/adjudication-iv2.json` for the parent's
integration.

## 1. Outcome

**60 attempted, 60 keeps, 0 discards, 0 refusals.**
Every record's standing is C-semantic before and after,
with identical comparable counts and full block coverage
(tables: `decomp/cwork/iv2/tables/table-b1..b4.json`).

| Chunk | Records | Keeps | Standard |
|---|---|---|---|
| 1 | 15 | 15 | batch-1 bar |
| 2 | 15 | 15 | batch-1 bar |
| 3 | 15 | 15 | idiom standard v2 |
| 4 | 15 | 15 | idiom standard v2 |

## 2. The v2 steer, as applied

The maintainer's steer of 2026-12-28 11:46 arrived
mid-batch. Chunks 1–2 (30 records) were already gated
under the batch-1 bar when `RESULTS-IX.md` and
`docs/rust-idiom-standard.md` landed; those keeps stand
and the v2 pass revisits them (the payload verdicts say
so per record). Every refactor not yet gated — chunks
3–4, 30 records — was rewritten to idiom standard v2
before its variant leg ran: scoped `#[inline(always)]`
volatile helpers (one raw operation each), control flow
entirely in safe code, one scoped block per FFI call or
call group, named offset constants for sparse layouts,
byte reconstruction for the one buffer word store
(fn_0826c8e8), genuine unaligned accesses kept where the
standard keeps them (fn_081f67d4, fn_08266534,
fn_08357fac). All 30 v2 variants held their baselines
exactly.

## 3. Unsafe and size

Counted on the source files by the batch's counter
(blocks / source lines inside unsafe blocks):

| Set | Blocks before → after | Lines before → after |
|---|---|---|
| Chunks 1–2 (30) | 37 → 154 | 604 → 444 |
| Chunks 3–4 (30, v2) | 30 → 242 | 1,071 → 213 |
| Batch total (60) | 67 → 396 | 1,675 → 657 |

Block counts rise because the one function-wide block
per port is split into per-operation scopes and helpers;
lines inside unsafe fall 61% overall and 80% on the v2
chunks.

Candidate `.text` size deltas (information only, from
the raw tables): net **+28 B** over 60 records; 54
records at +0; the rest: 0x082bb9d0 −8, 0x08201074 −4,
0x082b3e56 +2, 0x08365cf4 +2, 0x081e95cc +4,
0x081cb26c +32.

Instruction-count deltas are **deferred**: RESULTS-IU
had not landed when this batch gated (checked at
write-up; `decomp/cwork/RESULTS-IU.md` absent), as in
batch 1.

## 4. Naming

Entry symbols unchanged for all 60: this population
carries no IS/IS2 entry decisions, and clean-name
migration is IT's. Within the bodies: parameters renamed
from traced data flow (unused slots `_unusedN`), locals
renamed throughout, register-tracked values named as
tracked values with the reason in the header
(fn_08201074's flow_arg, fn_08249c34's tracked,
fn_08270758's tracked_arg1/arg2/result, fn_0827de70's
tracked_tail), and every header gained a traced
"What it does" paragraph. fn_0826c8e8 and fn_08266534
keep `fn_` entries with the withdrawn-name note, per
RESULTS-IR §5.

## 5. Cumulative refactor state

Of the audit's 139-record refactor population:
batch 1 refactored 50, batch 2 refactored 60 —
**110 of 139 done; 29 remain for batch 3**, which also
inherits the v2 revisits of this batch's 30 pre-v2 keeps
and batch 1's 50.

## 6. Run notes

A service restart killed the first wave of runner
processes mid-flight. No verdict rests on a killed run:
every table row on disk was written by a completed
driver invocation, the five chunk-1 baselines and seven
chunk-3 baselines that had not completed were measured
fresh in recovery runs (tables table-b1b/b3b), and the
two single-record variant legs were re-run
(table-b1c/b2b). Tables were then merged by address into
the canonical table-b1..b4.json; the merge is verified
in gate (a).

## gates

Ship-It gates for this tranche:

(a) **Payload vs raw tables.** All 60 payload rows
re-derived from the raw tables by script (not sampled):
verdict figures, comparable/failure/block counts, unsafe
counts and size deltas match the tables exactly, and
every shipped source under `decomp/src/rust/` is
byte-identical to the variant file that was gated.
0 mismatches.
(b) **Counts re-derived.** Decisions re-counted from
the merged tables: 60 rows, 60 keeps, 0 discards,
0 refusals. Unsafe totals and size deltas re-derived
from the sources and tables (§3).
(c) **`make rust` / symbol audit.** Full-tree
`make rust` completed clean over all 273 ports (the
loop reaches the alphabetically last file; 0 error
diagnostics; two earlier attempts were cut short by
rustc processes killed under cross-tranche contention,
no diagnostics emitted, both times on files outside
this batch). Independently, all 60 touched ports were
compiled with the chain's rustc configuration and
audited per object: each object defines exactly its
entry symbol, its undefined surface is a subset of the
record's own `ext_` callees, and no `__aeabi_` symbol
appears. 60/60 clean.
(d) **Name scrub.** 0 matches for the maintainer's
personal name across `decomp/cwork/iv2/`,
`decomp/cwork/adjudication-iv2.json`, this report and
the 60 touched sources.
(e) **Confinement.** `build_segment.py --model 865
--baseline custom` with all 60 keeps staged:
`"confinement_pass": true`, built sha256 unchanged at
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
(Rust ports are not segment-placed).
