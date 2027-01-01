# RESULTS-PR-P0B — WS1 tranche-1 worklist (plan only, NON-GATING)

Deliverable: `decomp/cwork/pr/ws1-tranche1.csv` (52 rows, per-record preconditions/flags/blockers in full).
No daemon run, no verdict claimed for any record. Gating stays frozen until Task PQ lands.
Worktree: `~/workspace/airreps/pr-wt` at origin/main `193fe2378` (the ledger the coordinator verified).

## Headline

- Tranche 1 = **22 audio C-only records** (13,178 B total) + **30 next non-audio C-only records** (50,638 B total), all tail-clean under the C-text heuristic below.
- Audio set matches the coordinator's ground truth exactly: NC census 135 AUDIO → 108 in C → 86 ported → **22 C-only**. Re-derived independently from `port-coverage.csv` + ledger, same 22 addresses.
- Next-30 are the heaviest tail-clean, size-sane non-audio C-only records on the main track. Zero tail-candidates in the 30 (the clean pool alone, 6,547 records, fills it many times over).

## Tranche 1a — audio C-only (22), gain order (size desc, caller_count desc)

| # | address | name (ledger symbol) | size B | callers | C form | NC class | flags |
|---|---|---|---|---|---|---|---|
| 1 | 0x082fdc7c | lc_fn_082fdc7c | 6320 | 1 | C-semantic | CONTROL | RAM/MMIO |
| 2 | 0x082327bc | app_fn_082327bc | 1974 | 0 | C-semantic | DSP-IPC | RAM/MMIO |
| 3 | 0x081da06c | app_fn_081da06c | 1478 | 0 | C-semantic | DSP-IPC | RAM/MMIO |
| 4 | 0x08289610 | app_fn_08289610 | 1106 | 1 | C-semantic | CONTROL | - |
| 5 | 0x0828c0f8 | app_fn_0828c0f8 | 324 | 0 | C-semantic | CONTROL | - |
| 6 | 0x08232fb0 | app_fn_08232fb0 | 254 | 0 | C-semantic | DSP-IPC | - |
| 7 | 0x082512ac | sink_status_dispatch__082512ac | 228 | 0 | C-semantic | OUTPUT | - |
| 8 | 0x082f87ec | app_fn_082f87ec | 200 | 1 | C-semantic | OUTPUT | - |
| 9 | 0x0835df20 | app_fn_0835df20 | 184 | 0 | C-semantic | CONTROL | - |
| 10 | 0x08237188 | app_fn_08237188 | 168 | 1 | C-semantic | CONTROL | - |
| 11 | 0x08288c94 | app_fn_08288c94 | 158 | 1 | C-semantic | CONTROL | - |
| 12 | 0x082647b4 | app_fn_082647b4 | 152 | 0 | C-semantic | CODEC | - |
| 13 | 0x08355bf4 | app_fn_08355bf4 | 152 | 0 | C-semantic | CONTROL | - |
| 14 | 0x0828db40 | app_fn_0828db40 | 150 | 1 | C-semantic | CONTROL | - |
| 15 | 0x0828d77c | app_fn_0828d77c | 94 | 1 | C-semantic | CONTROL | - |
| 16 | 0x0828d87c | app_fn_0828d87c | 60 | 1 | C-semantic | CONTROL | - |
| 17 | 0x083637c4 | app_fn_083637c4 | 46 | 2 | C-semantic | CONTROL | - |
| 18 | 0x083637f8 | app_fn_083637f8 | 46 | 2 | C-semantic | CONTROL | - |
| 19 | 0x0828b074 | app_fn_0828b074 | 36 | 1 | C-semantic | CONTROL | - |
| 20 | 0x0828bc24 | bt_hfp_util_free_channel | 34 | 1 | C-byte | CONTROL | IX-watch |
| 21 | 0x0828f146 | field8_load_off0x2c | 8 | 1 | C-semantic | CONTROL | - |
| 22 | 0x0828f14e | field8_load_r0_off0x29 | 6 | 1 | C-semantic | CONTROL | - |

Why flagged (plan-level, from ledger evidence + C source text only):
- RAM/MMIO (ranks 1–3): C twin references absolute RAM/MMIO-range addresses (0x14…/0x0C… class). Port shape is the shared volatile helpers only, no formed references; a formed-state/RAM-resident check is owed before any later gating (OY wall class). Not a blocker for porting, a flag for the gate phase.
- IX-watch (rank 20): C twin has a NULL-check shape → `unwrap`/`expect` REFUSED; use `Option`/`?`/let-else.
- All 22: no tail-candidate under the heuristic, no blocker in the ledger `evidence` field. Ranks 21–22 are 8 B / 6 B field loaders — near-zero gain, kept because the task names all 22; do them last or batch them with a neighbour.

