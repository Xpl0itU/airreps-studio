# RESULTS — Task IR4 (Rust port batch 4)

Rust port of readability-rewritten S865 records, batch 4, under the
Task IR pipeline (RESULTS-IR.md is the design of record) and the two
2026-12-28 maintainer steers (human-written Rust; understanding-first).
All figures below are re-derived from the batch tables on disk
(`decomp/cwork/ir4/table-b{1,2,2b,3,4}.json`); the payload
`decomp/cwork/adjudication-ir4.json` is script-generated from those
tables by `decomp/cwork/ir4/make_payload.py`.

## 1. Outcome

- **60 attempts, 60 keeps, 0 discards, 0 baseline exclusions.**
  Every live baseline reproduced the ledger standing exactly, and
  every Rust variant held it exactly (verdict tier equal, comparable
  equal, 0 failures, blocks covered equal).
- **1 refusal, recovered:** 0x082075e8's first variant used
  `copy_from_slice` for a two-byte buffer fill; the chain refused the
  core helper symbol (not an `ext_` binding). The port now writes the
  two bytes directly; the re-run (table-b2b) holds exactly. Counted
  as a keep, with the refusal recorded here and in the run logs.
- Per-batch size deltas (information only, never the gate):
  b1 C 1,452 B → Rust 1,544 B (+92); b2 C 2,318 B → Rust 2,166 B
  (−152); b3 C 1,874 B → Rust 1,908 B (+34); b4 C 1,548 B → Rust
  1,624 B (+76). **Total: C candidate .text 7,192 B → Rust 7,242 B
  (+50 B, +0.7%).**
- Chain time: 2,428 s of adjudication for 60 records (≈40 s/record
  under three-tranche contention). Wall time ≈2.5 h including the
  steer-driven rewrites of batches 2–4 (§6).
- No .CUSTOM package was built from these ports (flag-before-package
  rule); the ports are not segment-placed (build_segment cannot
  consume Rust — the standing IR §2 limit), so the live packages are
  unaffected.

## 2. Population, pool, draw

- Eligible population at draw time: integrated readability keeps not
  already ported, span ≥ 40 B, not segment-placed. The builder
  (`decomp/cwork/ir4/build_pool.py`) validated every candidate
  against the ledger (payload task match, form C-semantic, source
  present and git-clean, entry symbol derivable, build config).
- **Pool: 331 records** (IJ 35, IJ2 99, IJ3 91, IJ4 106), size
  buckets S (<128 B) 276 / M (128–255 B) 45 / L (≥256 B) 10, all
  with chain recipe gcc13@-Os.
