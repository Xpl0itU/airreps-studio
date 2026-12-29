# RESULTS-NVC — Task NV-C: Rust porting batch C (NV Phase 1 records 61–90)

Date: 2026-12-29. Branch: nv-c. Worktree: nvc-wt, base
fdfe7e4f1dcab943ddd8e840d60b42636ddf04c6 (origin/main at NV start).

## Chain and cross-validation

- Daemon: decomp/cwork/nvc/ae2run-nvc-v2 (copy of the proven
  v2 build), md5 51ad2e046334ba7131a94dbae42a9a86, pinned via
  AE2RUN_BIN for every chain run. No other daemon binary used.
- Cross-validation BEFORE any gating, on the 1-row selection
  sel-xval.json, digit-exact:
  `0x08258c5c base C-semantic 104/0 3/3 68B -> rs C-semantic 104/0 3/3 80B (+12) keep`
  (table: decomp/cwork/nvc/table-xval.json).

## Selection notes

- 30 rows copied from sel-nvc.json to decomp/cwork/nvc/sel.json.
- The supplied rows carried a broken `symbol` field on 11 rows
  (the literal string `__attribute__`, plus two stale
  `__<addr>` leaf forms and two `app_fn_` C symbols). Each row's
  symbol was corrected to the record's actual C entry symbol
  from the name registry (decomp/cleanup/name-registry.json);
  sources and src_sha256 unchanged.
- rs_symbol: the registry clean name for the three named leaf
  records, in the chain's `<name>__<addr8>` form
  (leaf_cbz_cmp_b_cmp__081cd37e, leaf_sub_ldr_str_ldr__081cd3d0;
  leaf_cmp_b_cbz_subs for 0x081ccebc, whose port was not kept),
  else fn_<addr8>. The suffixed leaf forms were required for
  the LZ tester to resolve the ports at all (its resolver
  matches `*__<addr8>.rs` / `fn_<addr8>.rs`); both leaf records
  were re-gated under the final names and held exactly
  (table-leaf.json).

## Counts

- Population: 30 records.
- KEEP: 26 (each: ir_run keep, LZ differential IDENTICAL,
  insn counts recorded).
- BASELINE EXCLUSION: 4 (fresh baseline leg weaker than / not
  equal to the recorded C-semantic standing; not forced, no
  port kept): 0x081ccebc, 0x081cced4, 0x081cd028, 0x081ce0e0.
- DISCARD: 0. REFUSAL (final): 0. One transient refusal:
  0x081cd444's first variant leg failed rustc E0381
  (possibly-uninitialised flag locals on the skip path);
  fixed in the port and re-gated to a keep.
- Insn totals over the 26 keeps (iu_driver, case-key
  intersection sums): C 9,539,719 vs RS 6,345,275
  (Rust executes fewer instructions on the common keys,
  −33.5% in aggregate; dominated by the frame-zeroing
  family, as in prior snapshots).

## Per-record table

Baseline/variant format: verdict comparable/failures
blocks_covered/blocks_total candidate .text bytes.

