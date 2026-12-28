# RESULTS-IR — Rust port pilot: the C→Rust pipeline and a first ported set

Phase 5 opens under the maintainer's explicit direction
(2026-12-28: do everything, including the rust rewrite).
This file's §1–§2 are the pipeline design, written before
any porting; §3 is the ABI verification; §4 the pilot
results; §5 the portability map; §gates the Ship-It gates.

## §1 Target, ABI, build discipline

**Target triple: `thumbv7em-none-eabi`** (rustc 1.100.1,
targets added via rustup for this task), codegen pinned
with `-C target-cpu=cortex-m4`. This is the CM4 build's
own contract: cprobe's CPU_FLAGS are `-mcpu=cortex-m4
-mthumb -mfloat-abi=soft`, and every chain signature is
`(uint32_t a0..a3) -> uint32_t`, so all arguments cross
the boundary in core registers r0–r3 and the return in
r0 under either float ABI — the float ABI choice is
invisible at the boundary of every record in this
programme.

**FP_HARD records.** The C FP_HARD class (sources using
the `_f32`/`_u32f` bit-view helpers) builds
`-mfloat-abi=hard` because a soft-float C build lowers
float arithmetic to `__aeabi_*` libcalls that do not
exist in this image. The Rust equivalent, verified
empirically before the pilot (§3): under
`thumbv7em-none-eabi`, rustc/LLVM emits VFP instructions
inline for f32 arithmetic (`vmov s0, r0; vmul.f32;
vadd.f32; vmov r0, s0` on a probe) and references **zero**
FP libcalls. A port that uses f32/f64 arithmetic is
nevertheless built for `thumbv7em-none-eabihf`, mirroring
the `-mfloat-abi=hard` flag swap exactly; the boundary
is unchanged because the signatures carry u32 bit
patterns, never float types. Every Rust object passes
the GU FP-libcall scan (`_check_fp_libcalls`' regex over
`nm -u`): any surviving `__aeabi_(f|d|…)` symbol is a
loud refusal, never a verdict — f64 arithmetic lands
there (Cortex-M4 has no double FP; a hard-float C build
fails the same way), as does u64 division
(`__aeabi_uldivmod`, refused by the link step below).

**Per-record build configs.** The pilot records are all
`gcc13@-Os` (the size-ledger resolution of record, IC
§1). The config names the chain recipe and the binutils
the VMA link uses; the candidate compiler becomes rustc
with the recorded opt mapped: `-Os` → `opt-level=s`,
`-O2` → `2`, `-O1` → `1`, plus `-C codegen-units=1`,
`-C panic=abort`, `-C overflow-checks=off` (the C
sources' wrapping arithmetic is the semantics of
record), `-C debuginfo=0`. Proof text for a ported
record states both halves (chain recipe + rustc build).

**no_std discipline.** Each record's Rust source is a
standalone crate root: `#![no_std]`, compiled
`rustc --edition 2021 --crate-type lib --emit obj`.
No allocator, no std, no formatting. Ports mirror the
C's raw-pointer style, so no panic path is reachable
and no panic symbol is referenced; this is verified per
object, not assumed — the link step (§2) refuses any
undefined symbol that is not an `ext_<addr8>` binding
or the record's own `func_` self-call.

**Symbols.** The entry is
`#[no_mangle] pub extern "C" fn fn_<addr>(a0: u32, a1:
u32, a2: u32, a3: u32) -> u32` — the exact symbol and
signature the chain derives from the C tree. Callees
are declared in an `extern "C"` block under their
`ext_<addr>` names with the C prototypes transcribed.
rustc emits the entry in its own `.text.<symbol>`
section, which is the section every extraction path in
the chain already reads.

## §2 How a Rust object enters the candidate path

fw-opt's variant mechanism swaps a C source file and
re-runs `fw_opt_driver.py`; it cannot take a Rust
object as-is (the driver compiles the swapped file
with GCC). The smallest adapter, built for this task:

- **`decomp/tools/fw-opt/fw_opt_driver_rs.py`** — a
  sibling of `fw_opt_driver.py` with the identical
  standing chain configuration (hm_run's: HA_EXT,
  frame-shift calibration, JOINT_STEERING/GI_EXT, M1
  off, VMA_LINK + PREFIX_MOD4_2 on). Two differences:
  (a) before adjudicating, it patches
  `compile_candidate` in both the `ft_formed` and
  `gi_formed` namespaces with a Rust-aware version
  that, for a `.rs` probe source, builds the object
  with rustc and feeds the chain's own `_link_extract`
  (the same VMA link: `ext_<addr8>` bindings, the
  `func_` self-call binding, `.cand_rodata`
  materialisation, the Task DZ orphan-section
  tripwire); for a `.c` source it delegates to the
  original, so the driver is a strict superset.
  (b) its standalone size/byte-tier compile builds the
  Rust object and extracts `.text.<symbol>` through
  the same `cprobe.section_bytes`.
