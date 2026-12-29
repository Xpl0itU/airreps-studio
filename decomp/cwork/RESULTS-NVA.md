# RESULTS-NVA — Task NV-A Rust porting batch A (records 1–30 of the NV Phase 1 population)

Date: 2026-12-29. Branch: nv-a, base fdfe7e4f1dcab943ddd8e840d60b42636ddf04c6 (origin/main at NV start).

## Chain validation

- Daemon: decomp/cwork/nva/ae2run-nva-v2, md5 51ad2e046334ba7131a94dbae42a9a86 (matches the proven v2 build); every chain run pinned with AE2RUN_BIN=<that path>. No other daemon binary was used.
- Cross-validation (ir_run on the 1-row sel-xval.json, before any gating): `0x08258c5c base C-semantic 104/0 3/3 68B -> rs C-semantic 104/0 3/3 80B (+12) keep` — digit-exact against the expected line. The chain was validated before use.
- Insns counting method validated on the same record: case-key-intersection sums over the xval captures reproduce 21947 (C) / 15396 (RS) exactly.

## Selection note

sel-nva.json's `symbol` field contained helper-token extraction artifacts on 11 rows (`__attribute__`, `sh_lsl`, `scan_loop__081cb170`). In decomp/cwork/nva/sel.json the baseline `symbol` was corrected to each source file's actual entry name (fn_081ca518, func_081ca42e, scan_loop_app, … — read from the sources themselves) and `rs_symbol` was set per the naming rule: the registry clean name with the __<addr8> disambiguator for named records (scatter_copy, scan_loop_app, scan_loop_app_2, struct_init_fields_app, word_copy_loop_app), fn_<addr8> otherwise. No other selection field was changed (address, size, source, build, form, src_sha256 all as supplied).

## Porting shape

Sim renders were transliterated statement by statement: register/flag locals stay plain locals, the 2048-byte frame is a MaybeUninit buffer zeroed by the chain-honest volatile loop (extent as in the C: 1024 or 2048), memory accesses go through the shared JD volatile helpers, the sh_* helpers keep the C's _shc carry side channel (the bodies read it), and each sim's goto graph is a pc dispatch (one match arm per label; a goto sets pc and breaks the arm block). The five non-sim sources (0x081ca180, 0x081cb170, 0x081cb184, 0x081cc0c6, 0x081cc1ca) were hand-ported in the same helper idiom. No refused idiom is used (no copy_from_slice, fill/write_bytes, zero-init array literals, dynamic slice indexing, sort_unstable, unwrap/expect, get_unchecked).

## Counts

- keep: 21
- discard (variant FAIL): 1
- baseline-exclusion: 8
- refusal: 0; timeout: 0
- Total: 30 records, all verdicted.

## Per-record table

Baseline/variant format: verdict comparable/failures blocks_covered/blocks_total candidate .text bytes. LZ = fn_diff_test verdict. Insns = executed instructions summed over the case-key intersection of the two IU captures (MZ format).

