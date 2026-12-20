# RESULTS-FU — Ghidra pilot for the S865 conversion programme

Date: 2026-12-20. Pilot scratch (project, scripts, logs, exports):
`~/workspace/airreps/ghidra-pilot/`. Machine-readable diff:
`decomp/cwork/fu-census-diff.json`. Ledger and `decomp/src/` untouched.

## What ran

- Ghidra 11.4.2 `analyzeHeadless`, `-max-cpu 1`, stock 2 GB heap cap,
  in parallel with Task FT. Import of the S865 stock raw image
  (`unpacked_V310.1.865.10_fota.bin.raw`) with `-processor ARM:LE:32:Cortex`,
  BinaryLoader at base **0x08122000** (the tooling's own flat XIP mapping:
  raw offset 0 → 0x08122000; CM4 app segment at 0x081CA000).
- Pre-script (before analysis) created the emulator tooling's memory blocks
  (SYSRAM 0x04000000/192 KiB, RAM2 0x04200000/768 KiB, DSP_SYSRAM
  0x04500000/2 MiB, MMIO 0x40000000–0x60000000 volatile, PPB 0xE0000000
  volatile), disabled the demanglers / PDB / DWARF / Windows analysers and
  **Decompiler Parameter ID** (first pass, per the research), forced ARM
  Aggressive Instruction Finder off, Function Start Search After Data on
  with `Search Data Blocks=false`. All settings verified in the script log.
- **Vector-table deviation, stated plainly:** this image has no vector table
  at the CM4 base — word 0 at 0x081CA000 is the reset handler's first
  instruction (the emulator tooling's own recorded finding; initial SP
  0x04030000 comes from a literal pool). The pre-script therefore seeded the
  CM4 entry function at 0x081CA000 instead. The only vector-table-shaped
  structure in the image sits at 0x0832E364 — *inside the dissolved data
  region* — with an initial-SP value (0x20000000) inconsistent with this
  SoC's RAM map (SYSRAM at 0x04000000). Treated as data; not seeded.
- Full auto-analysis: **951 s** on one capped CPU. Then a `-noanalysis`
  pass ran the built-in repair scripts — ArmThumbFunctionTableScript,
  FindOverlappingCodeUnitsScript, ClearOrphanFunctions,
  FindUnrecoveredSwitchesScript, AddReferencesInSwitchTable — all five
  completed headless without error (AddReferencesInSwitchTable's effect is
  unmeasured; with no selection in headless it likely changed little).
  Export: **6,488 functions**, all with entries inside the CM4 app segment
  (Ghidra found no ARM functions in the non-CM4 bytes of the raw image).

## The measurement (Ghidra vs the census of record, 11,650 rows)

### (a) Band 4 — 5,018 rows

| Ghidra's view | Rows | Share |
|---|---|---|
| Function confirmed at the same entry | 3,048 | 60.7% |
| Row sits inside a larger Ghidra function (extent disagreement) | 1,253 | 25.0% |
| Not seen at all (no Ghidra function covers the entry) | 717 | 14.3% |

Only 7 of the 5,018 rows fall inside the dissolved data region.

### (b) Dissolved data region [0x08313424, 0x083394e0) — independent cross-check

Ghidra places **exactly one** function entry inside the region across its
0x260BC bytes: `FUN_0832ee54`, size 564, not a census row. Against FS's 372
dissolved rows and zero probe winners in the region, this corroborates the
dissolution: the region is not a field of functions. The single Ghidra
entry is one candidate worth a manual look before band X closes the
region for good — it may be a genuine embedded function or Ghidra
overreach into structured data; the pilot does not adjudicate it.

### (c) Functions Ghidra finds that the census missed

**367 entries** inside the app segment are not census rows (173 of size
≥ 64 B, 79 of 16–63 B, 115 under 16 B — the small bucket will be heavy in
thunks and case bodies; the ≥ 64 B bucket is a real lead list). Examples:
0x081cb3e8 (230 B), 0x081d1404 (124 B), 0x081d18f4 (252 B). Untriaged:
these are candidates for a census-addendum tranche, not verdicts.

### (d) Calibration against the 1,803 already-converted functions

| | Count |
|---|---|
| Ghidra has an entry at the converted address | 1,283 (71.2%) |
| — extent exactly agrees with the proven census size | 1,208 (94.2% of 1,283) |
| — extent disagrees | 75 (median delta −8 B; range −880…+2058) |
| No Ghidra entry at the converted address | 520 |
| — of those, the address sits inside a larger Ghidra function | 462 |

