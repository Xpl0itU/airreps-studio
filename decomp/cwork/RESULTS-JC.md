# RESULTS-JC — the Rust-to-package path for v5 (Task JC/JC2)

S865 only. No package was built or published by this task; the
prototype builds and the audit rehearsal ran in a scratch
worktree (`~/workspace/airreps/jc2-wt`, HEAD 4631e4dd plus the
JC2 tool commits) and the rehearsal package bytes were deleted
after the audit. The ledger was not touched.

## 1. Placement census (the headline)

Recounted from the ledger and `src/modules.json` (method:
`decomp/cwork/jc/census.py`; data: `census.json`,
`census-rows.jsonl`, 209 rows):

- Records ported to Rust (ledger `c_conversion.source` ends
  `.rs`): **209**.
- Records segment-placed in the custom build (ledger
  `byte_compare == "PASS"`, the `promoted_865()` rule): **999**
  of the 1,000 manifest entries.
- **Intersection: 0.** No ported record is in the manifest at
  all (ported ∩ manifest = 0). Every port currently ships as
  stock residue; the standing build has no placement for them.

**v5's honest Rust content through the standing placement rule
is 0 functions and 0 bytes.** The ports were drawn from the
readability programme's pool (span ≥ 40 B C-semantic records),
which is disjoint from the byte-PASS placed set. Making Rust a
large share of a future build requires preferential porting of
the 999 placed records, not more ports of unplaced ones.

Port geometry (209 rows): Rust `.text` totals 30,944 B against
25,528 B of census spans (+21%); 21 ports fit their own span,
188 exceed it. Exceeding is not itself a blocker (a section may
extend into following residue); the binding limits are the
placement audits in §2.

## 2. Path design (in-tree, opt-in)

`decomp/tools/build_segment.py --rust-ports` (default off;
refused unless model 865 + baseline custom). Selection is the
ledger alone: a record enters only when its
`c_conversion.source` names an existing `.rs` file and the
record is in the census. Each candidate is compiled with the IR
pipeline's recorded rustc config (edition 2021, crate-type lib,
target thumbv7em-none-eabi / -eabihf for FP sources, opt-level
mapped from the record's chain config, codegen-units 1,
panic=abort, overflow-checks off, target-cpu cortex-m4), then:

- **Object normalisations** (both mirror existing practice):
  `.ARM.exidx` / `.ARM.extab` unwind sections are stripped —
  rustc emits an 8 B exidx per function; the C contract of this
  build has none (verified: 0 C objects in a full build carry
  one) and nothing in the image unwinds. The entry section's
  alignment is forced to 2 with objcopy — the identical step
  the IR adapter applies (`fw_opt_driver_rs._prefixed_obj`);
  at 4-byte alignment ld grows sections placed at 2-mod-4 VMAs
  into the following residue chunk (two link refusals in the
  first prototype run: 0x08290f52, 0x08364062).
- **Per-object audit before placement**: exactly one defined
  text symbol; every undefined symbol in an address-binding
  shape the segment link resolves (`ext_<addr>` / `fn_<addr>` /
  `*__<addr>`); no allocated section besides `.text.<entry>`.
  A flash segment image has no home for `.bss` / `.rodata`.
- **Displacement guards** (fail-closed, added after the first
  prototype convicted the naive path — §3): guard A at
  insertion on census spans, guard B after the section-size
  audit on audited spans. A Rust entry is refused if its span
  would cover the start of any entry the C build places (or of
  another Rust candidate), or if its section is shorter than
  its census span (the tail would silently be stock residue).
- A byte-PASS record that is also Rust-sourced is refused by
  name (the C form wins; per-record source selection is future
  work). None exists today (§1), so this is a guard rail, not
  a loss.
- Entries join the promoted set before the MagicPairing
  supersede, so all standing placement machinery applies
  unchanged; placed Rust spans carry cls `source-rust` and join
  the declared confinement change set. The report gains a
  `rust_ports: {placed, refused}` section, every refusal named
  with its reason. Mode off changes no existing code path.

## 3. Prototype proof (scratch worktree)

- **Mode OFF**: built segment SHA-256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
  — the standing custom segment hash, reproduced byte-for-byte.
  1,002 promoted functions, confinement PASS.
- **First ON run (pre-guard)**: the audit refused all 209 on
  the exidx sections; after the strip, the link refused two
  misaligned sections; after both normalisations the build
  placed 198 and confinement passed — but containment had
  silently swallowed 31 C-placed entries under extended Rust
  sections, and **15 of the 31 carried different bytes than
  the OFF image**. That conviction is why the guards exist.
