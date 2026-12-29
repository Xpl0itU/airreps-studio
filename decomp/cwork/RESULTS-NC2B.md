# Task NC2-B — Programme NC Stage 2, batch B: Rust ports of 35 AUDIO records

Worktree `nc2b-wt`, branch `nc2b`, base `a962be675` (Stage 1 integration).
Population: 35 CONTROL-class AUDIO records (HFP control + A2DP), C source of
record per `decomp/ledger.json` `c_conversion.source`, selection in
`decomp/cwork/nc/sel-nc2b.json`, recipe `gcc13@-Os` for every record.

## Counts

- Attempted: 35
- Keeps: 27
- Discards: 3 (0x08288c94, 0x0828c0f8, 0x0828db40)
- Baseline exclusions: 5 (0x08289610, 0x0828b074, 0x0828bc24, 0x0828d77c, 0x0828d87c)
- 27 + 3 + 5 = 35. No record unaccounted.

Gate: exact hold via `decomp/cwork/tools/ir_run.py` (fresh C baseline leg and
Rust variant leg on the same formed corpus, ae2run daemon). Keep requires
variant comparable == baseline comparable, 0 failures, blocks covered >=
baseline with blocks_total equal, tier equal. Discarded and excluded ports'
`.rs` files are deleted; only the 27 keeps are in `decomp/src/rust/`.
Payload: `decomp/cwork/adjudication-nc2b.json` (27 PROMOTE restatements,
IR9 shape). Per-chunk tables `table-nc2b-c1..c6.json`, merged
`table-nc2b.json`, port-meta `port-meta-nc2b.json` (C .text, Rust .text,
comparable, blocks, understanding, unsafe-block count, LZ verdict per keep).

LZ differential tester (`decomp/cwork/tools/fn_diff_test.py`) on all 27
keeps: **27 IDENTICAL, 0 DIVERGENT, 0 UNTESTABLE** at record level. Corpus
(c) is untestable for every record (no harvest file supplied — the tester
names this per record); corpora (a) gate corpus and (b) directed boundary
cases are fully comparable and agree (per-record reports in
`decomp/cwork/nc/lz/`).

`make rust` (RUSTC=$HOME/.cargo/bin/rustc) over the whole tree: PASS
("rust: all ports compile", 507 files including the 27 new keeps).

## Cross-validation of the gate

Before porting, one landed IR9 port was re-gated in this worktree:
0x0825ef5c `update_cached_byte_if_changed` — base C-semantic 113/0, blocks
4/4, C .text 48 B -> Rust C-semantic 113/0, blocks 4/4, Rust .text 52 B,
keep. Exactly the figures recorded in RESULTS-IR9. The cross-validation was
repeated after the daemon rebuild on the migrated host (below) with the
identical result (`table-xval.json`, `table-xval2.json`).

## Per-record table

Columns: base comparable / base blocks / C .text (baseline leg), then variant
comparable / variant blocks / Rust .text. Discard rows show the variant
verdict and its comparable in the variant-comparable column. Baseline
exclusions show the fresh baseline verdict and comparable; no variant leg
was run (IR precedent: a baseline that cannot reproduce its recorded
standing is excluded, not forced).

