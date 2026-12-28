# RESULTS — Task IR3: Rust port batch 3

Rust port of kept readability rewrites, third batch, under the
Task IR pipeline (`decomp/tools/fw-opt/fw_opt_driver_rs.py`,
orchestrated by `decomp/cwork/tools/ir_run.py`). A port is kept
iff the Rust candidate's verdict holds the record's live
baseline exactly: same verdict tier, equal comparable count,
0 failures, blocks covered >= baseline. Anything short is a
discard and the C stays. Size deltas are recorded per keep,
information only.

## 1. Outcome

**60 keeps of 60 attempts. 0 discards, 0 baseline exclusions,
1 refusal (recovered on retry, §5).** Every keep is an exact
hold: the Rust candidate reproduces the C baseline's
comparable count, failure count (0) and block coverage on
every record.

Cumulative Rust state: **149 of 485 rewritten records ported
(30.7%)** — IR 30 + IR2 59 + IR3 60. The denominator is the
IJ–IJ4 keep population; the IJ5/IJ6 keeps were not yet
integrated at draw time and will grow it when they land.

## 2. Population and draw

Pool: IR2's unported pool (452) minus IR2's 60 attempted
records, re-validated against the ledger (form C-semantic,
ledger source == pool source, source present and not
modified by another tranche in flight). One record dropped
at validation (0x0820ebcc, pool symbol no longer in its
source) and re-added under its current committed symbol
`update_cached_byte_if_changed__0820ebcc`: final pool 392.
Size buckets: S (<128 B) 329, M (128–255 B) 50, L (>=256 B) 13.

Draw: 78 records, stratified by size, seed 20270103, shuffled
attempt order (`decomp/cwork/ir3/draw.json`); the first 60
were attempted in four batches of 15. All 60 live baselines
reproduced the ledger standing exactly; there were no
baseline exclusions.

**FP_HARD: 0 records in the pool.** The FP Rust build class
(probe-verified in Task IR) remains unexercised by a kept
port; no FP_HARD record has entered any draw yet.

## 3. Per-batch results

| batch | keeps | C .text | Rust .text | delta |
|---|---|---|---|---|
| 1 (b1 + b1b) | 15/15 | 1,950 B | 2,092 B | +142 B |
| 2 (b2 + b2r) | 15/15 | 2,482 B | 2,784 B | +302 B |
| 3 | 15/15 | 1,524 B | 1,548 B | +24 B |
| 4 | 15/15 | 1,856 B | 1,996 B | +140 B |
| **total** | **60/60** | **7,812 B** | **8,420 B** | **+608 B (+7.8%)** |

Per-record figures are in the batch tables
(`decomp/cwork/ir3/table-b1.json`, `table-b1b.json`,
`table-b2.json`, `table-b2r.json`, `table-b3.json`,
`table-b4.json`) and in `adjudication-ir3.json`.

## 4. Naming

Task IS's naming standard had not landed at draw time (no
RESULTS-IS.md in tree), so the IR §2A rules are the operative
standard, as the brief provides. **17 of 60 ports carry a
descriptive entry name** (`descriptive__<addr>` form, resting
on referenced strings, documented constants or caller/callee
context in the shipped C); 43 keep `fn_<addr>` — no evidence
in the source supports a role name, and none was invented.
Parameters and locals carry data-flow role names where the
C supports them; the trailing forwarded argument is `ctx`
where it is one.

## 5. Incidents and recoveries

- **Batch-1 abort.** The first batch-1 run aborted at its
  9th record (0x0825d288): the baseline C compile terminated
  transiently under three-tranche contention. A solo re-run
  of the baseline reproduced the standing exactly
  (C-semantic, 103/0, 6/6). The 7 un-run records were
  re-run as batch 1b: 7/7 keeps. No standing was affected.
