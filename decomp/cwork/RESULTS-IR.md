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
