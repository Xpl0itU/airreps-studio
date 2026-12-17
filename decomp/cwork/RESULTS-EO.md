# RESULTS-EO — S605 candidate batch gated through the differential ladder

Task EO, 2026-12-16/17. Population: the 2,148 self-contained <32 B
candidates generated for the S605 model (AirPods 4 V3 TB, image
`unpacked_V310.1.605.27_host-stock_fota.bin.raw`, segment base
0x081CA000) by the OpenCode batch in
`~/workspace/freebuff-scratch/batch-s605` (Task EH; EF checks all
green, `verify-failures.json` empty; no quarantine for this model).
Ladder = the CV/CX pattern as retargeted by Task EK, reused — the
four EK tools were parameterised in place (`LADDER_MODEL` env,
default `s705`; no parallel tool family): byte-compare across
GCC 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
-Os/-O2/-O1/-O0 (`probe_ek.py`), then the seeded 128-case VMA
differential with basic-block coverage adjudication
(`verify_ek.py`, verify_band) for every non-C-byte record with a
semantic build. Promotions rest on fresh ladder evidence only; the
S865 and S705 ledgers and surfaces were not touched.

## Outcome (2,148 records, all adjudicated)

| form | count |
|---|---|
| C-byte | 735 |
| C-semantic | 1,158 |
| asm (stay) | 255 |

Probe tiers before adjudication: 735 C-byte / 1,079 C-semantic /
334 asm. The differential confirmed 1,164 of the 1,412 rechecks —
including 142 probe-asm records promoted on PASS — and 6 of the
confirmed were then refused as VFP-artefacts (below), leaving
1,158 C-semantic.

## Stay census (255)

| class | count | note |
|---|---|---|
| inconclusive | 144 | differential INCONCLUSIVE (unresolved state divergence class, as on S865/S705) |
| candidate wrong | 52 | extended differential FAIL — flat-wrong candidates |
| coverage-incomplete | 51 | semantic PASS but ≥1 basic block unexercised by the coverage case set; directed-case targets for the follow-up tranche |
| VFP-artefact refused | 6 | confirmed only through the runner's VFP blindness (below) |
| TBH-extent | 1 | 0x081cc090: gen_band coverage pre-scan raises `Unsupported: tbb/tbh case target 0x081cc0b6 out of span` — the same record, target and class as EK's S705 TBH stay; probe-tier semantic PASS (31 cases) does not substitute for the coverage adjudication |
| no passing candidate | 1 | 0x081de5ec (VFP listing: `vcvt.u32.f32 s15,s0; vmov.w r0,s15` — no compiler produced a semantic build at probe) |

## VFP-artefact refusals (6)

The runner compares core registers R0–R12 and memory writes only;
no VFP register is seeded or observed (ae2_probe register set).
Twelve S605 candidates have VFP listings; six reached confirmed
C-semantic with their entire effect inside VFP state, so the PASS
is vacuous — the CV/CX/EK refusal class, applied per record in
`dispositions-eo-final.json`:

- 0x083014f0 — `vldr.w d0,[pc,#4]; bx lr`, the constant-load stub
  identical to EK's refused 0x082fd6d0.
- 0x08244834, 0x0824484c, 0x08244864, 0x0824487c — int→float
  scale (`vmov/vcvt/vldr/vmul`), result only in s0.
- 0x082fff58 — fabsf (`vmov/bic/vmov`), result only in s0; the
  candidate returns its integer argument and never produces the
  s0 result at all.

The other six VFP listings were already asm at probe or were
downgraded on the differential's observable effects (0x082e51ac /
0x082e51c4 move values through core registers and memory, so their
INCONCLUSIVE verdicts rest on observed state).

## Per-model totals established

S605 census: 11,631 functions. This batch was its entire <32 B
self-contained population (2,148). `ledger-s605.json` now carries
c_conversion records for all 2,148: **735 C-byte + 1,158
C-semantic + 255 asm**; the remaining 9,483 census functions
(≥32 B or non-self-contained) are untouched by this tranche.
Staged sources: 1,893 files in `src/unassigned/` (112 carry an
`_s605` suffix where the plain name was an S865/S705 staging of a
different function at a colliding filename), all passing
`arm-none-eabi-gcc -fsyntax-only` (Cortex-M4/Thumb): 1,893/1,893
(batch checker over the staged list; the list's final entry,
unterminated-line, additionally verified standalone).

## Machinery adaptations for the model

- `probe_ek.py` / `verify_ek.py` / `merge_ek.py` / `stage_ek.py`
  parameterised by `LADDER_MODEL` (default `s705`, EK behaviour
  unchanged): image path and file names derive from the model.
- FLASH_OF_RAW0 differs per model and is patched in all four
  places EK identified plus the FLASH bindings themselves
  (cprobe, ae2_probe's import-time copy, verify_band, gen_band):
  S605 = 0x0810C000 (segment base 0x081CA000 − census raw_offset
  0xBE000; S705's was 0xA8000 → 0x08122000), verified against the
  scatter_copy bytes at 0x081CA180 before the first adjudication.
  All S865/S705 per-model overrides cleared.
- Verify ran batch-isolated from the start (EK lesson):
  `verify-s605-driver.py` split the 1,412 rechecks into batches
  of 40, each a fresh subprocess (3 workers); a batch that crashed
  or timed out kept its per-record checkpoints and its remaining
  records were re-run in single-record subprocesses (300 s bound).
  Records that passed only in isolation carry the isolated PASS.
- One record, 0x082956e4, first lost its isolation slot to the
  /tmp incident below; a clean isolated rerun afterwards confirmed
  it C-semantic (blocks 1/1) and it is staged as such.

## Run incidents, no verdicts lost

- /tmp is a 512 MB tmpfs shared with other work on this box; it
  filled mid-run (another project's 497 MB file) and gcc temp
  writes died with "No space left on device", killing whole
  verify batches at random records. Root-caused from the batch
  stderr (cprobe's `compilation terminated`), fixed by pointing
  TMPDIR at a workspace directory in the driver; every affected
  record was re-run — no verdict rests on a disk-full run.
- Repeated VM/runtime restarts (7+) killed the driver and probe
  shards; per-function checkpointing in both passes resumed
  everything, no verdict lost.
- Unicorn segfaults (rc -11) and batch timeouts (rc -1) hit
  several batches, as on EK; the isolation protocol recovered
  every record except the TBH-extent stay above.

## Follow-up tranche material

- 51 coverage-incomplete records: directed-case steering targets
  (the steering-synthesis tool applies unchanged).
- 144 inconclusive + 52 flat-wrong: candidate regeneration targets.
- 6 VFP-artefact refusals: recoverable only by a runner that
  seeds/observes VFP registers (harness extension, CV/CX class).
- 1 TBH-extent record: needs the extent correction before the
  coverage pre-scan can run (same fix as the S705 twin).
- S605 remainder: 9,483 functions outside this population.
