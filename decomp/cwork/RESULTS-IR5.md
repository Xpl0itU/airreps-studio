# RESULTS-IR5 — Rust port batch 5

Task IR5, 2026-12-28. Pool: IJ–IJ4 readability keeps not
already ported, span ≥ 40 B, stratified draw seed 20270106.
Gate: exact hold only (tier ≥ baseline, comparable equal,
0 failures, blocks covered ≥ baseline), via
`decomp/cwork/tools/ir_run.py` + `fw_opt_driver_rs.py`
(incumbent tools; no IW variant adopted — RESULTS-IW's
outcomes are opt-in and no default was flipped). The
ledger is untouched; keeps are restated in
`decomp/cwork/adjudication-ir5.json` for the parent's
integration.

## 1. Outcome

- Pool: **274 records** (ij 31, ij2 79, ij3 76, ij4 88;
  buckets S <128 B: 229, M 128–255 B: 38, L ≥256 B: 7;
  all gcc13@-Os). Bookkeeping: rows restated by Task IS
  count as IJ–IJ4 keeps (they are; IR4 ported 8 of them);
  485 = 209 already ported + 71 IS-restated + 2
  symbol-candidates=0 (the IH pair 0x08285538,
  0x082b2a48, excluded as in every IR pool) + 274 − 71
  overlap reconciles in `pool.json`/`pool-dropped.json`.
  IJ5's 150 keeps all fall to the span rule, as in IR4.
- Draw: 84 records (S 70 / M 12 / L 2), seed 20270106.
- Attempted: **60 distinct records** (draw order, walking
  past the four IT-deferred records of §8).
- **Keeps: 60 of 60.** Discards: 0. Baseline exclusions:
  0. Refusals: 1, recovered (§6). Deferred without an
  adjudication: 4, all named in §8 (standings untouched).

## 2. Per-batch figures (from the tables on disk)

| batch | rows | keeps | C .text | Rust .text | Δ | chain wall |
|---|---|---|---|---|---|---|
| 1 | 15 | 15 | 2,000 | 2,050 | +50 | 1,143.9 s |
| 2 | 13 | 13 | 1,838 | 1,860 | +22 | 1,333.4 s |
| 3 | 15 | 15 | 1,618 | 1,748 | +130 | 744.6 s |
| 4 | 15 | 14 + 1 refused | 1,470 | 1,590 | +120 | 2,017.6 s |
| 5 | 2 | 1 + 1 abort | 124 | 110 | −14 | 320.2 s |
| 5b | 2 | 2 | 528 | 474 | −54 | 113.2 s |

Totals over the 60 keeps: **C 7,578 B → Rust 7,832 B
(+254 B, +3.4%)** — information only, never the gate.
Chain time over the six tables: 5,672.9 s for 62 rows
(60 keeps, 1 refusal, 1 abort), under five-tranche
contention on a ~1.5-core box.

## 3. Naming

13 of 60 keep a descriptive name (11 carried from Task
IS; 2 new from full understanding in this batch:
`pack_fields_and_send__0824511c`,
`state_byte_step__082c5d40`); 47 keep `fn_<addr>` — the
mechanics were fully traced but the semantics are not
established, and no name was invented. Current
`descriptive__<addr>` mechanics kept throughout, per the
brief; IT's clean-name migration re-gates names later.

## 4. Understanding and unsafe accounting

