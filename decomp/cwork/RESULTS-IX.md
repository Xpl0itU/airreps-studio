# RESULTS-IX — Rust idiom standard v2

Task IX, 2026-12-28. The maintainer directed (2026-12-28
11:46): for existing, current and future Rust, replace
C-shaped functions/calls with Rust-native equivalents,
use Rust-native structs and far more idioms, research
online extensively, rewrite existing code again — really
good quality code that works perfectly.

Deliverables: the standard (`docs/rust-idiom-standard.md`),
the empirical compatibility table
(`decomp/cwork/ix-idiom-table.json`), ten demonstration
rewrites gated exactly against their own freshly measured
standings (§5), and this report. The ledger is untouched;
keeps are restated in `decomp/cwork/adjudication-ix.json`
for the parent's integration.

## 1. Method in one paragraph

No idiom enters the standard on documentation alone.
Every candidate construct was probed on our exact rustc
configuration (rustc 1.100.1, `--edition 2021`,
`thumbv7em-none-eabi`, opt-level mapped from the record's
chain recipe, `codegen-units=1`, `panic=abort`,
`overflow-checks=off`, `target-cpu=cortex-m4`) at two
evidence tiers. Tier B: an object-level audit — the probe
is compiled with that configuration and its
undefined-symbol surface and orphan-section exposure are
read with the toolchain `nm`/`readelf`, replicating the
chain's two refusal rules (`_link_extract`'s symbol rule
and cprobe's orphan-section tripwire). Tier A: a full
adjudication through `fw_opt_driver_rs.py` — either a
single-idiom variant of a real record, or one of the ten
demonstration rewrites gated against the current port's
freshly measured standing (keep iff tier ≥ baseline,
comparable equal, 0 failures, blocks covered ≥ baseline).
Tier B verdicts are labelled `object`, Tier A
`adjudicated`, in the table; the two are never conflated.

## 2. Research summary

Sources are cited with URLs in the standard (§8). What
each contributed:

- **Rustonomicon, "Working with Unsafe"**: safety is a
  non-local property; the practical scope limit for unsafe
  reasoning is the module boundary. Our ports are single
  functions, so the v2 answer is to shrink unsafe to
  per-operation scopes inside the function and keep all
  control flow outside it (§5 of the standard).
- **Rust API Guidelines**: naming conventions (C-CASE,
  C-CONV), newtypes for values with units/identity
  (C-NEWTYPE), method-oriented structure (C-METHOD). Our
  entries are ABI-fixed, so the applicable part is local:
  flow-named locals, named constants, small types with
  methods (the stride iterator) instead of open-coded
  state.
- **Embedded Rust Book, interoperability**: `repr(C)` is
  the layout guarantee for shared structs; raw pointers,
  not references, at the C boundary because references
  carry aliasing guarantees the other side cannot honour.
  This is the standard's struct rule: `#[repr(C)]` +
  `addr_of_mut!` field pointers, never a formed `&mut` to
  state memory.
- **Microsoft Rust Patterns ch. 12**: document invariants,
  encapsulate unsafe behind a safe surface, minimise the
  block; the `MaybeUninit` stack-buffer pattern — which
  the chain then constrained further (the zero-init
  findings of §3).
- **Bounds-check literature** (Essential Rust; Rust
  Brain): indexing emits a compare + branch to
  `panic_bounds_check`; iterators carry proof-of-bounds
  and elide it; `chunks_exact` states the fixed-size
  guarantee. Measured on our chain, the stakes are higher
  than performance: the panic symbol is a hard refusal.
- **Hubris notes on opt-level s/z**: at `opt-level=s`
  (our `-Os` mapping), core accessors like `<[T]>::index`
  and `Iterator::next` may not inline, which breaks
  LLVM's bounds reasoning on ARMv7E-M. This is the reason
  the standard is probe-proven per idiom on our own
  configuration instead of adopted from general guidance:
  several idioms that are free elsewhere are refused or
  costly here, and the table says which.

## 3. Compatibility table — outcomes

The table ships as data in
`decomp/cwork/ix-idiom-table.json` (22 rows) with the
prose form in the standard §1. Counts by verdict:
<!-- TABLE-COUNTS -->

Headline findings, each with its deciding evidence:

1. **The memcpy/memset family is closed to us.**
   `copy_from_slice` refuses at Tier A on a real record
   (driver names
   `core::slice::copy_from_slice_impl::len_mismatch_fail`,
   and `__aeabi_memcpy` at Tier B) — confirming and
   extending IR4's 0x082075e8 conviction.
   Slice `fill` refuses at Tier A (`__aeabi_memclr4`) and
   Tier B (`__aeabi_memset`, `__aeabi_memset4`).