- **Final ON run (guarded)**: exit 0, **confinement PASS**
  (30,127 diff bytes vs stock, 0 outside the declared change
  set), built SHA-256
  `eb0ca3d16bd1dd7949272048de0414128442b45f3b35216e6c9dbcb5a918954f`.
  - **160 Rust records placed, 22,932 audited bytes**
    (provenance `source-rust`); promoted total 1,162 =
    1,002 + 160 exactly; no entry left `not_placed`; the
    contained-alternate set is identical to the OFF build's.
  - **Invariant, verified byte-for-byte**: every ON-vs-OFF
    difference (843 ranges, 22,115 bytes) lies inside a placed
    Rust entry's audited span; C provenance is unchanged
    (305,442 B in both builds). No proven C byte moved.
  - **49 refused, all by name**: 11 allocated-section
    (10 `.bss` — 0x081ccf70's 4 B state cell and nine 2,048 B
    `FRAME` statics from the IR frame model — plus 0x082e28c4's
    12 B `.rodata`); 21 displacement (3 at census spans,
    18 at audited spans); 17 section-shorter-than-census-span.
- **As-built verification, all 160 placed records**
  (`decomp/cwork/jc/asbuilt_verify.py`): the segment slice
  equals the linked ELF's section bytes, and differs from the
  raw object only inside the object's declared relocation
  sites — the link patched exactly the audited bindings.
  160 OK, 0 bad. Against JC's independent census objects, 157
  are byte-identical and 3 differ (sources edited after the
  census by IR5/IV2 work; the build objects govern). Each
  record's behavioural standing remains its IR formed-chain
  proof; this task re-proved placement, not behaviour.
- **Package-audit rehearsal** (scratch only; the pipeline's own
  `build_model` with the segment leg fed the ON prototype;
  package bytes deleted after): header SHA-256 valid,
  pack/unpack round-trip exact, per-segment TLV SHA-256
  recomputed, packaged CM4 == the ON segment hash, **DSP0 ==
  stock**, independent confinement re-check PASS (996 diff
  ranges, 0 outside the 177-region change set), **NVDM record
  diff vs stock exactly {3901, F202, F203, FC06}**, ROFS
  inventory and per-content accounting PASS (35 files: 28
  adopted, 3 ours, rest stock), MagicPairing harness 93 checks
  PASS. The one audit leg not rehearsed is the emulator boot
  trace (needs the packaged file in the emulator harness);
  only a real v5 build runs it. Rehearsal record:
  `decomp/cwork/jc/rehearsal-audit.json`.

## 4. v5 readiness

A v5 build from today's tree with the flag on would contain:
v4's full content plus **160 Rust functions (22,932 B)** placed
as source, 49 ports refused by name, and no other change (the
OFF/ON invariant in §3 is the guarantee). Extra steps beyond
v4's, in order:

1. Plumb the flag through `scripts/build_custom_firmware.py`
  (`run_segment_build` invokes the segment build with fixed
  arguments today) and record `rust_ports` in the manifest.
2. Release gate: `rust_ports.refused` must be empty or each
  refusal waived by name in the manifest. Clearing the 49:
   the 11 allocated-section ports need the IR frame-model fix
   (the 2,048 B `FRAME` statics and the one state cell need a
   home the segment format does not have — e.g. caller-provided
   frames as the C forms use); the 21 displacement refusals
   clear only if the neighbouring placed entry moves or the
   port shrinks to its span; the 17 shrink refusals need a
   standing decision (accept a section shorter than the stock
   extent with the tail as residue, per record, or keep
   refusing — this task keeps refusing).
3. The boot-trace audit leg on the packaged v5 (not rehearsed
   here) plus the standing flash gates, unchanged.
4. For Rust to be a large share rather than an addition:
   preferential IR porting of the 999 byte-PASS placed records
   (§1), and per-record source selection so a record with both
   forms can be built from its `.rs`.

## §gates (Ship-It, adapted)

- (a) Promotion headers vs raw output: the build report's
  `rust_ports` lists were reconciled against the final promoted
  set by the build itself (`not_placed` marking) and against
  the raw segment bytes by the as-built verification (160/160).
- (b) Counts re-derived from raw files: census recounted from
  the ledger + manifest (209 / 999 / 0); prototype counts from
  the build report and re-derived from the two segment images
  (invariant check over raw bytes, §3).
- (c) Staged sources syntax-checked: `build_segment.py`
  byte-compiles (`py_compile`) at every JC2 commit.
- (d) Name scrub: 0 occurrences of the maintainer's personal
  name in the JC2 commits and this file (grep against the
  scrub pattern).
- (e) Confinement: OFF build reproduces the standing segment
  hash byte-for-byte; ON prototype confinement PASS in the
  segment build and again in the independent packaging
  re-check.
