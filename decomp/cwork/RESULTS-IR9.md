# RESULTS-IR9 — Rust port batch 9: the final draw of the IJ–IJ4 pool

Task IR9 (2026-12-28/29). The last 32 unattempted records of the
485-record IJ–IJ4 readability pool (draw positions 61–92 of IR8's
draw, 0x08258c5c … 0x08365c28, same order; the pool was not widened).
All 32 were ported to v2-native Rust and gated in seven checkpoint
chunks (b1a–b3a), each committed and pushed before the next began.

**Result: 32 attempted, 32 keeps, 0 discards, 0 refusals,
0 baseline exclusions.** Every keep is an exact hold: variant tier
equal to the standing (C-semantic for all 32), comparable counts
equal to the fresh baseline, 0 failures, blocks covered ≥ baseline
with blocks_total equal. Payload: `decomp/cwork/adjudication-ir9.json`
(32 PROMOTE restatements, form unchanged, source repointed at
`src/rust/<symbol>.rs`). The ledger was not touched by this task.

## Pool closing census (the IJ–IJ4 Rust port series is complete)

485 = **480 ports landed** (448 through IR8 + 32 IR9 keeps)
\+ **5 named non-ports**, no remainder:

| Class | Records |
|---|---|
| Standing exclusion — callee `build_and_send_record_3` still unnamed in the registry (IR8 re-verified) | 0x08209d9c |
| Standing exclusion — baseline coverage-partial on the shipped C | 0x082f7ec0 |
| IR7 stack-geometry discard (gate bytes read from the harness-poked stack-argument area above the C frame; not re-attempted under the same harness geometry) | 0x08223954 |
| IR7 source-not-c pool drops | 0x0835be7c, 0x08364062 |
| IR9 discards / refusals / baseline exclusions | none |

480 + 5 = 485. The census closes exactly.

## Per-record results

C / Rust `.text` are the chain's candidate figures from the chunk
tables (`decomp/cwork/ir9/table-<chunk>.json`); comparable and
blocks are the variant leg's (identical to the baseline leg's in
every row). Understanding and unsafe-block counts are per port
(`port-meta-<chunk>.json`; unsafe counted mechanically as
`unsafe {` occurrences in the port source).

| Address | Symbol | Src | C .text | Rust .text | Comparable | Blocks | Understanding | unsafe |
|---|---|---|---|---|---|---|---|---|
| 0x08258c5c | fn_08258c5c | IJ2 | 68 | 80 | 104 | 3/3 | partial | 3 |
| 0x0825ef5c | update_cached_byte_if_changed__0825ef5c | IJ4 | 48 | 52 | 113 | 4/4 | full | 1 |
| 0x08262a68 | fn_08262a68 | IJ4 | 68 | 60 | 80 | 4/4 | partial | 2 |
| 0x08262d04 | fn_08262d04 | IJ2 | 192 | 244 | 8 | 12/12 | partial | 7 |
| 0x0826ef6c | fn_0826ef6c | IJ2 | 160 | 216 | 45 | 7/7 | partial | 5 |
| 0x0826f5b0 | fn_0826f5b0 | IJ2 | 56 | 88 | 28 | 1/1 | partial | 2 |
| 0x08277cc4 | fn_08277cc4 | IJ3 | 96 | 100 | 103 | 1/1 | partial | 3 |
| 0x0827acc0 | fn_0827acc0 | IJ2 | 208 | 246 | 58 | 8/8 | partial | 8 |
| 0x0827eeb0 | fn_0827eeb0 | IJ2 | 176 | 202 | 103 | 1/1 | partial | 9 |
| 0x0828662c | pack_two_fields_word__0828662c | IJ4 | 44 | 50 | 103 | 1/1 | full | 1 |
| 0x08294bc0 | build_frame_record_dispatch__08294bc0 | IJ4 | 104 | 114 | 79 | 1/1 | full | 4 |
| 0x082969e8 | fn_082969e8 | IJ2 | 192 | 170 | 103 | 5/5 | partial | 6 |
| 0x0829ed10 | fn_0829ed10 | IJ4 | 108 | 128 | 82 | 6/6 | partial | 5 |
| 0x082a32d0 | fn_082a32d0 | IJ3 | 72 | 86 | 28 | 3/3 | partial | 0 |
| 0x082a5498 | fn_082a5498 | IJ3 | 204 | 222 | 105 | 8/8 | partial | 9 |
| 0x082a6a94 | fn_082a6a94 | IJ4 | 104 | 98 | 104 | 4/4 | partial | 3 |
| 0x082a6ea4 | fn_082a6ea4 | IJ | 84 | 90 | 29 | 4/4 | partial | 4 |
| 0x082aeb40 | index_code_table_write | IJ4 | 28 | 36 | 80 | 9/9 | full | 0 |
| 0x082b5eee | distribute_offsets_four_records | IJ2 | 74 | 72 | 29 | 9/9 | full | 0 |
| 0x082b8f64 | fn_082b8f64 | IJ4 | 84 | 72 | 21 | 1/1 | partial | 1 |
| 0x082ce82c | fn_082ce82c | IJ | 280 | 288 | 79 | 13/13 | partial | 12 |
| 0x082d2250 | fn_082d2250 | IJ2 | 132 | 150 | 41 | 9/9 | partial | 9 |
| 0x082d4b00 | get_buffer_write_header__082d4b00 | IJ3 | 34 | 34 | 31 | 3/3 | full | 1 |
| 0x082e4570 | fn_082e4570 | IJ | 424 | 428 | 8 | 6/6 | partial | 10 |
| 0x082e5e74 | fn_082e5e74 | IJ3 | 128 | 136 | 35 | 1/1 | partial | 0 |
| 0x082e6690 | copy_split_for_short_lengths__082e6690 | IJ | 104 | 112 | 29 | 4/4 | full | 5 |
| 0x082fcedc | alloc_five_word_table_slot__082fcedc | IJ | 80 | 96 | 45 | 7/7 | full | 3 |
| 0x0833b188 | fn_0833b188 | IJ2 | 36 | 42 | 35 | 1/1 | partial | 2 |
| 0x0835b94c | register_value_two_slot_table__0835b94c | IJ2 | 68 | 76 | 47 | 9/9 | full | 1 |
| 0x0835f558 | fn_0835f558 | IJ3 | 152 | 160 | 29 | 4/4 | partial | 4 |
| 0x0836258c | fn_0836258c | IJ4 | 84 | 92 | 35 | 3/3 | partial | 2 |
| 0x08365c28 | fn_08365c28 | IJ2 | 228 | 210 | 73 | 16/16 | partial | 0 |