- **PREFIX_MOD4_2 (addr % 4 == 2).** The C path
  assembles a 2-byte nop into the head of
  `.text.<symbol>` and links at addr−2. The Rust path
  assembles the same nop as a one-line prefix object
  (GNU as), forces the Rust entry section's alignment
  to 2 with objcopy, merges the two objects with
  `ld -r` (prefix first; a size assert proves no
  alignment padding crept in), and calls the same
  `_link_extract` at addr−2; the extracted prefix is
  asserted `00 bf` and stripped, exactly as the C
  path asserts.
- **Orchestration: `decomp/cwork/tools/ir_run.py`.**
  Per record: baseline via `fw_opt_driver.py` on the
  shipped readable C (must reproduce the ledger
  standing, else the record is a baseline exclusion,
  the IE/IF recipe-sensitivity precedent); variant via
  `fw_opt_driver_rs.py` on the `.rs`; the IR gate
  (§4); staging of keeps. No file is ever swapped into
  the C tree: the baseline reads the C path, the
  variant reads the `.rs` path, so a running IJ4/IJ5
  tranche cannot be disturbed by this one.

**Placement.** Ported sources live at
`decomp/src/rust/<symbol>.rs`, one crate root per
record. A keep replaces the record's C source of
record (the `.c` is removed; the ledger payload
points at the `.rs`). Pilot records are all outside
the segment build's placed set (modules.json), so the
`.rs` files are inert to `build_segment.py`;
segment-placed records are out of pilot scope — they
would need build_segment to consume Rust, a named
limit (§5), not a silent gap. A `make rust` hook in
`decomp/Makefile` compiles every `src/rust/*.rs` to a
scratch object as a set-wide build check.

**Gate (per task brief).** Keep iff the variant holds
the baseline exactly: comparable count equal, failures
0, blocks covered at least baseline, verdict tier at
least baseline. Anything less discards the port; the
C stays. Size (Rust .text vs C .text) is recorded per
keep, never gated.

## §2A Naming (maintainer's rule, 2026-12-28)

Proper naming throughout the port, under the same
evidence discipline as the IJ rewrites:

- **Entry symbols.** A port's entry is either
  `fn_<addr8>` — no descriptive name the evidence
  supports; the record is counted **unnamed** in §5 —
  or `<descriptive_snake>__<addr8>`: a descriptive part
  resting only on what the C source's behaviour and
  call context show (a loop over a fixed table, a
  search by key byte, a buffer built and handed to a
  send callee), never on guessed domain semantics, and
  the address suffix retained so the record is
  derivable from the symbol alone. The file is
  `decomp/src/rust/<entry symbol>.rs`.
- **How the chain sees the name.** The chain derives
  a candidate's entry symbol from C source text
  (`gi_formed.adjudicate_sized`: the `fn_`/`func_`
  pattern, then IJ5's descriptive fallback ending
  `_<addr8>`); neither pattern can see a Rust entry,
  so for `.rs` candidates `fw_opt_driver_rs.py`
  substitutes the entry symbol it was invoked with
  (`RS_ENTRY_SYMBOL`, set from argv) inside
  `rs_compile_candidate`. `ir_run.py` passes the
  baseline leg the C tree's symbol and the variant leg
  the record's `rs_symbol` (selection field; default
  the C symbol). Verification is in §3: a
  descriptive-named port holds its standing exactly
  through this path, and invoking the driver with a
  symbol the source does not export is refused by
  `_link_extract` (empty entry section) — no verdict.
- **Parameters and locals** carry role names wherever
  the data flow supports one (the null-checked word
  that is decremented is `counter_ptr`; the argument
  stored as a message byte is `field_byte`; a trailing
  argument forwarded to every callee is `ctx`). Where
  no role is supportable the parameter keeps its
  neutral `aN` name (or `_aN` when unused) — an honest
  blank, not an invented role. `ext_<addr8>` FFI
  declarations keep the chain's binding names (they
  are link ABI, not source naming) with unnamed
  parameters.
- The parallel C-side naming standard (Task IS) had
  not landed when this ran (checked 2026-12-28: no
  RESULTS-IS or naming-standard document in tree;
  IJ5's chain-side descriptive fallback is the closest
  landed form). If IS's standard lands, it is adopted
  and the adoption recorded here.