- **Phantom figures disregarded.** An interim progress
  summary circulated during batch 1 reported 15/15 keeps
  with per-record figures the raw table did not support
  (the table on disk held 9 rows: 8 keeps + the abort).
  Per the programme's standing discipline, the summary was
  disregarded, the C sources deleted against it were
  restored from git, and every staging decision in this
  batch was re-derived from the tables on disk.
- **Service restart.** The first batch-2 invocation was
  killed by a service restart before any table was written;
  the batch was re-run clean (14 keeps + the refusal below).
- **Refusal 0x081ccf70, recovered.** First attempt refused:
  rustc `overflowing_literals` — the address literal
  0xA2130C00 in arithmetic-as-pointer-cast position inferred
  as i32. Fixed with explicit `u32` suffixes (and the same
  fix applied preventively to three batch-4 ports using
  0xB0010000 arithmetic); solo re-run: exact hold, keep
  (+32 B). The C never moved.

## 6. Portability additions

- Address literals >= 0x80000000 in an arithmetic expression
  cast to a pointer need an explicit `u32` suffix; as plain
  call arguments they are pinned by the extern signature.
- Multi-byte accesses at odd offsets use
  `read_unaligned`/`write_unaligned` (0x081f67d4 halfword at
  +5, word at +1003 in 0x08274d3c), extending the IR2
  pattern.
- Indirect calls through table words: transmute the loaded
  word to an `extern "C" fn(u32, u32, u32, u32) -> u32` and
  call it (0x0821fd24, 0x08249c34) — compiles to the C's
  cast-call form.
- A C function-local static frame is mirrored as a
  `static mut` array (0x08258c10); a file-static helper
  state cell likewise (0x081ccf70's carry cell).
- ARM register-count shifts (the C's `& 0xFF` masks) are
  explicit helpers: count >= 32 yields 0 (0x082afe70).

## 7. Throughput

Chain time 3,009.8 s over 62 adjudications (60 keeps, 1
refusal, 1 abort row): baseline 1,490.3 s, variant 1,519.5 s,
≈ 48.5 s/record — against IR2's ≈ 19 s/record, the
difference being three-tranche contention on this box
(IJ5/IJ6/IS ran concurrently throughout). End-to-end ≈ 70
minutes for the 60-record batch including both incident
recoveries, ≈ 51 keeps/hour wall-clock.

## 8. Gates (Ship-It (a)–(e))

(a) **Payload figures vs raw tables:** `adjudication-ir3.json`
(60 entries) was generated from the six batch tables by
`decomp/cwork/ir3/make_payload.py` with the hold asserts
inline; an independent sample check re-parsed 7 of 60
entries (11.7%) and matched comparable/blocks/byte figures
and source paths against the tables exactly.
(b) **Counts re-derived:** keeps 60 = 8 (b1) + 7 (b1b) + 14
(b2) + 1 (b2r) + 15 (b3) + 15 (b4), counted from the tables
on disk; size totals re-summed from the same tables
(7,812 -> 8,420 B).
(c) **`make rust` + symbol audit:** `make rust` compiles all
149 ports (IR + IR2 + IR3) with exit 0, no errors (two IR3
files carry benign dead-assignment warnings that mirror the
C's own dead stores). Per-object audit over the 60 IR3
objects: each defines exactly its entry symbol, the
undefined surface is exactly its `ext_` callees, and no
`__aeabi_(f|d)` symbols appear anywhere.
(d) **Name scrub:** 0 occurrences of the maintainer's
personal name across `decomp/src/rust/`, `decomp/cwork/ir3/`
and `adjudication-ir3.json`.
(e) **Confinement:** with all 60 keeps staged,
`build_segment.py --model 865 --baseline custom` reports
`"confinement_pass": true` (8,012 diff bytes, all inside the
change set, none outside). The ported records are not
segment-placed, so the built segment is unchanged by the
ports themselves; no package was built.

Payload: `decomp/cwork/adjudication-ir3.json` — 60 PROMOTE
restatements, form C-semantic unchanged, sources repointed
at `src/rust/<entry>.rs`, for the parent's ledger merge.