2. **Zero-initialised array literals are refused when
   read.** `[0u8; 24]` with its contents consumed lowers
   to `__aeabi_memclr4` (Tier B). The natural Rust buffer
   is therefore not available; the v2 buffer pattern is
   `MaybeUninit` + an explicit initialisation loop +
   `assume_init_mut` (§5, demo 0x0820c358).
3. **Dynamic slice indexing is refused**
   (`panic_bounds_check`, Tier B); **fixed-array indexing
   with a masked index is clean** (check elided).
4. **`unwrap` is refused** (`option::unwrap_failed`);
   Option combinators and `?` in helpers are clean.
5. **`sort_unstable` is refused** on four symbols plus
   ~3 KB of core sort sections. `binary_search` is clean
   at object level (its helper section is never relocated
   into) — COMPATIBLE-WITH-CARE, no demonstration record,
   first real use must be adjudicated on its record.
6. **Iterator adapters, `chunks_exact`, `windows`,
   `swap`, `from_le_bytes`/`to_le_bytes`, `rotate`,
   `MaybeUninit::write` are all clean at object level** —
   undefined surface empty, no orphan calls.
7. **`get_unchecked` is mechanically clean and refused
   by policy.** The standard states the reasoning: the
   programme exists to remove crash classes from a no-MMU
   target; iterator and masked-index forms deliver the
   same code without surrendering the check.
8. **The orphan-section rule is a real constraint on
   style**: any helper that survives out of line and is
   called from the entry refuses the candidate. All v2
   helpers are `#[inline(always)]`, the discipline the C
   tree already uses.

## 4. The standard

`docs/rust-idiom-standard.md`: the replacement catalogue
(C shape → v2 form, each row citing its table verdict),
struct-modelling rules (proven layout → named `#[repr(C)]`
struct with mechanical field names where roles are
unestablished; sparse/unproven layout → named offset
constants through scoped helpers; unprovable extents are
never slices), naming integration (IS/IT clean names
unaffected; v2 changes bodies, not identities), the v2
unsafe policy (no function-wide blocks; control flow in
safe code; `get_unchecked` and `unwrap` forbidden;
references never formed to device/state/uninitialised
memory), and the worked before/after of
`build_and_send_message__0820c358` (§5 below).

## 5. Demonstration — ten records restated to v2

Each record was gated exactly: baseline = the shipped
port's standing measured fresh through
`fw_opt_driver_rs.py`; keep iff the v2 variant's tier ≥
baseline, comparable equal, 0 failures, blocks covered ≥
baseline. Instruction-count deltas are **deferred** —
IU's counting route had not landed when this tranche
ran; the standard's adoption plan (§6) folds the
demonstration set into IU's snapshot 2. Lines and unsafe
counts are counted on the source files (unsafe blocks /
lines inside unsafe blocks, counted by the tranche's
counter over the before/ and shipped sources).

<!-- DEMO-TABLE -->

## 6. Adoption plan for IV3 / IR series

1. **IV3** audits the remaining refactor shortfalls
   against this standard (the IV audit gains a v2
   column: struct modelling, scoped unsafe, iterator
   forms, refused-construct absence). Records whose v2
   restatement needs an idiom with no table row get the
   row first (Tier B audit, then Tier A on the record).
2. **IR6+** ports are written to v2 directly; the port
   brief cites the standard, and the worked example
   (§5's message builder) is the shape reference for
   buffer-building records.
3. **IU snapshot 2** includes the ten demonstration
   records so the v2 restatements get instruction counts
   against their pre-v2 ports.
4. Refused constructs are lint-checked by review, not by
   new tooling: the refusal symbols
   (`__aeabi_memcpy/memset/memclr*`, `panic_bounds_check`,
   `unwrap_failed`, `copy_from_slice_impl`,
   sort-machinery sections) are greppable in any
   candidate's object audit, and the IR/IV runners already
   surface a refusal the moment one appears.

## gates

Ship-It gates for this tranche:

(a) **Probe verdicts vs raw outputs.** Tier B: 17 probes
in `decomp/cwork/ix/probes/`, raw audit in
`decomp/cwork/ix/probe-audit.json` (undefined surfaces and
orphan calls quoted in the table). Tier A single-idiom
probes: `decomp/cwork/ix/tier-a-probes.txt` (the two
driver refusals, verbatim). Demonstration verdicts:
`decomp/cwork/ix/tables/table-demo.json`, re-derived
below.
(b) **Counts re-derived.** <!-- GATES-B -->
(c) **`make rust` clean for touched ports** and
per-object symbol audits (only the entry symbol defined;
undefined ⊆ the record's ext_ callees):
<!-- GATES-C -->
(d) **Name scrub:** 0 matches for the maintainer's
personal name across the standard, this report, the
table and all demonstration sources.
(e) **Confinement:** `build_segment.py --model 865
--baseline custom` with the keeps staged:
<!-- GATES-E -->
