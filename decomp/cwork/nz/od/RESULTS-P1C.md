# TASK OD-P1c — RESULTS: widening the Blood porting surface

Blood 0.0.28, hand-written ports per NZ method, differential vs the Python
originals (checker never tuned; two port bugs found by the diff and fixed
in the ports: nvdm checksum slice-clamping, renameport ops-table length).
All artefacts in `~/workspace/airreps/nz-scratch/od/p1c/`
(ports/, probes/, logs/, inv/). Nothing committed to the repo.

## Blood 0.0.28 verification

- Release record: anomalyco/blood GitHub release v0.0.28 (published
  2026-12-30; search-verified URL
  https://github.com/anomalyco/blood/releases/tag/v0.0.28).
- Archive `blood-0.0.28-linux-x86_64.tar.gz` sha256
  `6722f48ec0407017595c0539682077132385607710f1657e3766884a6483365b` —
  identical in the release SHA256SUMS.txt and computed locally
  (logs/SHA256SUMS-0.0.28.txt, logs/blood-0.0.28-verify.txt).
- Installed at `~/workspace/tools/blood-0.0.28` (0.0.27 at
  `~/workspace/tools/blood` untouched). `blood --version`:
  `blood 0.0.28 (#de7e0ab5, store vintage #b6a0044a)`.
- 0.0.27→0.0.28 api-diff relevant here: only crypto.openssl/tls.openssl
  layers removed (replaced by awslc); no std.sys/json/bytes changes —
  NZ's 0.0.27 port sources build under 0.0.28 idioms unchanged in the
  patterns reused here.

## Capability probes (probes/, verbatim logs in logs/probes-*.log)

Capabilities NZ assumed absent EXIST in 0.0.28 and were demonstrated,
not asserted:

| Capability | Probe | Verbatim outcome |
|---|---|---|
| subprocess spawn | p_process (`std.sys.Process.run_status` on /bin/echo) | `status=code(0) stdout=probe-hello` |
| FS write + mkdir + dir list | p_fswrite (`Fs.write`, `Fs.make_dir_all`, `Fs.list`, `Fs.read_text`) | `readback=written-by-blood entries=1` |
| env access | p_env (`std.os.env`) | `env=hello-123` (OD_PROBE_VAR=hello-123) |
| clock | p_clock (`std.sys.Clock.wall`, `std.perf.now_ns`) | `wall_ns=1798648988691357412 perf=5778508773402` |
| SHA-256 | p_sha256 (`std.crypto.Sha256`) | `ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad` = sha256("abc") |
| regex | p_regex (pkg `regex`, `regex.Matcher.compile` + is_match) | `regex match=true` rc=0 |
| XZ container | p_xz_alone (pkg `xz`) on Python `lzma.compress(FORMAT_XZ)` | `decompressed 170 bytes` rc=0 |

Capabilities DEMONSTRATED absent (probe program + verbatim outcome):

| Capability | Probe | Verbatim outcome |
|---|---|---|
| LZMA1 `FORMAT_ALONE` decode (fota_pack / verify_ultra_oracle) | p_xz_alone on Python `lzma.compress(FORMAT_ALONE)` | `blood failure: xz.Error` rc=1 (xz pkg is XZ/LZMA2 only; `std.compress.lzma` unbound: "did you mean std.compress.gzip.decompress or std.compress.zstd.decompress?") |
| AES-CBC (fota_pack via unpack_tb) | p_aescbc | `[load] rejected unbound_name: std.crypto.AesCbc` (std.crypto has AesGcm only) |
| Capstone (ARM disassembly) | p_capstone | `[load] rejected unbound_name: capstone`; `blood pkg search capstone` → `no first-party packages match 'capstone'` |
| Unicorn (emulation) | — (same search) | `blood pkg search unicorn` → `no first-party packages match 'unicorn'` |
| std.regex (without pkg) | p_regex v1 | `[load] rejected unbound_name: std.regex.compile` (pkg `regex` exists and works, above) |

## Ports (all Blood 0.0.28, NZ JSON-in/JSON-out contract, logs/*-check.log)

| Port | Kernels | Differential result |
|---|---|---|
| gateport | gate_report.validate_record, validate_report, measure_clause | PASS — 19 records, 7 reports (logs/gateport-check.log). Includes Python-quirk parity: bool-as-int (`True comparable` clause), float wrong-type, provenance checks, crash-parity (null) for int/None records where Python raises TypeError. No real gate-report JSON exists in the worktrees (0 found), synthetic only. |
| ledgerport | ledger_row.render_row, render_payload (+ gate validate/measure) | PASS — 12 rows, 4 payloads, real REC from mw-wt test_mw_gate_report.py (logs/ledgerport-check.log). Unknown placeholder → null (Python KeyError), duplicate payload → null (ValueError), format-spec subset {name}, {!r}/{!s}/{!a}, {{ }}, `04d`, `>w`, `.prec`. |
| nvmerge | nv_merge guard/apply/diff/count kernel | PASS — 10 cases (logs/nvmerge-check.log). Reference = nv_merge.py main() guard code verbatim with IO parameterised (sync-go copy, md5 d5f867656f6bf487154ea70122bf030a). |
| fi2port | fi2_payload merge, fh/fi2 todo-filter, fi2_stage strip+rename | PASS — 6 payloads (byte-exact `json.dumps(indent=1)` text incl. unicode \u escapes, nested objects, KeyError-crash parity), 3 todos, 6 stages (logs/fi2port-check.log). |
| bytekernels | nvdm record_checksum (nvdm_assemble = test_checksum_semantics.py_checksum = verify_ultra_oracle.nvdm_checksum), verify_ultra_oracle.diff_ranges, rofs_build.parse_mp3_frames, analyze_s865.crc8_table + find_function_start, fota_pack.mover_hashes (SHA-256), bootregion_parse.frame_correct + maximal_runs + parse_registry + spans_tile | PASS — nvdm 6, diffs 6, mp3 8, regions 2 (synthetic 0x14000 regions), finds 4, movers 3, crc8 256 B, frames 3 (logs/bytekernels-check.log). |
| renameport | rename_only_check.tokens + compare (hand scanner, no regex pkg needed) | PASS — 15 cases incl. 3 real repo C files, unicode, unterminated comments (logs/renameport-check.log). |
| ghidraport | ghidra_crosscheck classification kernel (inside_ghidra/inside_census/per-tier/unmatched/ratio/calibrated) | PASS — 5 cases (logs/ghidraport-check.log). Synthetic only: the real `results/ghidra_sample_functions.txt` is absent from the tree; census-s865.json exists but its partner file does not. |
| textkernels | gen_asm_vma.split_mnemonic + priority_order/group_of, merge_vma_tranche/tranche_vma.regs_line, pipeline.tier_of + pipeline.byte_compare | PASS — split 26, regs 7, tiers 10, bytecmp 6, prio 3 (logs/textkernels-check.log). |

## Per-file status table (all three populations)

MW copies used: gate_report.py + ledger_row.py from mw-wt — md5-identical
copies exist in mw-wt, sync-go, nc3a-wt, mw-land-wt
(gate_report 4b0a9f107a110a6bb1fb86191eb18e45, ledger_row
841e570cc474db48c9013360b1bc6ded). nv_merge.py found only in sync-go
(d5f867656f6bf487154ea70122bf030a).

### (i) decomp/cwork/*.py drivers (6)

| File | Kernel found | Status |
|---|---|---|
| fh_drive.py (34L) | none — zero functions; all top-level calls are subprocess/time/open | Pure orchestration; its todo expression `[a for a in ORDER if a not in done]` is the same kernel as fi2_drive's, ported in fi2port (todos PASS) |
| fi2_drive.py (46L) | same as fh_drive | Pure orchestration; todo kernel ported (fi2port) |
| fi2_payload.py (29L) | dict-merge over raw/verdicts/fh JSON | PORTED fi2port — PASS |
| fi2_stage.py (38L) | strip leading /*…*/ + identifier rename (text) | PORTED fi2port — PASS; gcc syntax-check leg is subprocess (probe p_process: capable, not ported) |
| verify-s605-driver.py (114L) | adjudicated() = FS read + JSON ["adjudications"] lookup with exception→{} | No pure kernel over 10 lines; effect wrapper only — FS/JSON/subprocess all probed capable in 0.0.28, whole driver not ported |
| verify-s605-regen-driver.py (116L) | same as above | Same |

### (ii) MW gate/ledger tools (3)

| File | Kernel found | Status |
|---|---|---|
| gate_report.py | validate_record, validate_report, measure_clause | PORTED gateport — PASS |
| ledger_row.py | render_row, render_payload (string.Formatter) | PORTED ledgerport — PASS |
| nv_merge.py | guard chain + apply + record-diff + counts in main() | PORTED nvmerge — PASS; git-show subprocess + ledger write legs probed capable (p_process, p_fswrite), not ported |

### (iii) decomp/tools/*.py (32; census.py + build_segment.py were NZ's)

| File | Kernel found | Status |
|---|---|---|
| analyze_s865.py | crc8_table, find_function_start, flash2app/app2raw | PORTED bytekernels — PASS; disasm/literal_of capstone-bound (probe p_capstone) |
| bootregion_build.py | tc_bin, emit_registry, build_code_extent (byte-builders over FS inputs) | Not ported: build orchestration (subprocess run() + FS writes); kernels are thin byte-builders fed by FS state |
| bootregion_census.py | string_table_end, func_extent_end over capstone insns | Library-bound: capstone (probe p_capstone) |
| bootregion_gen.py | gen_band, byte_rows (C-array emission from registry JSON) | Kernel present, not ported (pure text emission; lower value than gate/ledger class) |
| bootregion_parse.py | frame_correct, maximal_runs, parse_registry, spans_tile | PORTED bytekernels — PASS |
| bootregion_probe.py (3295L) | cfg_blocks, semantic_check*, diff_run over capstone+unicorn objects | Library-bound: capstone + unicorn (probes: no packages) |
| bootregion_recover.py | build_lattice, resync_survivors, context_occurrences over decoded insns | Library-bound inputs (capstone decode in load path; probe p_capstone) |
| bootregion_retire.py | parse_registry (duplicate of bootregion_parse's) | Kernel class PORTED via bootregion_parse; main is FS + hashlib (sha256 probed) |
| build_segment.py | _section_size (NZ) | NZ ported; remainder subprocess orchestration |
| census.py | translate_runtime + aggregation (NZ) | NZ ported |
| census_s605.py | normalised_hash (capstone insns), compute_overlap/hash_sets (Counter bookkeeping over hashes), extent_hash (sha256) | Not ported: primary kernel's inputs are capstone objects (probe p_capstone); overlap bookkeeping kernel present but downstream of it |
| census_s705.py | same as s605 | Same |
| cleanup_c_readability.py | build_map (name map from JSON) | Not ported: small kernel; process() is subprocess-bound (capable per p_process) |
| fota_pack.py | digest, mover_hashes (SHA-256) | PORTED bytekernels — PASS; pack/unpack effect-bound on demonstrated absences: LZMA1 FORMAT_ALONE (probe p_xz_alone rc=1) + AES-CBC (probe p_aescbc unbound); key_iv env leg probed capable (p_env) |
| gen_asm.py | render() over capstone insns | Library-bound: capstone |
| gen_asm_vma.py | split_mnemonic, priority_order/group_of | PORTED textkernels — PASS; analyse() capstone-bound; assemble_at_vma subprocess (capable) |
| ghidra_crosscheck.py | inside_*/per-tier/unmatched kernel in main() | PORTED ghidraport — PASS (synthetic; real sample file absent) |
| ghidra_decompile.py | none — main (55L) is subprocess + FS only | Pure orchestration, no kernel |
| merge_vma_tranche.py | regs_line | PORTED textkernels — PASS; main is FS merge orchestration over restructure |
| nvdm_assemble.py | record_checksum | PORTED bytekernels — PASS; parse_records/assemble_nvdm are the same byte-kernel class but their input is the stock firmware image — out of scope per brief (firmware binaries are not inputs); load_defaults FS/JSON |
| pipeline.py | tier_of, byte_compare | PORTED textkernels — PASS; compile_candidate* subprocess (capable); semantic_check unicorn-bound (no package) |
| readability_cleanup.py | parse_insns, split_cc, classify (asm-text kernels) | Kernel present, not ported (classify consumes pipeline/gen_asm data structures) |
| rename_only_check.py | tokens + mapped compare | PORTED renameport — PASS |
| repack_gate2.py | none of its own (main over verify_ultra_oracle + FS) | Pure orchestration, no own kernel |
| restructure.py | family_of, attribute, parse_leaf, render_module_file (text kernels over census JSON) | Kernel present, not ported |
| rofs_build.py | parse_mp3_frames | PORTED bytekernels — PASS; parse_mp3_frames_any variant + build_rofs/serialise byte-builders over asset files not ported |
| test_checksum_semantics.py | py_checksum | PORTED bytekernels (= nvdm checksum) — PASS; main is ctypes + subprocess + firmware image (out of scope input) |
| tranche_vma.py | regs_line (dup), select, authorship, pool_strings | regs_line PORTED via merge_vma_tranche copy; rest not ported (attempt() is pipeline/subprocess-bound) |
| verify_c_cleanup.py | extract_code (text) | Kernel small, not ported; check() subprocess gcc (capable per p_process) |
| verify_magicpairing_oracle.py | encode_branch, apply_patches, diff_ranges | diff_ranges PORTED bytekernels — PASS; encode/apply operate on firmware image bytes (out of scope input); build_module subprocess |
| verify_ultra_native.py | diff_summary, load_keys_env (small) | Not ported: orchestration over subprocess/tempfile + verify_ultra_oracle |
| verify_ultra_oracle.py | nvdm_checksum, diff_ranges, patch_* (byte kernels) | checksum + diff_ranges PORTED — PASS; patch_* operate on firmware image (out of scope input); unpack/pack share fota_pack's demonstrated LZMA1/AES bounds |

## Net widening vs NZ

- NZ unattempted populations now covered: 6/6 drivers inventoried
  (2 kernels ported), 3/3 MW tools ported, 32/32 decomp/tools files
  inventoried with per-file kernel verdicts; kernels ported from 13
  further files, all differential PASS.
- NZ's effect-bound framing is partly stale for 0.0.28: subprocess,
  FS write/list, env and clock all exist and were demonstrated working.
  The genuinely bound capabilities are LZMA1-ALONE, AES-CBC, capstone
  and unicorn — each with a probe above.
- Remaining unported pure kernels are named per file above
  (bootregion_gen.gen_band, restructure.* text kernels,
  readability_cleanup.classify, census overlap bookkeeping,
  rofs parse_mp3_frames_any/build_rofs) — present, portable in
  principle, not attempted in this shard.