From `port-meta-b1..b5.json`: understanding **full 13 /
partial 47**. Unsafe: **exactly 1 block per port, 60
total, all at the FFI/raw boundary** (callee calls,
volatile accesses to fixed addresses, caller buffers and
the chain's frame model), each why-commented. No
internal unsafe was needed in this batch — the three
records whose C keeps state in a function-local static
frame (0x0826eba0, 0x08218d80, 0x0829afd0) model it as
a `static mut` frame accessed only inside the same
single boundary block, as in IR4.

## 5. FP_HARD census

FP_HARD records in the eligible pool: **0**. In the
draw: **0**. Among all 485 IJ–IJ4 keeps (current C
sources scanned for `_f32`/`_u32f`): **0**. The FP Rust
build class (thumbv7em-none-eabihf) remains designed and
probe-verified but **unexercised by any kept port after
five batches** — there is no FP record in the population
to exercise it on.

## 6. Portability findings

- **Zero-initialised Rust arrays are refused.**
  0x081efe60's `let mut fbuf = [0u32; 5]` lowered to
  `__aeabi_memclr4`, which the chain's link step refuses
  (undefined symbol beyond the `ext_` surface). Fix:
  `MaybeUninit<[u32; 5]>` with every element written
  before the address escapes — the same discipline as
  the C-side zero-init memset lesson. Re-gated: keep
  (113/0, 3/3, 124 → 110 B). This is the batch's one
  refusal; it was variant-side only, the baseline had
  reproduced exactly.
- u32 division is not a refusal class on this target:
  0x083610fc (two divisions by variables — hardware
  UDIV) and 0x082b99c8 (signed division by a constant —
  magic-multiply) both gated as keeps with no libcall.

## 7. The IX idiom-standard-v2 steer (2026-12-28 11:46)

Timeline, from file and commit timestamps: the steer
arrived 11:46 CET; RESULTS-IX's draft standard landed
12:09 CET (file mtime; committed f9e7a039, 12:23 CET)
while batch 5's gate runs were in flight. All 60 IR5
ports were written and submitted to the gate under the
standing (v1) bar before the draft landed; batches 1–4
(57 records) were fully gated before it. The three
batch-5 records (0x081efe60, 0x0829afd0, 0x082434b8)
were inside runs launched pre-draft and are the
boundary case: they stand as gated, named here for the
later v2 pass, rather than re-ported mid-run against a
draft — IX was still in flight at IR5 close (checkpoint
2; its idiom table and payload were not yet on disk),
so no final v2 standard existed to adopt. Nothing in
IR5 waited on IX.

## 8. IT clean-name interaction (the four deferred records)

IT's pilot renames were staged in the shared index
mid-batch-1: the C sources of 0x08230c26 (batch 1),
0x081ec024 and 0x082e8c66 (batch 2), 0x081d7228 (draw
idx 58) and 0x083445d8 (idx 62) disappeared from their
ledger paths. Handling per record:

- 0x08230c26 and 0x081fc234 were adjudicated **keeps**
  (batch 1's surviving run completed before/around the
  rename; the table on disk is the record). Their C
  sources were NOT removed by IR5 — IT's integration
  (fe4d77b8) has since migrated both to clean names as
  C keeps. **Integration note for the parent:** the IR5
  payload repoints these two rows at the suffixed .rs
  files (`bytes_to_hex_ascii__08230c26.rs`,
  `parallel_table_first_mismatch__081fc234.rs`, both
  committed and gated); if the parent prefers them under
  clean .rs names via IT's registry, that is a rename of
  two already-gated ports, not a re-gate.
- 0x081ec024, 0x082e8c66: ports written, **not gated**
  (baselines could not run against the renamed-away
  paths). Both records now stand as C-semantic keeps
  under IT's clean names; the suffixed-symbol ports are
  preserved ungated in `decomp/cwork/ir5/deferred/` as
  transcription references for a future clean-name batch.
- 0x081d7228, 0x083445d8: never ported (drawn, then
  found inside IT's pilot); now C keeps under clean
  names. Not counted as attempts.

## 9. Incidents

- **Phantom batch-1 notice, disregarded.** The first
  batch-1 run's completion notice claimed 15/15 keeps
  with totals C 2,510 → Rust 2,690 B, but no table
  existed on disk afterwards. Per the standing rule the
  figures were disregarded. The surviving evidence is
  two real runs: run A aborted at 0x08230c26 (its C
  source renamed away by IT mid-run; table with 7 keeps
  + ABORT row), run B completed the full batch (table
  with 15 keeps). The first 7 rows agree exactly across
  both runs. Disk totals for batch 1: C 2,000 → Rust
  2,050 — the phantom figures appear nowhere in this
  report's numbers.
- **Transient baseline failure, retried.** Batch 5's
  first run aborted on 0x0829afd0's baseline with a
  cprobe "compilation terminated" (compiler subprocess
  killed under contention). The retry reproduced the
  baseline and the port kept exactly.
- **Runtime restart killed the first batch-5b run**
  after 0x0829afd0's keep line reached the log but
  before the table was written. The log-only keep was
  NOT counted; the re-run produced `table-b5b.json` on
  disk (2 keeps, figures identical for 0x0829afd0).
- **Shared-index sweep.** Checkpoint 5's staged files
  (batch 5's three .rs, three C deletions, sel/table/
  meta artefacts) were committed inside Task IV's
  checkpoint commit 4631e4dd. Final state verified by
  `git ls-tree`: all batch-5 keeps and artefacts are at
  HEAD; nothing was lost or duplicated.
- One port (fn_0833cfc4) was initially written as a
  stub in error and rewritten in full from the C source
  before any adjudication; the gated file is the full
  transcription.

## 10. Cumulative Rust state

269 of 485 IJ–IJ4 readability keeps ported (**55.5%**);
269 of the wider 635 integrated rewritten records
(485 + IJ5's 150) (**42.4%**). IJ6's keeps are not yet
integrated (no adjudication-ij6.json on disk at close),
so the wider denominator is unchanged from IR4's close.
`decomp/src/rust/` holds 269 ports.

## §gates (Ship-It (a)–(e))

- (a) Payload figures vs raw tables: all 13 named rows
  plus every 5th row (20 rows sampled) re-checked
  against `table-b*.json` — comparable, blocks and both
  .text figures match the proof texts exactly; payload
  address set == table keep set (60).
- (b) Counts re-derived from the raw tables by a
  separate snippet: 60 keeps, 0 discards, size totals
  C 7,578 → Rust 7,832 (+254), chain wall 5,672.9 s —
  as reported in §2.
- (c) `make rust` exit 0 over all 269 ports in
  `decomp/src/rust/`; per-object nm audit of all 60 IR5
  objects: the only defined text symbol is the entry
  symbol, undefined symbols ⊆ `ext_` callees, no
  `__aeabi_(f|d)` libcalls.
- (d) Name scrub: 0 matches across `decomp/src/rust`,
  `decomp/cwork/ir5` and the payload.
- (e) Confinement: `build_segment.py --model 865
  --baseline custom` → `"confinement_pass": true` with
  all keeps in the tree. No .CUSTOM package was built
  from these ports (ports are not segment-placed —
  standing limit); live .CUSTOM stays v3/v3/v2.
