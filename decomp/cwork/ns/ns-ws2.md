# NS-WS2 — Rust parts audit of shipped .CUSTOM v5 (S865), Workstream 2 only

AUDIT ONLY. No source, package or ledger standing changed.
Generation tree: JV2 commit
`743bb2bd00ddf6de4e82c37adcdae032aed93e55` (worktree
`~/workspace/airreps/ns-ws2-wt`, branch `ns-ws2`).
Artefact audited: `public/firmware/custom/V310.1.865.10_custom_fota.bin`,
sha256 re-derived this run:
`2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee`
(1,618,432 B) — matches the briefed sha.
rustc: `$HOME/.cargo/bin/rustc` = 1.100.1 (pinned, verified this run).

DISTINCTION (as briefed, verified): NK reverted 0x08210a60's
Rust source on main (commit `1b74c80b4`, "revert placed record
0x08210a60 to its shipped (JV2) source") after NB's post-build
optimisation (c6d7dcea1). The GENERATION tree holds the shipped
source: generation `decomp/src/rust/find_table_entry__08210a60.rs`
sha256 `4cfe33301497…` == the JV2 row's recorded rs_sha256 ==
current main file. Auditing shipped bytes against the generation
tree is correct, not a discrepancy.

## Per-record results (150 placed: 149 spans + 1 contained alternate)

Full table: `ns-ws2-rust-table.csv` (this directory).
Drivers: `ns_table.py`, `ns_unpack.py`; raw outputs in this dir.

(i) PRESENCE — fresh ON segment build on the generation tree
(`build_segment.py --model 865 --baseline custom --rust-ports`,
each port compiled at its recorded per-record config:
123 gcc13@-Os, 27 gcc13@-Oz) produced segment sha256
`d9d0707a7b60b87029ae48136a8e2d1937250707a14063ad541688c2272e9343`.
Unpacking the shipped package fresh (fota_pack, keys from the
gitignored env file, values never printed) gives shipped CM4
sha256 == that same `d9d0707a…`, byte-identical to the fresh
build over the whole 1,691,648 B segment. Per-span comparison
(fresh segment slice vs shipped CM4 slice): **149/149 PASS,
0 FAIL**. JU's `asbuilt_verify.py` re-run fresh on the fresh
build: placed 149, asbuilt_ok 149, asbuilt_bad 0 (segment slice
== ELF section bytes; differs from raw object .text only inside
relocation sites) — `asbuilt-fresh.json`.
The 150th record, 0x08294ecc, is the contained alternate: no
span of its own (its address carries its containing entry's
bytes), so presence is N/A-by-construction, exactly as recorded.

(ii) CORRECTNESS — LZ's differential tester
(`decomp/cwork/tools/fn_diff_test.py`, corpora a+b+c,
harvest `decomp/cwork/lz/harvest-boot.json`, daemon pinned via
AE2RUN_BIN to the IU counting build, sha256 `70316643c6de35…`,
the same build MJ/JV2 pinned) re-run fresh for all 150 records
in one batch (`fndt-all.json` / `fndt-all.log`, 622 s):
**verdict IDENTICAL 150/150; corpus (a) — the record's own
gate corpus — comparable counts match the recorded JV2 case
counts for all 149 span records (0 mismatches; total comparable
8,762 incl. the alternate's 104, divergent 0, joint_fail 0)**;
corpus (b) boundary cases also 0 divergent everywhere.
Corpus (c) trace-harvested states: tested for 1 record only
(0x08267e78: 1 comparable, 0 divergent); the other 149 are
"untestable: record absent from the harvest" — the known LZ
blind spot, stated, not silent.
GATE GAP (explicit): per-record BLOCK COVERAGE was NOT
re-derived. `fn_diff_test.py` emits comparable/divergent per
corpus but no block-coverage figure; the recorded coverage
figures live in ledger proof text (parseable in that form for
only 37/150 placed records) and were not independently re-run.
The gate leg is therefore reproduced on comparable-count +
failures (0) + identical verdict, NOT on coverage. The CSV
carries `fresh_block_coverage = NOT RE-RUN` on every row.

## Full-package legs (all re-run fresh this run)

- Boot trace (emulator CLI, generation tree, against the
  packaged files): stock 24,002,595 insns / 50,000,001 cycles;
  **v5 24,002,669 insns / 50,000,002 cycles**; both stop
  `budget`, pc `0x4000920`. Delta **+74 insns / +1 cycle** —
  the recorded explained profile (MSF §7 / MSG §5): sole fault
  event in both is stock's own BusFault read of 0x1c20b608 at
  PC 0x081e50d2 (v5 fires it 6 cycles earlier, 6,938,000 vs
  6,938,006). `boot-v5-fresh.json`, `boot-stock-fresh.json`.
- ON-vs-OFF build diff: fresh OFF segment sha256
  `3996c307f25244d3…` (the standing C-only segment). ON vs OFF:
  **653 diff ranges / 12,754 bytes, 0 ranges outside the merged
  union of the 149 placed Rust spans** (adjacent-span seams
  merged before containment, as the build's own check does).
- MagicPairing harness (build_custom_firmware.run_harness on
  the fresh ON build's module): **93 checks, all passed**
  (PASS_COUNT 93, harness's own "all checks passed" require
  satisfied) — `mp-harness.log`.

## Findings

None. No presence failure, no gate non-reproduction, no
unexplained full-package delta found in Workstream 2 scope.

## Not re-run / limits

- Per-record block coverage: NOT re-run (see gate gap above).
- `build_custom_firmware.py --check --rust-ports` (full
  package witness, ~795 s in JV2) was NOT re-run as a separate
  leg; its substance for the Rust parts — byte-identical
  reproduction of the shipped CM4 from generation sources —
  was proven directly by the fresh ON build + fresh package
  unpack comparison above. The non-Rust audit legs of
  `build_model` (NVDM/ROFS/header audits) are other shards'
  scope, not WS2.
- First fn_diff attempt without AE2RUN_BIN spent ~15 min
  rebuilding the ae2run daemon from source in this worktree
  and was killed; all reported fn_diff numbers come from the
  pinned-daemon batch run. The stray daemon build artefacts
  were removed; the worktree carries only `decomp/cwork/ns/`.
- Emulator numbers only; nothing flashed; no hardware claim.