## Tranche 1b — next 30 non-audio C-only, tail-clean first, then size desc

| # | address | name | size B | callers | flags |
|---|---|---|---|---|---|
| 23 | 0x082694a4 | app_fn_082694a4 | 4894 | 1 | - |
| 24 | 0x082f3af0 | lc_fn_082f3af0 | 3612 | 1 | RAM/MMIO |
| 25 | 0x08272e54 | bt_gap_le_event_callback | 2376 | 1 | RAM/MMIO |
| 26 | 0x08276204 | app_fn_08276204 | 2156 | 0 | RAM/MMIO |
| 27 | 0x0826c95c | app_fn_0826c95c | 2030 | 1 | - |
| 28 | 0x082e0348 | lc_fn_082e0348 | 1796 | 0 | - |
| 29 | 0x0823be6c | app_fn_0823be6c | 1780 | 1 | - |
| 30 | 0x0823b1f4 | app_fn_0823b1f4 | 1752 | 1 | - |
| 31 | 0x082e6e60 | app_fn_082e6e60 | 1738 | 1 | - |
| 32 | 0x082016fc | bt_cm_atci_cmd_handler__082016fc | 1558 | 1 | - |
| 33 | 0x082f1c7c | lc_fn_082f1c7c | 1532 | 1 | - |
| 34 | 0x082f59d4 | lc_fn_082f59d4 | 1518 | 1 | - |
| 35 | 0x0824ff04 | app_fn_0824ff04 | 1488 | 0 | - |
| 36 | 0x082dbc14 | app_fn_082dbc14 | 1470 | 0 | - |
| 37 | 0x081d4efc | app_fn_081d4efc | 1462 | 1 | - |
| 38 | 0x08270ac8 | app_fn_08270ac8 | 1460 | 1 | RAM/MMIO |
| 39 | 0x082f5fc4 | lc_fn_082f5fc4 | 1454 | 1 | - |
| 40 | 0x081d7d72 | app_fn_081d7d72 | 1398 | 0 | - |
| 41 | 0x0823e4c0 | app_fn_0823e4c0 | 1354 | 1 | - |
| 42 | 0x081e8c34 | app_fn_081e8c34 | 1328 | 1 | RAM/MMIO |
| 43 | 0x0826d180 | app_fn_0826d180 | 1290 | 1 | - |
| 44 | 0x082bdcac | lm_fn_082bdcac | 1290 | 0 | RAM/MMIO |
| 45 | 0x081e2134 | app_fn_081e2134 | 1278 | 0 | RAM/MMIO |
| 46 | 0x08231a50 | app_fn_08231a50 | 1256 | 0 | - |
| 47 | 0x081e1200 | app_fn_081e1200 | 1248 | 1 | RAM/MMIO |
| 48 | 0x082f6574 | lc_fn_082f6574 | 1242 | 1 | - |
| 49 | 0x08230d84 | app_fn_08230d84 | 1224 | 0 | - |
| 50 | 0x082065c0 | bt_gatts_service_get_attribute_value | 1222 | 0 | RAM/MMIO |
| 51 | 0x08215a38 | app_fn_08215a38 | 1218 | 1 | - |
| 52 | 0x08273e94 | bt_gap_le_extended_advtersing_event_proc | 1214 | 0 | RAM/MMIO |

All 30 C-semantic, all tail-clean under the heuristic, all size-sane (below). RAM/MMIO flag = same meaning as in 1a (9 of 30).

## Per-record preconditions (full text per record in the CSV `preconditions` column)