| address | outcome | baseline | variant | LZ | C insns | RS insns |
|---|---|---|---|---|---|---|
| 0x081cccfc | keep | C-semantic 28/0 1/1 60B | C-semantic 28/0 1/1 74B (+14) | IDENTICAL | 172473 | 115234 |
| 0x081ccd18 | keep | C-semantic 80/0 5/5 72B | C-semantic 80/0 5/5 74B (+2) | IDENTICAL | 492761 | 328696 |
| 0x081ccd40 | keep | C-semantic 103/0 5/5 88B | C-semantic 103/0 5/5 86B (-2) | IDENTICAL | 634450 | 423191 |
| 0x081ccd6c | keep | C-semantic 103/0 5/5 88B | C-semantic 103/0 5/5 82B (-6) | IDENTICAL | 634445 | 423190 |
| 0x081ccd94 | keep | C-semantic 80/0 5/5 84B | C-semantic 80/0 5/5 92B (+8) | IDENTICAL | 492801 | 328737 |
| 0x081ccdbc | keep | C-semantic 80/0 5/5 68B | C-semantic 80/0 5/5 70B (+2) | IDENTICAL | 492753 | 328688 |
| 0x081cce6c | keep | C-semantic 104/0 9/9 152B | C-semantic 104/0 9/9 144B (-8) | IDENTICAL | 641003 | 428311 |
| 0x081cd0ec | keep | C-semantic 34/0 12/12 312B | C-semantic 34/0 12/12 324B (+12) | IDENTICAL | 245133 | 141035 |
| 0x081cd35c | keep | C-semantic 35/0 1/1 40B | C-semantic 35/0 1/1 52B (+12) | IDENTICAL | 215495 | 143920 |
| 0x081cd36a | keep | C-semantic 35/0 1/1 34B | C-semantic 35/0 1/1 32B (-2) | IDENTICAL | 215425 | 143675 |
| 0x081cd370 | keep | C-semantic 35/0 1/1 42B | C-semantic 35/0 1/1 54B (+12) | IDENTICAL | 215530 | 143955 |
| 0x081cd37e | keep | C-semantic 35/0 7/7 16B | C-semantic 35/0 7/7 22B (+6) | IDENTICAL | 145 | 220 |
| 0x081cd3d0 | keep | C-semantic 28/0 1/1 12B | C-semantic 28/0 1/1 18B (+6) | IDENTICAL | 140 | 224 |
| 0x081cd3e4 | keep | C-semantic 12/0 10/10 196B | C-semantic 12/0 10/10 194B (-2) | IDENTICAL | 76187 | 51822 |
| 0x081cd444 | keep | C-semantic 113/0 3/3 100B | C-semantic 113/0 3/3 106B (+6) | IDENTICAL | 696241 | 465049 |
| 0x081cd7ec | keep | C-semantic 35/0 1/1 34B | C-semantic 35/0 1/1 32B (-2) | IDENTICAL | 215425 | 143675 |
| 0x081cd7f0 | keep | C-semantic 103/0 1/1 232B | C-semantic 103/0 1/1 214B (-18) | IDENTICAL | 639218 | 429613 |
| 0x081cd8ac | keep | C-semantic 35/0 6/6 108B | C-semantic 35/0 6/6 120B (+12) | IDENTICAL | 216203 | 144608 |
| 0x081cd8ec | keep | C-semantic 103/0 2/2 2788B | C-semantic 103/0 2/2 2784B (-4) | IDENTICAL | 1366398 | 952338 |
| 0x081ce384 | keep | C-semantic 103/0 4/4 136B | C-semantic 103/0 4/4 142B (+6) | IDENTICAL | 797323 | 486984 |
| 0x081ce3d0 | keep | C-semantic 35/0 1/1 40B | C-semantic 35/0 1/1 40B (+0) | IDENTICAL | 215425 | 143745 |
| 0x081ce3d8 | keep | C-semantic 103/0 3/3 96B | C-semantic 103/0 3/3 88B (-8) | IDENTICAL | 2562 | 2973 |
| 0x081ce434 | keep | C-semantic 35/0 3/3 34B | C-semantic 35/0 3/3 32B (-2) | IDENTICAL | 215425 | 143675 |
| 0x081ce4a0 | keep | C-semantic 35/0 3/3 68B | C-semantic 35/0 3/3 66B (-2) | IDENTICAL | 215768 | 144087 |
| 0x081ce4c4 | keep | C-semantic 35/0 1/1 44B | C-semantic 35/0 1/1 42B (-2) | IDENTICAL | 215460 | 143780 |
| 0x081ce4d0 | keep | C-semantic 35/0 1/1 52B | C-semantic 35/0 1/1 48B (-4) | IDENTICAL | 215530 | 143850 |
| 0x081ccebc | baseline-exclusion | C-byte 35/0 5/5 22B (standing C-semantic) | — | — | — | — |
| 0x081cced4 | baseline-exclusion | coverage-partial 44/0 7/8 260B (standing C-semantic) | — | — | — | — |
| 0x081cd028 | baseline-exclusion | coverage-partial 44/0 9/16 336B (standing C-semantic) | — | — | — | — |
| 0x081ce0e0 | baseline-exclusion | coverage-partial 83/0 17/27 784B (standing C-semantic) | — | — | — | — |

## Baseline exclusions (detail)

- 0x081ccebc (leaf_cmp_b_cbz_subs): fresh baseline verdict
  C-byte, 35 comparable, 0 failures, blocks 5/5, C candidate
  .text 22 B — the C candidate is byte-identical to stock
  under this recipe, which does not equal the recorded
  C-semantic standing, so ir_run excludes it. Port deleted.
- 0x081cced4: fresh baseline coverage-partial, 44 comparable,
  0 failures, blocks 7/8, C candidate .text 260 B (standing
  C-semantic). Port deleted.
- 0x081cd028: fresh baseline coverage-partial, 44 comparable,
  0 failures, blocks 9/16, C candidate .text 336 B (standing
  C-semantic). Port deleted.
- 0x081ce0e0: fresh baseline coverage-partial, 83 comparable,
  0 failures, blocks 17/27, C candidate .text 784 B (standing
  C-semantic). Port deleted.

## Artefacts

- Ports (keeps only): decomp/src/rust/<rs_symbol>.rs (26 files).
- Adjudication payload: decomp/cwork/adjudication-nvc.json.
- Gate tables: decomp/cwork/nvc/table-b1.json, table-b2.json,
  table-b3.json, table-leaf.json, table-xval.json.
- LZ reports: decomp/cwork/nvc/lz-<addr>.json (26 keeps, all
  IDENTICAL; corpus c untestable in every report — no harvest
  file supplied, the tester's stated reason).
- Insn captures: decomp/cwork/nvc/cap-<addr>-{c,rs}.json and
  the sums in decomp/cwork/nvc/counts.json.