- Drop accounting (full detail in `pool-dropped.json`):
  - IJ5's 150 integrated keeps: **all excluded by the span rule**
    (spans 2–30 B — small C-byte wrappers/thunks).
  - IJ6 keeps: not integrated at draw time (no payload) — excluded.
  - IJ7 keeps: not integrated at draw time (ledger still shows
    by=Task AE2 / C-byte) — excluded.
  - Already ported by IR/IR2/IR3: 149.
  - Source-missing 3: 0x081ceac8, 0x082454dc, 0x08279960 (ledger .c
    path absent — Task IS renames; excluded rather than chased).
  - Symbol-candidates=0: 2 (0x08285538, 0x082b2a48 — the IH records,
    whose definitions don't match the entry-pattern).
- Draw: stratified proportional sample of 84 (S 70 / M 11 / L 3),
  seed 20270105, attempt order shuffled with the same seed
  (`make_draw.py`, `draw.json`). The first 60 drawn records were
  attempted in order; no continuation down the draw was needed.
- **FP_HARD: 0 records in the pool and 0 in the draw.** The FP Rust
  build class remains probe-verified but unexercised by any kept
  port (149 + 60 = 209 ports, none FP_HARD).

## 3. Naming and understanding (steers of 2026-12-28)

- 8 records had been renamed by Task IS before porting and were
  ported under their current integrated symbols:
  init_record_ffff_fields__081f4838, state_byte_transition__082b8a94,
  count_matching_records__081eb1b8,
  map_arg_one_to_four_else_neg1__081d9e5c,
  timestamp_pair_difference__0835ea44,
  append_bytes_and_forward_block__082b08f8,
  get_buffer_fill_tail_fields__082b4a98,
  get_buffer_write_header__082abfe4.
- **Named 33 of 60** (descriptive part on traced mechanics, per
  §2A); 27 keep `fn_<addr>` with the reason recorded in each port's
  header (mechanics traced, purpose not established).
- Understanding grades (per port, in the port headers and in
  `port-meta-b234.json`): batch 1 (15 ports) predates the two steers
  and is transliteration-style — gated exact, refactor is Task IV's
  remit. Batches 2–4 (45 ports): **27 full / 18 partial**. The one
  fully safe port is map_arg_one_to_four_else_neg1__081d9e5c (pure
  mapping, 0 unsafe blocks). Unsafe-block counts for batches 2–4:
  42 ports with exactly 1 block (the FFI/raw-memory boundary, incl.
  the frame model), 0x082d057c with 2 (its sh_lsl carry cell mirrors
  the C's own static — an internal unsafe that cannot be modelled
  safely because the C's helper contract writes the cell), and
  0x0836382c with 3 (two `unsafe fn` register helpers plus the main
  boundary block). Every other unsafe is at a genuinely raw surface:
  fixed addresses, caller buffers of unprovable extent, MMIO, or the
  chain's frame model — each block carries its why-comment.
- Per the 2026-12-28 09:20 directive, IR4 keeps the current symbol
  mechanics (fn_<addr> / descriptive__<addr>); the clean-name
  migration is Task IT's, with full re-gating there. No local
  clean-name scheme was invented.

## 4. Portability additions (vs IR–IR3)

- A local buffer modelled as a safe `[u8; 8]` array with its address
  taken only at the FFI boundary (0x082075e8) — after the
  `copy_from_slice` refusal, the fill is two plain byte writes; core
  slice helpers are a refusal class in this chain.
- An address-taken local cell modelled as a plain Rust local
  (0x083439e0): the setup callee writes it through the boundary, the
  second callee receives its value — no raw frame slot needed.
- Register pulse pairs factored as `unsafe fn` helpers over an MMIO
  block (0x0836382c), preserving set/clear order exactly.
- State machines written as `match` on the state byte where the C's
  branch order is preserved (0x082b8a94, 0x082c2154, 0x082cac18).
- A discarded-but-volatile read preserved explicitly in state 2 of
  0x082c2154 (the C reads and drops the byte; the read is
  observable).

## 5. Cumulative Rust state

- **209 of 485 IJ–IJ4 readability keeps ported (43.1%)**; against
  the full integrated rewritten population (485 + IJ5's 150 = 635),
  **209 of 635 (32.9%)**. IJ5's keeps are all span < 40 B and outside
  this batch's pool definition; IJ6/IJ7 keeps will grow the
  denominator when the parent integrates them.
- Census context (unchanged by this task): S865 7,238 in C of
  11,228 active census rows; the ledger merge of this payload
  restates the 60 records' sources to `src/rust/*.rs` under the
  parent's integration.

## 6. Incidents

1. **Summary-derived transcription notes proved unreliable.** The
   pre-compaction working notes for batches 2–4 misdescribed
   several records (0x082f7fec's validation set and record layout,
   0x081d6d98, 0x0834615c, 0x08254a44, 0x081fcf2c, 0x0820f2dc,
   0x08308ad0 entirely). Every batch 2–4 port was therefore
   re-derived from the shipped C source file on disk before
   gating, and two early misreadings (a filtered grep that dropped
   multi-line statements in 0x08256e44; the wrong callee argument in
   an 0x082075e8 draft) were caught by the same re-read. No gated
   port rests on a summary.
2. **Shared-index sweeps (concurrency).** 13 of batch 1's 15 C
   deletions landed inside IJ6's checkpoint af83c896; batch 2's C
   deletions were restored once by concurrent work and re-removed,
   with the final state verified by `git ls-tree` after every
   staging commit. Steer-0 draft .rs files were likewise swept into
   history by other checkpoints; the superseded drafts were removed
   by the rename commits. Final tree state is verified in §gates.
3. **Maintainer steers mid-batch.** Batch 1 was already gated when
   the human-written-Rust steer arrived; batches 2–4 were rewritten
   to that bar, then to the understanding-first bar, before gating.
   Batch 1 stands as gated (Task IV refactors it).

## gates

- **(a) Payload figures vs raw tables:** the payload is generated
  by script from the five batch tables with internal asserts
  (comparable equal, 0 failures, blocks covered ≥ baseline, blocks
  total equal); an independent 6-entry sample (10%) re-derived the
  proof fragments from the tables and matched the payload verbatim
  (6/6).
- **(b) Counts re-derived:** 60 keeps / 0 discards / 0 baseline
  exclusions / 1 recovered refusal, and the §1 size totals,
  recomputed from the tables on disk by a separate snippet.
- **(c) Set-wide compile + symbol audit:** `make rust` exit 0 over
  all 209 ports. Per-object nm audit of the 60 IR4 objects: the
  only defined text symbol in each is its entry symbol; undefined
  symbols are exclusively `ext_` callees; no `__aeabi_(f|d)`
  libcalls. 60/60 clean.
- **(d) Name scrub:** 0 matches for the maintainer's personal name
  across `decomp/src/rust`, `decomp/cwork/ir4` and the payload.
- **(e) Confinement:** with all 60 keeps staged (C sources of
  record removed, .rs in place),
  `python3 decomp/tools/build_segment.py --model 865 --baseline
  custom` reports `"confinement_pass": true`.