## §3 ABI verification (before any pilot porting)

One function end to end first: 0x081ecfe8 (42 B span,
one ext call, one volatile read-modify-write), ported
to `src/rust/fn_081ecfe8.rs` and run through the
pipeline before the pilot set was touched.

- **Baseline** (C driver, shipped IJ2 rewrite):
  C-semantic, 29 comparable, 0 failures, 11/11 blocks,
  C .text 40 B — the ledger standing reproduced.
- **Rust variant** (rs driver): C-semantic, 29
  comparable, 0 failures, 11/11 blocks, Rust .text
  60 B. Exact hold. The ABI claim of §1 is verified on
  the real chain: the harness's (r0..r3) call contract,
  the ext_ callee binding and the volatile access all
  behave identically for the Rust object.
- **Sabotage A — wrong ABI.** The same port with the
  first parameter widened to u64 (AAPCS shifts a1→r2,
  a2→r3, a3→stack): the differential returns **FAIL,
  27 failures, first detail "case all-zero: r0
  differs"**, 3/11 blocks. A mis-ABI'd candidate fails
  loudly, in the open, as a verdict — never as a pass.
- **Sabotage B — wrong symbol.** The same port without
  `#[no_mangle]` (mangled entry symbol, so no
  `.text.fn_081ecfe8` section exists): the VMA link
  refuses the candidate — `RuntimeError: section
  .text.fn_081ecfe8 empty after VMA link`, driver exit
  nonzero, no verdict emitted.

Supporting object-level probes (scratch, before the
design was fixed): rustc emits one `.text.<symbol>`
section per `#[no_mangle]` entry; the undefined-symbol
surface of a representative port is exactly its ext_
callees; f32 arithmetic under thumbv7em-none-eabi
compiles to inline VFP (`vmov`/`vmul.f32`/`vadd.f32`)
with no `__aeabi` reference; f64 arithmetic references
`__aeabi_dadd` and u64 division `__aeabi_uldivmod` —
both refusal classes of §1, confirmed present in the
probe objects so the refusals are known to be armed.

**Addendum — descriptive-symbol verification (§2A).**
The function above is now named
`checked_decrement_word__081ecfe8` under the naming
rule; the renamed source re-ran to the identical
figures (29/0, 11/11, 40→60 B, table ir-table-b1c).
The §2A mapping — `ir_run` passes the record's
`rs_symbol`, `fw_opt_driver_rs.py` substitutes it for
the chain-derived default inside `rs_compile_candidate`
— is verified both ways on the real chain:

- **Positive.** All eight descriptive-named ports
  (§5) adjudicated to exact holds through the rs
  driver under their descriptive symbols (e.g.
  `find_entry_by_key__0823abf4`: baseline 103/0, 9/9,
  56 B → variant 103/0, 9/9, 62 B, table
  ir-table-abf4; the nm audit confirms each object's
  only defined text symbol is its `rs_symbol`).
- **Negative.** Invoking the rs driver for
  0x08266534 with the symbol `fn_08266534` against a
  source exporting `dispatch_flagged_slots__08266534`
  (the name it carried at the time) is refused by the
  VMA link — `RuntimeError: section .text.fn_08266534
  empty after VMA link`, no verdict emitted. A name
  the source does not export cannot be adjudicated,
  silently or otherwise.

## §4 Pilot results

30 records drawn from the IJ/IJ2/IJ3 keeps (§2
selection: span ≥ 40 B, stratified S/M/L, seed
20261228), all gcc13@-Os, all C-semantic standings.
**Outcome: 30 keeps, 0 discards, 0 refusals, 0
baseline exclusions.** Every keep is an exact hold:
comparable count equal to the live-re-measured
baseline, 0 failures, blocks covered equal. Raw
tables: `ir-table-b1c/b1d/abf4` (batch 1, renamed
sources), `ir-table-b2a/b2b` (batch 2),
`ir-table-b3a/b3b/b3c/b3d` (batch 3) in this
directory; the payload is `adjudication-ir.json`
(30 PROMOTE restatements). Size is information only:
totals C .text 6,550 B → Rust .text 7,120 B (+570 B,
+8.7% over the 30 records; 24 grew, 5 shrank, 1
unchanged).