**Plain reading:** where we hold emulator proofs, Ghidra *merges* — 462 of
1,803 proven functions (26%) are folded into larger Ghidra bodies
(tail-call folding and shared bodies), and 5.8% of matched extents differ.
Ghidra is therefore the weaker authority on extents wherever a proof
exists. Its census value is triage and candidate generation, never
adjudication. Total Ghidra functions in the segment: 6,488, against the
census's 11,650 rows — consistent with FP's calibration that the true
function count is ~7,000.

## Batch-decompile sample (50 band-4 rows, evenly spread)

- 24 of 50 produced C; the other 26 have no Ghidra function at the census
  entry (the (a) inside-larger / not-seen rows) — an export-side adapter
  must fall back to decompiling the containing function or skip.
- Speed: median **102 ms**, mean **169 ms**, max 495 ms per function;
  4.1 s of decompile time for the whole sample. At the mean rate a full
  band-4 export is ~15 min of single-core compute (plus JVM/project
  overhead per run; one reused DecompInterface, as briefed).
- Output shape: readable structured pseudocode (`undefined4 param_1`,
  `FUN_081ca9d8(...)` callees, `uVar/iVar` locals, no prototypes — expected
  with Parameter ID off). Post-processing a candidate needs before our
  verify chain accepts it: (1) a generated header mapping each
  `FUN_<addr>` callee to the chain's expected symbol/stub for that address;
  (2) `undefinedN` → fixed-width integer typedefs; (3) the entry symbol
  renamed to the record's census symbol. All three are mechanical,
  per-record, and checkable by the chain's existing compile step. Nothing
  in the sample output looked structurally unusable.

## Incidents

- The first import attempt was killed ~7 min in by a runtime restart (no
  save file written); the re-run completed cleanly (exit 0, save
  succeeded). No pilot data lost beyond the re-run's 16 min.
- JDK trap, recorded for reuse: Ghidra 11.4.2 headless refuses both the
  system JDK (JRE-only, no `javac`) and the DSP-era bundled `-jre` path.
  Working invocation needs
  `JAVA_HOME=~/workspace/airreps/decomp-tools/jdk-21.0.13.1+2` (the full
  bundled JDK).
- Decompiler warnings on one function (0x08350260): it references code in
  uninitialized SYSRAM — scatter-loaded RAM code/veneers on this SoC. That
  function's decompilation is degraded; expected, not a pilot defect.

## Recommendation

**(a) Adopt Ghidra census pre-clean before band 4? Yes — as a triage
overlay, not a gate.** Cost is already paid (the project persists in the
pilot dir; re-export is minutes). Use it to order band 4: probe the 3,048
entry-confirmed rows first; route the 1,253 inside-larger rows to extent
adjudication (the FS pattern) before probing; treat the 717 not-seen rows
as dissolution suspects that still need per-record evidence. Do NOT let
Ghidra veto a row — calibration (d) shows it merges proven functions.
Also queue the 367 Ghidra-only entries (c) as a small triage population,
and the one data-region entry (b) with band X.

**(b) Adopt batch decompile as a second candidate source? Yes, for band
4's callee-dependent stratum.** ~169 ms/function makes a full band-4
candidate export cheaper than one tranche's steering pass, and the output
needs only a small mechanical adapter (header + typedefs + symbol rename)
before the existing differential chain can judge it. gen_band stays for
the rows Ghidra cannot see and as the independent second opinion; every
candidate, from either source, promotes only through the same proof gate.

**(c) Later steps — cost sketch.** Custom ARM FunctionID database: build
from our own 1,803 proven conversions as the library source; a day-scale
scripting job (library creation + a validation pass against a second
image), value realised when S705/S605 un-park (name/signature propagation
across models). BSim: an H2 embedded database stands up in ~an hour for a
single-user pilot, ingest is one analysis-order pass per image, queries
are cheap; PostgreSQL only if it becomes multi-image routine. Both are
cross-model tools — they buy nothing for S865 band 4 itself, so defer
until the parked models resume; the .fidb is the cheaper of the two and
the one to build first when that day comes.

Skipped by design (ponytail): no Parameter ID quality pass, no SVD
peripheral labelling, no BSim/FunctionID build — none of them change the
pilot's three questions. Risk to know: Ghidra's function list reflects one
analysis configuration; a Parameter ID pass later will move some extents,
so the diff numbers are a snapshot of the first-pass configuration, not a
constant of the image.
