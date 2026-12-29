# Rust idiom standard v2 — the S865 Rust tree

Status: adopted 2026-12-28 (Task IX). Applies to every
port in `decomp/src/rust/`, to the IV refactor series from
batch 3 on, and to every new IR port. Supersedes the
style that accumulated across IR–IR4 and IV batches 1–2
where the two conflict; existing ports are migrated by
the IV series under this standard, not by a flag day.

Every rule below that restricts or permits a construct is
backed by a probe on our own chain, not by documentation:
the compatibility table (`decomp/cwork/ix-idiom-table.json`,
method and raw evidence in `decomp/cwork/RESULTS-IX.md`)
records, per idiom, a verdict of COMPATIBLE,
COMPATIBLE-WITH-CARE or REFUSED, the evidence tier
(object-level symbol audit, or full adjudication through
`fw_opt_driver_rs.py`), and the deciding symbols where a
refusal occurred. A construct with no table row does not
enter new code until it has one.

## 0. The shape of our code

One `extern "C"` entry per record, over caller buffers
and fixed state blocks, `core`-only, no allocator, built
with the recorded configuration (rustc `--edition 2021`,
`thumbv7em-none-eabi` — `eabihf` for float records —
`opt-level` mapped from the record's C recipe,
`codegen-units=1`, `panic=abort`, `overflow-checks=off`,
`target-cpu=cortex-m4`). The adjudication chain extracts
the entry's `.text` section and refuses the candidate if
its undefined-symbol surface names anything that is not
an `ext_<addr>` callee binding, a registered clean name,
or the record's own self-call — and refuses it if the
entry's relocations call any other text symbol defined by
the same object (the orphan-section tripwire). Those two
rules, not taste, bound what idiomatic Rust can mean
here. Two consequences shape the whole standard:

- **Anything that lowers to a core helper call is
  refused** — `memcpy`/`memset` family, panic paths,
  sort machinery, `unwrap` failure paths. The refusal
  names the symbol; the table quotes it.
- **Helpers must not survive out of line.** Local helper
  functions are `#[inline(always)]`, the discipline the
  C tree's `always_inline` helpers already follow.

## 1. Replacement catalogue

C shape (as found in the Ghidra candidates and the
first-generation ports) → the v2 Rust-native form. Each
row cites its table verdict.

| C shape | v2 form | Verdict |
|---|---|---|
| `memcpy(dst, src, n)` over buffers | per-element copy loop, or byte reconstruction (§2) | copy_from_slice REFUSED (Tier A + B) |
| `memset(p, 0, n)` / zeroed buffer | explicit element loop (volatile where the C is volatile) | fill / write_bytes REFUSED (Tier A + B); `[0u8; N]` literal REFUSED when read (memclr4) |
| index loop over a proven-extent buffer | slice iterator (`iter`, `iter_mut`, `zip`, `fold`, `enumerate`) | COMPATIBLE (Tier B; Tier A via demo records) |
| index loop over an unproven extent | a small private stride-iterator type implementing `Iterator`, consumed with `find`/`find_map`/combinators | COMPATIBLE (Tier A: find_entry_by_key demo) |
| fixed-stride table walk with terminator | the same stride-iterator pattern; the terminator entry is yielded once so a search for the terminator value matches, as the C does | COMPATIBLE (Tier A) |
| flag-word tests `w & MASK` | named mask/bit constants (mechanical names: `BITS_8_9`, `BIT_1`); `match` on a value only where the C's structure is a genuine dispatch | COMPATIBLE-WITH-CARE (naming rule §4) |
| error-code early returns | `Option`-returning helpers + `?` / let-else at the boundary; the entry keeps the C's numeric codes | COMPATIBLE (Tier B; Tier A via checked_decrement_word demo) |
| `x == 0 ? a : b` value selection feeding duplicated write arms | select the values first, one write sequence | COMPATIBLE (Tier A: fn_081f3aa4 demo) |
| offset arithmetic `*(T*)(base + off)` over a proven-layout block | `#[repr(C)]` struct with named fields, `addr_of_mut!` field pointers for volatile access (§3) | COMPATIBLE (Tier A: init_entry_table, fn_082e5cb0 demos) |
| offset arithmetic over a sparse/unproven layout | scoped volatile helpers + named offset constants | COMPATIBLE (Tier A: fn_082e5cb0, fn_0827d4c0 demos) |
| unaligned word load/store | byte-array reconstruction: `u32::from_le_bytes` of individually read bytes, `to_le_bytes` stores | COMPATIBLE (Tier B; Tier A via gather_copy_records demo) |
| unaligned access where the original is a genuine unaligned access on a non-buffer object | keep `read_unaligned` / `write_unaligned` | COMPATIBLE (standing practice; fn_081f3aa4 demo) |
| manual nibble/bit tricks with intrinsics available | `leading_zeros`, `rotate_left/right`, `checked_rem` and friends | COMPATIBLE (Tier B: rotate, le_bytes; standing: leading_zeros) |
| dynamic slice indexing `s[i]` with runtime `i` | restructure to iterators, or index a fixed array with a masked/proven index | indexing REFUSED (panic_bounds_check); masked array index COMPATIBLE (Tier B) |
| `sort` / core search over slices | hand-rolled loop, or `binary_search` only where a demo-class record proves it in context | sort_unstable REFUSED (Tier B); binary_search COMPATIBLE at object level, no demo — use with care |
| `unwrap()` / `expect()` on Option/Result | `?`, let-else, `unwrap_or`, combinators | unwrap REFUSED (Tier B: unwrap_failed); combinators COMPATIBLE (Tier B) |
| `get_unchecked` | **forbidden by policy** (§5) | REFUSED-BY-POLICY (mechanically clean — Tier B) |
| one function-wide `unsafe { }` block | scoped helpers + per-operation blocks; control flow in safe code | the v2 unsafe policy (§5) |
| `MaybeUninit` frame, pointer-walk zeroing | `MaybeUninit` frame kept (zero-init arrays are refused); zeroing as a range loop in one scoped block | COMPATIBLE (Tier A: demos) |
| `MaybeUninit::write` + `assume_init_read` for single cells | permitted where a cell is written once and read back | COMPATIBLE (Tier B) |