| record | entry symbol | cmp/0 | blocks | C→Rust .text |
|---|---|---|---|---|
| 0x081dbf6c | fn_081dbf6c | 113 | 5/5 | 136→142 (+6) |
| 0x081e05d8 | fn_081e05d8 | 105 | 20/20 | 316→370 (+54) |
| 0x081eaea8 | init_entry_table__081eaea8 | 103 | 4/4 | 80→104 (+24) |
| 0x081ecfe8 | checked_decrement_word__081ecfe8 | 29 | 11/11 | 40→60 (+20) |
| 0x081f3aa4 | fn_081f3aa4 | 35 | 13/13 | 388→384 (−4) |
| 0x08201074 | fn_08201074 | 103 | 6/6 | 192→196 (+4) |
| 0x08209fbc | fn_08209fbc | 114 | 15/15 | 316→312 (−4) |
| 0x0820c358 | build_and_send_message__0820c358 | 103 | 4/4 | 144→166 (+22) |
| 0x0823abf4 | find_entry_by_key__0823abf4 | 103 | 9/9 | 56→62 (+6) |
| 0x0823ba54 | fn_0823ba54 | 36 | 3/3 | 148→152 (+4) |
| 0x082476bc | gather_copy_records__082476bc | 30 | 6/6 | 92→110 (+18) |
| 0x0825c210 | build_and_send_two_messages__0825c210 | 103 | 6/6 | 344→362 (+18) |
| 0x08265674 | fn_08265674 | 113 | 3/3 | 112→98 (−14) |
| 0x08266534 | fn_08266534 | 134 | 12/12 | 140→180 (+40) |
| 0x08266a08 | fn_08266a08 | 113 | 6/6 | 120→124 (+4) |
| 0x0826c8e8 | fn_0826c8e8 | 104 | 6/6 | 180→190 (+10) |
| 0x0827d4c0 | fn_0827d4c0 | 94 | 17/17 | 500→592 (+92) |
| 0x0828f67c | fn_0828f67c | 88 | 8/8 | 180→180 (0) |
| 0x08294a64 | fn_08294a64 | 82 | 8/8 | 224→272 (+48) |
| 0x08299468 | fn_08299468 | 35 | 9/9 | 466→468 (+2) |
| 0x082a0d20 | fn_082a0d20 | 40 | 9/9 | 192→204 (+12) |
| 0x082cd3b8 | fn_082cd3b8 | 134 | 26/26 | 400→438 (+38) |
| 0x082d4e24 | lookup_code__082d4e24 | 36 | 8/8 | 50→56 (+6) |
| 0x082de898 | fn_082de898 | 28 | 1/1 | 420→424 (+4) |
| 0x082e5cb0 | fn_082e5cb0 | 79 | 3/3 | 344→354 (+10) |
| 0x082eb60e | fn_082eb60e | 35 | 3/3 | 58→80 (+22) |
| 0x082ec2de | fn_082ec2de | 36 | 5/5 | 136→196 (+60) |
| 0x08339684 | read_field_by_index__08339684 | 45 | 33/33 | 284→370 (+86) |
| 0x08355554 | fn_08355554 | 35 | 1/1 | 192→188 (−4) |
| 0x0835833c | fn_0835833c | 38 | 10/10 | 300→286 (−14) |

## §5 Portability map, naming, throughput

**Constructs — what the 30 ports needed:**

- *Mechanical (direct transcription):* integer and
  pointer arithmetic, volatile byte/halfword/word
  accesses, fixed-address state blocks, the
  `_frame[2048]` pattern (a `MaybeUninit<[u32; 512]>`
  stack area, first 1024 B zeroed with the C's
  volatile loop — the chain relativises frame
  addresses, including for the two records whose C
  frame is `static`), small stack buffers, log/send
  call sequences, switch/match lookups. 30 of 30
  records ported with no construct resisting
  outright.
