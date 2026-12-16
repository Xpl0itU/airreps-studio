# RESULTS-EK — S705 candidate batch gated through the differential ladder

Task EK, 2026-12-16. Population: the 2,115 self-contained <32 B
candidates generated for the S705 model (Pro 2 V5.3 TB, image
`unpacked_V310.1.705.59_fota.bin.raw`, segment base 0x081CA000) by the
Freebuff batch in `~/workspace/freebuff-scratch/batch-s705` (Task EH),
plus the 17 quarantined compiler-intrinsic originals judged alongside
their no-builtins replacements. Ladder = the CV/CX pattern retargeted:
byte-compare across GCC 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET
19.1.5 at -Os/-O2/-O1/-O0 (`probe_ek.py`), then the seeded 128-case
VMA differential with basic-block coverage adjudication
(`verify_ek.py`, verify_band) for every non-C-byte record with a
semantic build. Promotions rest on fresh ladder evidence only; the
S865 ledger and surfaces were not touched.

## Outcome (2,115 records, all adjudicated)

| form | count |
|---|---|
| C-byte | 744 |
| C-semantic | 1,111 |
| asm (stay) | 260 |

Probe tiers before adjudication: 744 C-byte / 1,036 C-semantic /
335 asm. The differential confirmed 1,112 of the 1,370 rechecks;
75 probe-asm records with a semantic build were promoted on PASS.

## Stay census (260)

| class | count | note |
|---|---|---|
| inconclusive | 142 | differential INCONCLUSIVE (unresolved state divergence class, as on S865) |
| candidate wrong | 54 | extended differential FAIL — flat-wrong candidates |
| coverage-incomplete | 51 | semantic PASS but ≥1 basic block unexercised by the coverage case set; directed-case targets for the follow-up tranche |
| harness crash/hang | 10 | verify runner segfaults in Unicorn native code (9, each reproduced in isolation, exit 139) or exceeds the 300 s bound (1: 0x08258334); no verdict taken — 0x081e57d0, 0x081f4f80, 0x081f4f94, 0x081f7768, 0x08243054, 0x08258334, 0x082756e4, 0x0829356e, 0x08293584, 0x082fe786 |
| TBH-extent | 1 | 0x081cc090: tbb/tbh case target 0x081cc0b6 out of span in the coverage pre-scan |
| artefact-refused | 1 | 0x082fd6d0: VFP — original is `vldr.w d0,[pc,#4]; bx lr`; its only effect lands in VFP register d0, which the runner does not observe; candidate passes only through that blindness (CV/CX refusal class). The other 12 VFP-listing functions were already asm at probe |
| no passing candidate | 1 | 0x081de5ac (VFP listing; no compiler produced a passing build) |

Two further records first suspected as crashers (0x08239efa,
0x08358bd4) passed cleanly in isolation — the in-shard segfaults there
were cumulative process state, not record-determined; both carry the
isolated PASS adjudication.

## Quarantine (17 intrinsic-idiom originals)

Judged on ladder evidence per file; the passer won, ties went to the
no-builtins replacement. Final forms: 6 originals won (5 C-byte —
0x0827f1a2, 0x0827f1cc, 0x0833f198, 0x0833f270, 0x0833f3dc, where the
builtin form byte-matches and the replacement does not — and 1
C-semantic, 0x0833e948, beating an asm replacement); 11 replacements
won (9 C-semantic, 1 C-byte, 1 asm — 0x082fca70, the vsqrt function,
stays asm in both forms). Compiler builtins are legitimate C
facilities; the quarantine was a symbol-discipline flag, and the
byte-evidence favours the builtin originals where it speaks.
Per-file choices + reasons: `cwork/quarantine-choices-ek.json`.

## Per-model totals established

S705 census: 11,493 functions. This batch was its entire <32 B
self-contained population (2,115). `ledger-s705.json` now carries
c_conversion records for all 2,115: **744 C-byte + 1,111 C-semantic +
260 asm**; the remaining 9,378 census functions (≥32 B or
non-self-contained) are untouched by this tranche. Staged sources:
1,855 files in `src/unassigned/` (5 carry an `_s705` suffix where the
plain name was an S865 staging of a different function at a colliding
filename), all passing `arm-none-eabi-gcc -fsyntax-only`
(Cortex-M4/Thumb): 1,855/1,855.

## Machinery adaptations for the model

- `probe_ek.py` / `verify_ek.py`: ae2_probe / verify_band retargeted
  by patching the image global in FOUR places — cprobe, the private
  ae2 instance, verify_band itself, and `gen_band`, which carries its
  own S865 image global (a first verify run computed coverage against
  S865 bytes; its 15 adjudications were discarded and the shards
  restarted). S865 SYMBOL_OVERRIDES / SPAN_OVERRIDES / RETURNS_VALUE
  cleared so no S865 verdict leaks into S705.
- FLASH_OF_RAW0 for S705 = 0x08122000 (segment base 0x081CA000 −
  census raw offset 0xA8000), verified against the scatter_copy bytes
  at 0x081CA180.
- Run resilience: per-function checkpointing in both passes; probe
  shards OOM-killed repeatedly and verify shards hit OOM kills,
  Unicorn segfaults and three runtime restarts — every run resumed
  from checkpoints, no verdict lost. Seeded-window caches were
  resized (probe 16, verify 48 entries) as a memory/speed trade;
  cache size cannot change verdicts (pure function of the seed).
- Address lists and logs moved from /tmp into cwork/ after a runtime
  restart wiped /tmp.

## Follow-up tranche material

- 51 coverage-incomplete records: directed-case steering targets
  (the steering-synthesis tool applies unchanged).
- 142 inconclusive + 54 flat-wrong: candidate regeneration targets.
- 10 harness crash/hang records: the Unicorn segfault reproduces in
  isolation on 9 — a runner robustness fix (per-record subprocess
  isolation) would recover verdicts for the whole class.
- S705 remainder: 9,378 functions outside this population.