Measured deviations from this catalogue (Task ME,
RESULTS-ME §2.3 and §2.4; annotations only: every verdict
above stands, and each catalogue form remains the default
absent per-record measurement):

- **Stride-iterator rows** (index loop over an unproven
  extent; fixed-stride table walk with terminator): on
  the rows' own Tier A demo record, find_entry_by_key
  (0x0823abf4), the iterator form measured 13 executed
  instructions per walk step against the C's 7 (ratio
  1.8571). A cursor-carrying iterator variant reached
  only 1.5716; a plain walking-cursor loop in the C's
  own shape measured 0.8574 over the 95 case keys common
  to the C leg, the standing port and the fix (RS
  3,264,296 → 1,507,125, −53.8%; .text 98 → 62 B) and
  was kept. On long terminator walks the iterator
  abstraction itself is the cost.
- **MaybeUninit-frame zeroing row**: on
  process_table_entry (0x082075e8) the kept fix builds
  the 8-byte buffer only on the branch that uses it, in
  the C's own store shape (one volatile word store and
  two volatile halfword stores over the MaybeUninit
  frame; every byte written before the address is used),
  instead of an unconditional 8-step volatile element
  loop: RS 6,341 → 3,871 (−38.9%), ratio 1.9997 →
  1.2208, .text 140 → 132 B, gate held exactly. The
  chain accepts the wide-store form (no refused symbols,
  volatile semantics kept).

## 2. Copies, fills and buffers

The chain has no `memcpy`/`memset` to give us: both lower
to `__aeabi_*` libcalls or core helper symbols that the
chain refuses, at Tier A (on a real record) and Tier B
(object audit). The v2 forms are:

- **Byte reconstruction** for word/halfword transfers
  between caller memory: read the individual bytes, build
  with `from_le_bytes`, store with `to_le_bytes`. This is
  also the honest form when the read window crosses a
  record boundary, where no slice exists.
- **Element loops** for copies and zeroing over a local
  array or a proven extent: `for (i, b) in
  src.iter().enumerate()` style, or a range loop for
  volatile zeroing.
- A zero-initialised array literal (`[0u8; 24]`) is **not**
  a safe shortcut: when the contents are actually read,
  LLVM lowers the initialisation to `__aeabi_memclr4`
  (Tier B probe). Build the buffer with an explicit loop,
  or keep the `MaybeUninit` + write-every-element pattern.

## 3. Struct modelling

- Where a state block's layout is **proven** — every
  accessed offset is written or read by the function
  itself or by cited evidence, and the offsets form the
  block's actual layout — the block becomes a named
  `#[repr(C)]` struct with named fields. Padding is
  explicit (`_pad_N: [u8; k]`). Field names come from
  evidence; where a field's role is unestablished the
  name is mechanical (`word_at_16`), never an invented
  semantic.
- Volatile field access goes through
  `core::ptr::addr_of_mut!((*p).field)` — never through a
  formed `&mut` to device/state memory.
- Where the layout is **sparse or unproven**, offsets
  survive, but as named constants (`SELF_WORD_52`) read
  through the scoped volatile helpers — not as bare
  literals scattered through the body.
- Extents that are **unprovable** (terminator-driven
  tables, caller-sized buffers) are never modelled as
  slices. They are walked by a stride-iterator type or by
  the scoped helpers. A slice is formed only over an
  extent the function itself proves (a fixed table, a
  just-checked count).

## 4. Naming

- IS/IT clean names are unaffected: entry symbols and
  file names follow the name registry; v2 changes bodies,
  not identities.
- Locals are named from data flow (the IJ bar): flow
  names (`cursor`, `remaining`, `payload`), never register
  names, never `a0`–`a3` for parameters whose role the
  body establishes.