| Address | Symbol | Decision | Base comp. | Base blocks | C .text | Var. comp. | Var. blocks | Rust .text | Understanding | Unsafe blocks | LZ |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 0x08288a30 | fn_08288a30 | keep | 87 | 16/16 | 404 | 87 | 16/16 | 438 | partial | 24 | IDENTICAL |
| 0x08288c94 | fn_08288c94 | discard | 95 | 14/14 | 336 | FAIL 94 | 13/14 | 296 | - | - | - |
| 0x08288e00 | fn_08288e00 | keep | 80 | 3/3 | 128 | 80 | 3/3 | 90 | partial | 2 | IDENTICAL |
| 0x08288ee0 | fn_08288ee0 | keep | 56 | 1/1 | 104 | 56 | 1/1 | 74 | partial | 2 | IDENTICAL |
| 0x08288f1c | fn_08288f1c | keep | 65 | 6/6 | 136 | 65 | 6/6 | 102 | partial | 2 | IDENTICAL |
| 0x08289610 | fn_08289610 | baseline-exclusion | coverage-partial 71 | 11/90 | 1484 | - | - | - | - | - | - |
| 0x0828b074 | fn_0828b074 | baseline-exclusion | coverage-partial 112 | 2/3 | 48 | - | - | - | - | - | - |
| 0x0828b0ec | fn_0828b0ec | keep | 79 | 5/5 | 76 | 79 | 5/5 | 42 | partial | 1 | IDENTICAL |
| 0x0828b2fc | fn_0828b2fc | keep | 79 | 2/2 | 40 | 79 | 2/2 | 14 | partial | 0 | IDENTICAL |
| 0x0828b590 | fn_0828b590 | keep | 83 | 7/7 | 176 | 83 | 7/7 | 152 | partial | 5 | IDENTICAL |
| 0x0828bc24 | bt_hfp_util_free_channel__0828bc24 | baseline-exclusion | C-semantic 103 | 4/4 | 44 | - | - | - | - | - | - |
| 0x0828bc5c | fn_0828bc5c | keep | 79 | 1/1 | 36 | 79 | 1/1 | 42 | full | 0 | IDENTICAL |
| 0x0828bc80 | bt_hfp_util_alloc_channel__0828bc80 | keep | 103 | 3/3 | 68 | 103 | 3/3 | 76 | full | 4 | IDENTICAL |
| 0x0828be3c | hfp_channel_register__0828be3c | keep | 103 | 6/6 | 92 | 103 | 6/6 | 112 | partial | 3 | IDENTICAL |
| 0x0828be94 | hfp_channel_clear__0828be94 | keep | 103 | 3/3 | 44 | 103 | 3/3 | 54 | partial | 2 | IDENTICAL |
| 0x0828c0f8 | fn_0828c0f8 | discard | 84 | 18/18 | 480 | FAIL 82 | 16/18 | 468 | - | - | - |
| 0x0828d694 | fn_0828d694 | keep | 35 | 1/1 | 68 | 35 | 1/1 | 44 | partial | 2 | IDENTICAL |
| 0x0828d6b4 | fn_0828d6b4 | keep | 87 | 6/6 | 144 | 87 | 6/6 | 146 | partial | 5 | IDENTICAL |
| 0x0828d720 | fn_0828d720 | keep | 79 | 2/2 | 40 | 79 | 2/2 | 14 | partial | 0 | IDENTICAL |
| 0x0828d724 | bt_a2dp_allocate_memory__0828d724 | keep | 103 | 3/3 | 76 | 103 | 3/3 | 94 | partial | 4 | IDENTICAL |
| 0x0828d77c | fn_0828d77c | baseline-exclusion | coverage-partial 28 | 3/7 | 192 | - | - | - | - | - | - |
| 0x0828d7dc | bt_a2dp_remove_a2dp_node__0828d7dc | keep | 103 | 3/3 | 32 | 103 | 3/3 | 38 | partial | 1 | IDENTICAL |
| 0x0828d860 | fn_0828d860 | keep | 35 | 4/4 | 80 | 35 | 4/4 | 52 | partial | 2 | IDENTICAL |
| 0x0828d87c | fn_0828d87c | baseline-exclusion | coverage-partial 104 | 3/4 | 152 | - | - | - | - | - | - |
| 0x0828d8c8 | fn_0828d8c8 | keep | 79 | 7/7 | 216 | 79 | 7/7 | 188 | partial | 9 | IDENTICAL |
| 0x0828dad4 | fn_0828dad4 | keep | 89 | 10/10 | 132 | 89 | 10/10 | 150 | partial | 8 | IDENTICAL |
| 0x0828db40 | fn_0828db40 | discard | 110 | 12/12 | 252 | FAIL 5 | 4/12 | 256 | - | - | - |
| 0x0828dbe8 | fn_0828dbe8 | keep | 94 | 8/8 | 116 | 94 | 8/8 | 156 | partial | 6 | IDENTICAL |
| 0x0828dc48 | fn_0828dc48 | keep | 94 | 8/8 | 164 | 94 | 8/8 | 156 | partial | 6 | IDENTICAL |
| 0x0828e2a0 | fn_0828e2a0 | keep | 82 | 8/8 | 100 | 82 | 8/8 | 68 | partial | 2 | IDENTICAL |
| 0x0828e2e8 | fn_0828e2e8 | keep | 103 | 7/7 | 96 | 103 | 7/7 | 62 | partial | 1 | IDENTICAL |
| 0x0828e328 | fn_0828e328 | keep | 103 | 1/1 | 76 | 103 | 1/1 | 50 | partial | 1 | IDENTICAL |
| 0x0828e358 | fn_0828e358 | keep | 35 | 1/1 | 44 | 35 | 1/1 | 16 | full | 0 | IDENTICAL |
| 0x0828e364 | fn_0828e364 | keep | 103 | 3/3 | 104 | 103 | 3/3 | 70 | partial | 1 | IDENTICAL |
| 0x0828e3a0 | fn_0828e3a0 | keep | 103 | 3/3 | 104 | 103 | 3/3 | 70 | partial | 1 | IDENTICAL |