Standing for every record:
1. Triple-source check before porting: stock asm (census-s865 disasm) vs C twin vs ledger. Asm-vs-C disagreement = C-side finding, fix C first, never paper over in the port (maintainer's rule, 2026-12-31).
2. Shared-helper check before writing any helper: `decomp/src/include/sh_helpers.h` (C side) and `decomp/src/rust/shared/mod.rs` (volatile read/write byte/halfword/word + `_wide` forms, `arm_lsl/lsr/asr`, frame accessors) plus `decomp/src/rust/shared/handover_cluster.rs`. Reuse; a duplicated helper is a defect.
3. Rust skills, cited for the porting phase: read `~/workspace/custom-skills/avoiding-unsafe-rust/SKILL.md` before writing Rust, `~/workspace/custom-skills/unsafe-rust-review/SKILL.md` before reviewing unsafe. Precedence: idiom standard v2 + the IX table beat both skills; chain-REFUSED idioms stay refused.
4. IX REFUSED set (from `decomp/cwork/ix-idiom-table.json`, 7 REFUSED of 23 rows): `copy_from_slice`, slice `fill`/`ptr::write_bytes`, zero-init array literals, dynamic slice indexing, `get_unchecked`, `sort_unstable`/core sort, `unwrap`/`expect`. Per-record watch items were derived from the record's own C constructs (memcpy/memset/qsort/`{0}`-init/NULL-check/runtime subscript) and are in the CSV `ix_and_shape_flags` column; only rank 20 tripped one in this tranche.

## Method note — derivation, proxies, disagreements

Sources (all origin/main @ `193fe2378` unless noted): `decomp/ledger.json`; `decomp/cwork/nc/nc-audio-census.json`; `port-coverage.csv` (Task OX derivation, goals files dir, derived from ledger @ `f17cbfc17`); `decomp/cwork/nb-benchmarks-snapshot6.csv`; `decomp/cwork/ix-idiom-table.json`. Derivation script kept at `~/workspace/airreps/pr-scratch/derive.py` (scratch, not committed).

- Selection: audio = coverage rows with `audio_class` non-empty, `c_state=in C`, `rust_state=not ported` → exactly 22. Non-audio = main track, no audio_class, in C, not ported, form C-semantic/C-byte → 6,753; minus 56 size-insane (below) → 6,697 eligible.
- Gain proxy: snapshot-6 carries `orig_insns` only for already-ported records — **0 of the 52 selected have a snapshot-6 row**, so no insn weight exists for any of them. Proxy used instead, named per CSV row: **ledger `size` (bytes) desc, then ledger `caller_count` desc**. Size is a byte count, not an insn count; no size→insn conversion was applied or implied.
- Risk class / tail flag: no asm tail census per record exists on main (the OY static queue lives off-main). Proxy used: C-text heuristic — the C twin's last `return` is a call within the final 220 chars of the source file. It flags 150 of 6,753 non-audio C-only records. **Disagreement, stated plainly:** the static asm census (standing account) counts 2,095 of 7,441 C records with the tail-call pattern. The heuristic is a lower bound only (it misses tails the C compiler, not the C text, creates); it is used for ranking WS1 onto cleaner ground, never as a verdict. WS3 owns asm-level confirmation. Ordering rule applied: tail-clean pool first (6,547 after size filter), size desc inside each class — stronger than "below at equal weight", and the 30 selected are all from the clean pool, so the distinction does not bind inside this tranche.
- Size-sanity filter (new, named): a record is size-sane iff ledger `size` ≤ gap to the next ledger address. 56 non-audio C-only records fail it — their ledger size is an enclosing-unit span, not the record's own span (worst: 0x082de47c, size 179,262 B vs 144 B gap; its own C header proves an 11-block function). They were excluded from tranche 1b and are a ledger-hygiene follow-up, not ports to attempt at face size. All 22 audio records pass the filter (rank 1 is exact: size 6,320 = gap 6,320).
- Reconciliation with OX/NC figures:
  - Ledger @193fe2378: 11,650 rows; forms C-semantic 7,424 + C-byte 17 = **7,441 in C** ✓; asm 3,782 ✓; dissolved 372+47+2+1 = **422** ✓; plus 5 `C-semantic (out-of-census)` rows, which is exactly why coverage main-track C-only reads 6,780 vs the frontier figure **6,775** (= 6,780 − 5 out-of-census). No disagreement after that one named cause.
  - NC census file holds 298 candidate entries, verdict AUDIO = 135 ✓. Its per-record `standing` is NC-era: AUDIO in-C at NC time = 101 (100 C-semantic + 1 C-byte), asm = 34. Coverage/ledger now read in-C = 108, asm-only = 27. Difference = **7 audio records converted asm→C after the NC census**; NC standings are stale for those 7, ledger/coverage govern. 108 − 86 ported = 22 ✓ both ways.
  - Rust pool 666: coverage `rust_state=ported` count = 666 ✓ (ledger itself carries no rust field; OX's 665 ledger-.rs + 0x081e672c derivation is consistent with this count, not re-derived here).

Skipped: no snapshot-6 insn weighting (does not exist for C-only records — proxy named instead), no asm-level tail verification (off-main data; WS3's job), no porting or gating (out of scope, frozen).

Token-savers: rtk 15 calls, ctx 2 calls