- *Hand work (named substitutions, each commented in
  its source):* unaligned-capable accesses →
  `read_unaligned`/`write_unaligned` (081f3aa4,
  082476bc, 08266534, 0826c8e8); ARM byte-count
  register-shift semantics → explicit `lsl32` /
  `lsr32` / `asr32` helpers (082eb60e, 082ec2de —
  Rust's release-mode shifts mask the count to 5
  bits, the target's do not); the signed modulo in
  082476bc → `checked_rem(...).unwrap_or(0)` (total,
  no panic path; divisor is 0x18 on every reachable
  path); `__builtin_clz` → `leading_zeros` with the
  C's zero guard (082e5cb0); a signed-byte read →
  `i8` (0835833c); the C's `always_inline` helpers
  kept as `#[inline(always)]` helpers (0827d4c0,
  08299468, 08339684) under the orphan-section
  tripwire.
- *Refused:* none of the 30. The refusal classes of
  §1 (FP libcalls, f64/u64-division libcalls,
  undefined symbols beyond the `ext_` surface) are
  armed and probe-verified (§3) but untriggered —
  the pilot population is integer code; no pilot
  record uses floating point, so the FP_HARD build
  class is designed and probe-verified but not yet
  exercised by a kept port. That is the pilot's
  named open edge, not a silent gap.

**Naming (§2A).** Descriptive entry names: **8 of
30** — init_entry_table (081eaea8),
checked_decrement_word (081ecfe8),
build_and_send_message (0820c358),
find_entry_by_key (0823abf4), gather_copy_records
(082476bc), build_and_send_two_messages (0825c210),
lookup_code (082d4e24), read_field_by_index
(08339684). **Unnamed: 22 of 30** — their sources
show structure (state machines, object assembly,
flag-driven call scripts) but no domain role legible
enough to name without inventing semantics. Two
names initially assigned from a faulty intermediate
reading of the sources (08266534, 0826c8e8) were
**withdrawn** when the ports were re-derived from
the C (below); both records stand unnamed.
Parameters/locals carry data-flow role names where
supportable across all 30 (e.g. `counter_ptr`,
`field_byte`, `ctx`, `state_ptr`, `hdr_base`,
`field_index`); unsupportable roles keep neutral
names, recorded here as the honest blank.

**Throughput.** Adjudication (baseline + variant,
from the table wall times): ≈ 1,780 s of chain time
for the 30 records across the final runs, ≈ 60
s/record on this box under tranche contention.
End-to-end (selection, porting, proving, staging,
including the naming rework and the incident repairs
below): 30 records in roughly 2.5 h of active work,
≈ 12 records/hour; the clean batch-3 stretch (ports
written ahead, group runs only) adjudicated 14
records in ≈ 10 min of chain time. Porting effort is
dominated by transcription care on the large records
(0827d4c0, 082de898, 082cd3b8), not by the pipeline.

**Incidents (recorded, not smoothed over).**

1. Four batch-2 ports (08265674, 08266534, 08266a08,
   0826c8e8) were first transcribed from a faulty
   intermediate summary of the C sources instead of
   the sources themselves. The gate caught the
   class: 08266534's first adjudication FAILed
   (131 comparable, 1 failure, 3/12 blocks) against
   a clean baseline. All four were re-read against
   the true C and re-ported; all four then kept on
   exact holds (the figures in §4). The two
   descriptive names that rested on the faulty
   reading were withdrawn (above).
2. Two background-completion notices in this
   session quoted result figures that exist in no
   table on disk (a phantom baseline-exclusion for
   0825c210; a phantom batch-2b completion). No
   action was taken on either that survived contact
   with the disk: every figure in §4 was re-derived
   from the table JSONs, and every batch outcome in
   this report was read back from its table file.
3. The first checkpoint commit (13678764) staged
   only the batch-1 C deletions — its staging raced
   the batch run's completion — and the batch-1c
   re-run later aborted at 0823abf4 because this
   task removed temporarily-restored C sources
   mid-run. Both were repaired in the open
   (cb538f99; the solo re-proof in ir-table-abf4)
   and every affected record's figures were
   re-established by an independent run before the
   payload was written.

## §gates — Ship-It

- (a) **Promotion headers vs raw chain output:**
  every payload row's figures were generated from
  the table JSONs by script (no hand transcription);
  spot-checked against the tables for 8 of 30 rows
  (≥ 10%) plus every named-symbol row.
- (b) **Counts re-derived from raw files:** keeps
  counted from the nine tables of record: 5 + 2 + 1
  + 4 + 4 + 4 + 4 + 4 + 2 = 30 keeps; payload rows
  30; `src/rust/*.rs` files 30; staged C deletions
  30 (8 at checkpoint 1, 22 at the final staging).
- (c) **Staged sources build as a set:** `make rust`
  compiles all 30 ports clean (rustc, recorded
  configuration); the per-object nm audit confirms
  each object's only defined text symbol is its
  entry symbol and its undefined surface is exactly
  its `ext_` callees.
- (d) **Name scrub:** the maintainer's personal name
  appears in none of the task's files (grep over
  RESULTS-IR, the payload, the drivers, and all 30
  sources: 0 matches).
- (e) **Segment confinement:** `build_segment.py
  --model 865 --baseline custom` with all keeps
  staged: **PASS** (`"confinement_pass": true`); the
  pilot records are outside the segment's placed
  set, so the built segment is unchanged by design
  (§2 scope limit). No .CUSTOM package was built —
  the flag-before-package rule stands for any build
  that would include these ports.