- Constants are named only where the name is factual:
  documented constants from our own docs, mechanical
  descriptions (`BITS_8_9` for `0x300`), or the value's
  structural role (`ENTRY_STRIDE`). No invented semantics.

## 5. Unsafe policy under v2

The verified track's guarantee is behavioural equivalence
proven by adjudication; unsafe discipline is how that
proof stays meaningful as the code becomes more idiomatic.

1. **No function-wide unsafe blocks.** Unsafe appears as:
   scoped volatile helpers (`#[inline(always)]`, one raw
   operation each), one block per FFI call or call group,
   and one block for a compound raw operation (frame
   zeroing, slice formation over a proven extent).
2. **Control flow lives in safe code.** Branches, loops
   and early returns sit outside unsafe blocks; a reader
   can follow the function's logic without entering a
   single raw operation.
3. **`get_unchecked` is forbidden**, and so is every
   construct whose only justification is removing a check
   the safe form would keep. It compiles clean on our
   config (Tier B) — the refusal is a policy decision:
   this programme exists to remove crash classes from a
   no-MMU target, and an unchecked index reintroduces one
   for a saving that iterator forms already deliver.
4. **`unwrap`/`expect` are forbidden** (also chain-refused:
   they name `unwrap_failed`). Option/Result are consumed
   with `?`, let-else, `unwrap_or`, or combinators.
5. References are never formed to device, state-block or
   uninitialised memory. `addr_of_mut!` field pointers and
   raw-pointer helpers are the access path; a slice or
   array reference is formed only over memory the function
   itself owns and has initialised (the demo message
   buffer pattern), or over a fixed table whose extent is
   proven.
6. Every unsafe block that is not self-evident carries a
   comment stating the invariant that makes it sound —
   the provenance of the extent, the reload discipline, or
   the C behaviour it mirrors.

## 6. Worked example

`build_and_send_message__0820c358` before and after v2
appears in RESULTS-IX §5 with its adjudication figures;
the before source is the shipped port, the after source
is the demonstration variant that replaced it. The
changes, in order of importance: the `MaybeUninit` frame
byte pointer and its eleven open-coded volatile accesses
become a safe `[u8; 24]` after an explicit initialisation
loop (the two natural alternatives — a zeroed array
literal and slice `fill` — are both chain-refused, §2);
field stores become array indexing and `to_le_bytes`
stores; each FFI call is its own scoped unsafe; the
no-destination result is a named constant.

## 7. Adoption

- **IV3** (the remaining refactor shortfalls) works to
  this standard; its audit grades gain a v2 column.
- **IR6+** ports are written to v2 directly: the port
  brief cites this document, and a port that uses a
  construct with no table row must probe it first (the
  probe protocol is RESULTS-IX §3: Tier B object audit,
  then Tier A adjudication on the record itself).
- The demonstration set (RESULTS-IX §5) is the reference
  implementation: ten records spanning a state-block
  user, a buffer copier, a flag-word user, a lookup, a
  stride-table search, a message builder and three
  raw-port-era records, each restated and re-adjudicated
  against its own freshly measured standing.

## 8. Sources

Research for this standard (full notes in RESULTS-IX §2):

- The Rustonomicon, "Working with Unsafe" —
  https://nomicon.purewhite.io/en/working-with-unsafe.html
  — safety is non-local; the module boundary is the scope
  limit for unsafe reasoning.
- Rust API Guidelines —
  https://rust-lang.github.io/api-guidelines/print.html
  — naming (C-CASE, C-CONV, C-GETTER), newtypes
  (C-NEWTYPE), method style (C-METHOD), common traits.
- The Embedded Rust Book, interoperability —
  https://projects.localizethedocs.org/rust-embedded-book-l10n/en-us/master/interoperability/c-with-rust.html
  — `repr(C)` for shared structs; raw pointers at the C
  boundary because references carry aliasing guarantees C
  cannot honour.
- Microsoft Rust Patterns, ch. 12 "Unsafe Rust —
  Controlled Danger" —
  https://microsoft.github.io/RustTraining/rust-patterns-book/ch12-unsafe-rust-controlled-danger.html
  — document invariants, encapsulate behind safe APIs,
  minimise the block; the `MaybeUninit` stack-buffer
  pattern.
- Essential Rust, "Bounds checks: avoid them honestly" —
  https://grokkingwithgunny.io/books/essential-rust/performance/bounds-checks.html
  — indexing emits a `panic_bounds_check` branch;
  iterators carry the proof and elide it.
- Rust Brain, "Bounds-Check Elimination" —
  https://agricidaniel.github.io/rustacean/patterns/Bounds-Check-Elimination
  — iterate items not indexes; `chunks_exact` states the
  fixed-size guarantee.
- Hubris engineering notes on opt-level s/z inlining —
  http://errorism.dev/issues/rust-lang-rust-not-inlining-arrayslice-access-and-iteration-at-opt-levelz-causes-knock-on-effects-on-size
  — at `opt-level=s`, core accessors may not inline,
  which is why every verdict in our table is measured on
  our own configuration rather than assumed.