| address | outcome | baseline | variant (Rust) | LZ | C insns | RS insns |
|---|---|---|---|---|---|---|
| 0x081ca180 | discard | C-semantic 21/0 1/1 16B | FAIL 8/13 1/1 30B | — | — | — |
| 0x081ca190 | baseline-exclusion | FAIL 21/7 1/1 48B | — | — | — | — |
| 0x081ca42e | baseline-exclusion | FAIL 0/35 0/1 60B | — | — | — | — |
| 0x081ca44e | baseline-exclusion | FAIL 0/35 0/1 64B | — | — | — | — |
| 0x081ca518 | keep | C-semantic 46/0 15/15 684B | C-semantic 46/0 15/15 1750B | IDENTICAL | 289803 | 208468 |
| 0x081ca76c | keep | C-semantic 46/0 13/13 936B | C-semantic 46/0 13/13 2372B | IDENTICAL | 319492 | 255865 |
| 0x081ca94c | baseline-exclusion | coverage-partial 35/0 3/8 130B | — | — | — | — |
| 0x081ca9c8 | keep | C-semantic 35/0 2/2 52B | C-semantic 35/0 2/2 72B | IDENTICAL | 215705 | 144620 |
| 0x081ca9d8 | keep | C-semantic 35/0 1/1 44B | C-semantic 35/0 1/1 46B | IDENTICAL | 215565 | 143815 |
| 0x081ca9e8 | keep | C-semantic 35/0 1/1 42B | C-semantic 35/0 1/1 44B | IDENTICAL | 215530 | 143780 |
| 0x081ca9fc | keep | C-semantic 35/0 1/1 42B | C-semantic 35/0 1/1 44B | IDENTICAL | 215530 | 143780 |
| 0x081caa10 | keep | C-semantic 35/0 1/1 42B | C-semantic 35/0 1/1 44B | IDENTICAL | 215530 | 143780 |
| 0x081caa24 | keep | C-semantic 35/0 1/1 42B | C-semantic 35/0 1/1 44B | IDENTICAL | 215530 | 143780 |
| 0x081caa38 | keep | C-semantic 35/0 1/1 42B | C-semantic 35/0 1/1 44B | IDENTICAL | 215530 | 143780 |
| 0x081cae68 | keep | C-semantic 35/0 1/1 120B | C-semantic 35/0 1/1 136B | IDENTICAL | 216475 | 145110 |
| 0x081cb170 | keep | C-semantic 21/0 2/2 18B | C-semantic 21/0 2/2 22B | IDENTICAL | 166 | 187 |
| 0x081cb184 | keep | C-semantic 28/0 3/3 14B | C-semantic 28/0 3/3 24B | IDENTICAL | 248 | 443 |
| 0x081cb240 | baseline-exclusion | coverage-partial 35/0 3/6 74B | — | — | — | — |
| 0x081cb500 | keep | C-semantic 28/0 3/3 38B | C-semantic 28/0 3/3 36B | IDENTICAL | 172396 | 114996 |
| 0x081cb5ca | baseline-exclusion | coverage-partial 112/0 6/7 144B | — | — | — | — |
| 0x081cbe10 | keep | C-semantic 103/0 4/4 268B | C-semantic 103/0 4/4 270B | IDENTICAL | 635578 | 428866 |
| 0x081cbec0 | keep | C-semantic 103/0 1/1 64B | C-semantic 103/0 1/1 72B | IDENTICAL | 634892 | 424154 |
| 0x081cbee4 | keep | C-semantic 56/0 4/4 108B | C-semantic 56/0 4/4 178B | IDENTICAL | 345852 | 233008 |
| 0x081cbf28 | baseline-exclusion | coverage-partial 80/0 4/5 128B | — | — | — | — |
| 0x081cbf6c | keep | C-semantic 35/0 1/1 76B | C-semantic 35/0 1/1 80B | IDENTICAL | 216020 | 144375 |
| 0x081cc058 | keep | C-semantic 28/0 1/1 52B | C-semantic 28/0 1/1 60B | IDENTICAL | 172430 | 115170 |
| 0x081cc06c | keep | C-semantic 103/0 4/4 72B | C-semantic 103/0 4/4 122B | IDENTICAL | 634495 | 426441 |
| 0x081cc0c6 | keep | C-semantic 28/0 1/1 12B | C-semantic 28/0 1/1 16B | IDENTICAL | 112 | 168 |
| 0x081cc1a4 | keep | C-semantic 28/0 5/5 70B | C-semantic 28/0 5/5 118B | IDENTICAL | 172698 | 115990 |
| 0x081cc1ca | baseline-exclusion | no-comparable 0/0 0/2 12B | — | — | — | — |

## Notes on non-keeps

- 0x081ca180 (discard): baseline reproduced C-semantic 21/0 1/1 16B, but the Rust variant leg was FAIL 8/13 — comparable also fell (21 -> 8). The C of record is the register-variable startup helper (void signature, args pinned to r1/r2/r3); the port modelled it as the sim render's r0-returning form and the formed corpora do not agree. Port deleted; no verdict manufactured.
- Baseline exclusions (8): the fresh baseline leg at the record's own span is weaker than the recorded C-semantic standing, so no port verdict rests on it (per the gate rules). Fresh baseline numbers are in the table above. In each case the standing was earned in a wider unit adjudication, not at the record's own span: 0x081ca190 (FAIL 21/7; its standing came from the 0x081ca180 unit adjudication covering this fragment), 0x081ca42e and 0x081ca44e (FAIL 0/35; wrappers into the shared divider body, standing from the 636-byte multi-entry unit), 0x081ca94c (coverage-partial 35/0, blocks 3/8), 0x081cb240 (coverage-partial 35/0, blocks 3/6), 0x081cb5ca (coverage-partial 112/0, blocks 6/7), 0x081cbf28 (coverage-partial 80/0, blocks 4/5), 0x081cc1ca (no-comparable 0/0; the spin-wait loop yields no comparable cases at its own span). Their staged ports were removed: this batch delivers .rs files for keeps only.
- All 21 keeps: LZ differential IDENTICAL (fn_diff_test corpora a and b comparable with 0 divergent; corpus c reports 'untestable: no harvest file supplied' as a sub-corpus note in every run — the overall verdict is IDENTICAL).
- Text growth on the sim keeps is the pc-dispatch + MaybeUninit frame shape (e.g. 0x081ca518 684B -> 1750B); executed-instruction counts nevertheless fall on every large keep (0x081ca518: C 289803 -> RS 208468; 0x081cbe10: C 635578 -> RS 428866). Three tiny hand-ported keeps execute slightly more (0x081cb170: 166 -> 187; 0x081cb184: 248 -> 443; 0x081cc0c6: 112 -> 168) — recorded as measured, gate held exactly on all three.

