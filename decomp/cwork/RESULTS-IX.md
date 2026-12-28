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
`decomp/cwork/ix-idiom-table.json` (23 rows) with the
prose form in the standard §1. Counts by verdict:
COMPATIBLE 14, COMPATIBLE-WITH-CARE 2, REFUSED 7 (of 23 rows; evidence tiers: 8 rows adjudicated, 15 object-level).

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

| record | v2 restatement | baseline (fresh) | variant | lines | unsafe blocks | unsafe lines | decision |
|---|---|---|---|---|---|---|---|
| 0x081eaea8 `init_entry_table` | state-block user: fixed table as `#[repr(C)]` entry struct + slice iterator | 103/0, 4/4, 104 B | 103/0, 4/4, 114 B (+10) | 38 → 58 | 2 → 3 | 9 → 10 | **keep** |
| 0x082476bc `gather_copy_records` | buffer copier: unaligned transfers → `from_le_bytes`/`to_le_bytes` byte reconstruction | 30/0, 6/6, 110 B | 30/0, 6/6, 158 B (+48) | 44 → 72 | 3 → 3 | 8 → 3 | **keep** |
| 0x0823abf4 `find_entry_by_key` | lookup: terminator-driven walk → private stride-`Iterator` + `find` | 103/0, 9/9, 62 B | 103/0, 9/9, 98 B (+36) | 36 → 68 | 3 → 3 | 3 → 5 | **keep** |
| 0x081e05d8 `fn_081e05d8` | flag-word user: scoped helpers, named gate-bit constants | 105/0, 20/20, 370 B | 105/0, 20/20, 364 B (-6) | 98 → 132 | 1 → 11 | 70 → 29 | **keep** |
| 0x0821480c `find_free_slot` | flag-byte table: three open-coded probes → one loop over the offset set | 131/0, 8/8, 64 B | 131/0, 8/8, 82 B (+18) | 41 → 42 | 1 → 2 | 16 → 4 | **keep** |
| 0x0820c358 `build_and_send_message` | message builder: `MaybeUninit` + volatile init loop → safe `[u8; 24]` body | 103/0, 4/4, 166 B | 103/0, 4/4, 182 B (+16) | 57 → 82 | 1 → 5 | 23 → 22 | **keep** |
| 0x081ecfe8 `checked_decrement_word` | micro: `Option` helper + let-else | 29/0, 11/11, 60 B | 29/0, 11/11, 62 B (+2) | 36 → 54 | 2 → 2 | 5 → 5 | **keep** |
| 0x082e5cb0 `fn_082e5cb0` | raw-port-era: `#[repr(C)]` struct for the allocated object + scoped helpers | 79/0, 3/3, 354 B | 79/0, 3/3, 354 B (+0) | 92 → 163 | 1 → 20 | 65 → 44 | **keep** |
| 0x0827d4c0 `fn_0827d4c0` | raw-port-era: scoped helpers, flow names, frame range loop | 94/0, 17/17, 592 B | 94/0, 17/17, 594 B (+2) | 159 → 205 | 2 → 19 | 121 → 65 | **keep** |
| 0x081f3aa4 `fn_081f3aa4` | raw-port-era: duplicated write arms → value selection + one write sequence | 35/0, 13/13, 384 B | 35/0, 13/13, 388 B (+4) | 124 → 161 | 1 → 15 | 92 → 27 | **keep** |

**10 of 10 keeps.** Aggregate size delta +130 B across the ten (information only; size is never the gate). Lines and unsafe counts rise in several rows because the v2 form spends lines on structure — named structs, helper definitions, doc comments — while the lines *inside* unsafe fall on every raw-era record (70 → 29, 65 → 44, 121 → 65, 92 → 27) and the function-wide unsafe block disappears everywhere: no demonstration source has a function-wide unsafe block left.

Two drafts were convicted on the way, and both convictions are part of the evidence:

- **0x0820c358, draft 1 — REFUSED.** The plain-write initialisation loop was rewritten by LLVM's loop-idiom recognition into a `__aeabi_memclr4` call and the chain refused the candidate on that symbol. The volatile loop (the C's own form) is the chain-honest initialisation; with it, draft 3 keeps. Draft 2 (written against a stale parameter reading — dest/ctx swapped) failed 0/103 and was discarded; the shipped port's own header text decided the correct reading.
- **0x081e05d8, draft 1 — DISCARD (FAIL 0/79).** The draft was written against the wrong function body (a neighbouring record's callee set); the gate convicted it on the first case (`case all-zero: r0 differs`, 0 blocks covered). The restatement transcribed from the shipped port keeps exactly (105/0, 20/20, −6 B).

No record stands as a v2 limit: every targeted construct adjudicated. The constructs that did NOT survive contact with the chain are the table's REFUSED rows (memcpy/memset family, dynamic slice indexing, `unwrap`, sort, zero-init literals, `get_unchecked` by policy) — those are the v2 limits, and they are stated in the standard as such.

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
(b) **Counts re-derived.** Demonstration figures re-derived from `ix/tables/table-demo.json` by the payload generator (every keep row's baseline/variant figures match the table exactly); probe counts re-derived from `ix/probe-audit.json` (17 probes, all compiled; the get_unchecked probe is mechanically clean and refused by policy; surfaces as tabled); table verdict counts re-derived from `ix-idiom-table.json` (COMPATIBLE 14 / COMPATIBLE-WITH-CARE 2 / REFUSED 7 = 23).
(c) **`make rust` clean for touched ports** and
per-object symbol audits (only the entry symbol defined;
undefined ⊆ the record's ext_ callees):
`make rust` over the whole tree (269 files): first invocation raced a concurrent tranche's file move (one unrelated file vanished mid-loop); the clean re-run exits 0 with no errors, including all ten staged ports. Per-object audits of the ten staged ports with the recorded config: defined text symbols are exactly the entry symbol on nine; `find_entry_by_key__0823abf4` additionally defines a dead `KeyTable::next` instantiation that the entry never relocates into (verified with readelf against cprobe's orphan rule — the chain's rule, which the record's adjudication already enforced). Undefined surfaces are exactly the records' ext_ callees on all ten.
(d) **Name scrub:** 0 matches for the maintainer's
personal name across the standard, this report, the
table and all demonstration sources.
(e) **Confinement:** `build_segment.py --model 865
--baseline custom` with the keeps staged:
`"confinement_pass": true` (run 2026-12-28 after staging; the Rust ports are not segment-placed, so the check confirms the restatements disturb nothing in the built segment).