Batch totals: C candidate .text 3,920 B → Rust candidate .text
4,250 B (+330 B over 32 records). Understanding: 9 full, 23 partial
(the partial ports' mechanisms are traced in their header docs; the
records' meanings are not established, so those entries keep their
fn_ names). Unsafe blocks: 122 across the 32 ports, each one an FFI
call or a raw frame/memory operation per the v2 standard; no port
introduces a refused-class symbol.

## Discipline notes

- Ports follow the Task IX idiom standard v2 and the IX
  compatibility table: chain-REFUSED idioms (`copy_from_slice`,
  slice `fill`, `sort_unstable`, dynamic slice indexing, `unwrap`,
  zero-init array literals when read, `get_unchecked`) appear in no
  port; the per-object symbol audit for every port shows exactly one
  defined entry symbol and an undefined surface of `ext_<addr>`
  bindings only (one port, fn_082a32d0, has no undefined symbols at
  all).
- Shared-module discipline: all memory access goes through the
  existing helpers in `decomp/src/rust/shared/mod.rs`; IR9 added no
  new shared helpers and pasted no private copies of existing ones.
  Two ports carry a private `#[inline(always)]` helper whose body
  exists nowhere in the shared module (fn_082a32d0's byte
  sign-extension, fn_082a5498's byte gather) — differing bodies under
  their own names, per the JD rule.
- Widened remit (bug/inefficiency review while porting): no defect
  and no behaviour-changing fix candidate was found in any of the 32
  C originals. Two C quirks were transcribed exactly rather than
  "fixed": the duplicated halfword load in fn_08365c28 (the same
  table entry loaded twice into the two halves of one device word)
  and the guarded signed divisions whose zero-divisor arms yield 0.
  **Deliberate divergences: none.**

## Environment incidents (none affected a verdict)

- The shared fork-rewrite tree was mid-rebase with other tranches'
  work, so IR9 ran in its own worktree (`ir9-wt`, branch `ir9`)
  created from origin/main.
- A fresh worktree has no admitted ae2run daemon binary; the first
  gate run stalled in the cold GV recovery build. Fixed by copying
  the admitted v2 daemon tree and `admitted.json` from the main
  tree; `ae2run_host.py ensure` then returned the binary in 0.21 s.
- Two service restarts interrupted gate runs. The b1a merged table
  had already been written to disk and was verified in a fresh read
  before use. In b2c, pair 0's first re-run hit a daemon
  re-admission failure (the restart had invalidated the copied
  binary's stamp; `gv_admit` then rejected the rebuilt binary
  because its parity-sample corpus, `decomp/cwork/fp-band1/`, is an
  untracked artefact absent from a pristine checkout). Copying that
  corpus into the worktree let the chain's own admission gate pass
  on parity evidence; pair 0 was then re-gated cleanly and
  reproduced the interrupted run's verdicts exactly (both keeps,
  identical .text figures). No verdict in this batch rests on an
  interrupted or re-admitted run except as so re-proven.
- One gate run's exec wrapper was OOM-killed after its merged table
  was written; the table was verified on disk before use (the IR8
  pattern).

## §gates

- Per-record exact-hold gate (fw-opt chain, daemon route only):
  32/32 keeps, each row re-verified programmatically from the
  merged chunk tables (decision, tier, comparable equality,
  0 failures, coverage, blocks_total).
- Per-object symbol audit (llvm-nm) on all 32 ports: exactly one
  defined entry symbol each, zero refused-class references.
- `make rust` over the whole tree: all 480 port files compile
  ("rust: all ports compile").
- Confinement: `build_segment.py --model 865 --baseline custom`
  → `"confinement_pass": true`, built segment sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — the standing segment sha, unmoved.
- Name scrub over `decomp/src/rust/`, `decomp/cwork/ir9/` and
  `decomp/cwork/adjudication-ir9.json`: 0 hits.
- Payload assertions (in `make_payload.py`, run live): 32 rows,
  address set identical to the draw, no duplicate keeps, tier /
  comparable / failures / coverage assertions all pass per row.
- Ledger: untouched by this task.