## Discards (port written, gate refused, file deleted)

- 0x08288c94: variant FAIL, 94 comparable / 1 failure, blocks 13/14 vs
  baseline 95 / 0 / 14/14. One formed case diverges; not localised further
  under exact-hold discipline.
- 0x0828c0f8: variant FAIL, 82 comparable / 1 failure, blocks 16/18 vs
  baseline 84 / 0 / 18/18.
- 0x0828db40: variant FAIL, 5 comparable / 74 failures, blocks 4/12 vs
  baseline 110 / 0 / 12/12. Wholesale divergence (frame-struct port).

## Baseline exclusions (fresh C baseline cannot reproduce the standing)

- 0x08289610: baseline verdict coverage-partial, 71 comparable, blocks
  11/90 (standing C-semantic). The shipped C render's formed corpus covers
  only 11 of its 90 blocks.
- 0x0828b074: coverage-partial, 112 comparable, blocks 2/3 (standing
  C-semantic; its AR-era proof had 3/3 under the older band model).
- 0x0828bc24: standing is C-byte (tier 4); the fresh formed baseline leg
  measures the C candidate at C-semantic, 103 comparable, blocks 4/4 — the
  byte tier does not reproduce on this route, so no Rust leg was attempted.
- 0x0828d77c: coverage-partial, 28 comparable, blocks 3/7 (standing
  C-semantic).
- 0x0828d87c: coverage-partial, 104 comparable, blocks 3/4 (standing
  C-semantic).

## Porting notes

- All memory access goes through the shared JD helpers in
  `decomp/src/rust/shared/mod.rs`; no new shared helpers, no private copies.
  No chain-REFUSED idioms (no copy_from_slice, slice fill, sort_unstable,
  dynamic slice indexing, unwrap, zero-init array literals when read,
  get_unchecked).
- Ports follow the C source of record exactly, including where a C render
  drops a stock tail call the disassembly shows (e.g. 0x0828b074's baseline
  was excluded anyway; bt_a2dp_remove_a2dp_node returns the constant its C
  render returns).
- Frame structs whose address escapes to a callee, or whose words are read
  back, use the v2 `MaybeUninit` frame pattern with explicit write-before-use
  via the shared frame helpers (0x08288a30-class renders, 0x0828b590,
  0x0828c0f8-class renders, 0x0828db40 — the last still discarded at gate).
- understanding=full for 3 keeps (0x0828bc5c channel-block initialiser,
  0x0828bc80 channel allocator, 0x0828e358 A2DP flag-byte getter); the other
  24 keeps are faithful register-level ports, understanding=partial, fn_
  names kept where no clean name is evidenced.

## Incidents

- GV admission: the first gate run through the canonical chain binary
  stalled in the GV recovery path under box load and the in-worktree daemon
  binary was cleaned from under it. Remedy per the MF/MU-B precedent: the
  worktree-built daemon was privately pinned at
  `decomp/cwork/nc/ae2run-nc2b` and all gate/LZ runs used `AE2RUN_BIN` +
  `AE2RUN_HOST_OFF=1`. Cross-validation (above) was run on the pinned
  daemon before the population.
- Host migration: the service restarted twice during the tranche and the
  VM landed on a host without AVX-512. The first pinned daemon (native
  build for the AVX-512 host, md5 28db555cf5830b5206031c602b34e7a5) then
  died mid-job on every record (SIGILL-class). The daemon was rebuilt
  in-worktree on the new host (md5 b60b61ae9db3ddc3597253cd809880b7,
  hostsig c9b9d56074ffdc1d), re-pinned, and cross-validation re-run with
  identical figures before chunk 6 and the LZ pass were gated on it.
  Chunks 1-5 were gated on the first daemon; the gate figures are
  daemon-independent by chain design and the xval record reproduced
  exactly on both daemons.
- Chunk 6's first two attempts aborted environmentally (daemon deaths,
  then the host migration); the chunk was re-gated cleanly after the
  rebuild: 5 keeps of 5.
- Box contention throughout (sibling NC batches on the same host) made
  individual gate legs take minutes; all runs were chunked and
  checkpoint-committed per chunk.

Name scrub: the maintainer's personal name occurs 0 times in the
deliverables of this tranche.
