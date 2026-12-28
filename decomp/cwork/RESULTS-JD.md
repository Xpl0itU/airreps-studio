# RESULTS-JD — shared-helpers programme: census, design, mechanism proof, first migration batch

The maintainer directed (2026-12-28) that common functions duplicated
across files be abstracted into shared files declaring multiple
importable functions, for both C and Rust, existing and future code.
JD delivers the census, the two shared homes, the mechanism proofs,
a first gated batch of 31 migrations, and the standing-rule draft for
future tranches. Ledger untouched; payload is
`decomp/cwork/adjudication-jd.json` (31 keeps).

## 1. Census (data: decomp/cwork/jd/census.json)

**C — the sh_\* family dwarfs everything else.** Of 6,108
`static inline` definitions in the shipped C tree, the ARM shift
helpers account for ~5,050: sh_lsl in 1,224 files, sh_lsr 1,228,
sh_asr 1,228, sh_ror 1,227, sh_rrx 1,147 (definition-line counts;
two declaration spellings exist, with and without the
`__attribute__((always_inline))`). Normalised-body clustering over
the brace-extracted copies gives **exactly one body variant per
helper** (sh_lsl 1,144 files extracted, sh_lsr 1,143, sh_asr 1,143,
sh_ror 1,142, sh_rrx 1,131 — the extractor's spelling is the
attributed one). The block (the `_shc` carry cell + five helpers)
is 1,395 normalised chars, ~26 source lines, per file. Clean
migration candidates (canonical block, record in C, not in any
active tranche's set, not recipe-sensitivity-excluded): **1,037**;
of those, 685 both use a sh_ helper in the body and span 40–500 B.
Second C family: the soft-float helpers (`_f32`/`_u32f` group,
~19 files) — not in batch 1. Entry functions themselves also
duplicate (the same stock body at two census addresses); those stay
two records by design — sharing is a source-organisation change,
never a census change.

**Rust — the volatile accessor family.** Exact-duplicate private
helpers cluster on the raw-address accessors: read_word 16 copies,
read_byte 15, read_halfword 11 + 4 (two body variants: u16 return
vs u32 "wide"), write_frame_word 8, write_word 8, write_halfword 8,
write_byte 7, write_frame_byte 4, write_frame_halfword 3, plus the
vread/vwrite spellings in 4 files (the IX demonstration set, IV3
territory, excluded). Per-name variant counts are in census.json;
the minority variants are real (pointer-typed and non-volatile
forms exist under the same names in a few files) and were NOT
merged — the shared module carries the dominant form plus the
wide form under a distinct name, and a port migrates only where
its copy's normalised body hash matches a shared export.
Files with ≥2 shared-matching helpers: 23; clean after excluding
active tranches (IJ6/IU/IT2/IV2/IV3/IR6 sets, git-dirty files,
the IX demo set): 21.

## 2. Design — and the build-model constraint

Segment-placed C records are compiled per-record and placed at
their own stock addresses under confinement. A separately
compiled shared `.c` would have nowhere to live in the segment.
So the C sharing shape is a **header of static inline functions**:
`decomp/src/include/sh_helpers.h` holds the `_shc` cell + the
five helpers, extracted verbatim from a canonical copy; each
includer compiles its own copy into its own extent, exactly as
the private copies did, and the per-file `_shc` stays per-file
(static in every includer). Files include it by a path relative
to themselves (`../../include/sh_helpers.h` at the tree's common
depth; computed per file by the variant builder).

Rust ports are standalone crate roots, so the shared home is a
module file, not a crate: `decomp/src/rust/shared/mod.rs`
(subdirectory, so the Makefile's `src/rust/*.rs` glob does not
treat it as a port). It declares 12 `#[inline(always)] pub`
accessors (the 9 dominant forms + read/write_halfword_wide +
write_byte_wide). A port imports them with
`#[path = "shared/mod.rs"] mod shared;` + a `use` line (wide
forms under the port's old local name via `as`). Each helper is
one scoped raw operation — the v2 standard's sanctioned shape;
the unsafe that lived inside each private copy now lives inside
the shared helper, call sites unchanged. Admissibility is
empirical, not assumed: a helper that survives out of line emits
a defined symbol and the chain refuses the record (§3).

## 3. Mechanism proofs (before any migration)

- **Rust, object level:** the probe variant of 0x082d5f30
  compiled under the IR rustc config: the ONLY defined text
  symbol is the entry; undefined symbols are exactly its ext_
  callees. Unused shared helpers are eliminated (module carries
  `#![allow(dead_code)]`; warnings only, no symbols).
- **C, chain level:** probe record 0x081cc494 through
  fw_opt_driver with the variant swapped in at the shipped path:
  baseline C-semantic 36/0, 3/3, 74 B → variant identical
  (36/0, 3/3, 74 B, Δ 0). KEEP.
- **Rust, chain level:** probe 0x082d5f30 through
  fw_opt_driver_rs: baseline 35/0, 8/8, 142 B → variant
  identical (Δ 0). KEEP.
- One transient: the first C probe attempt died with
  "compilation terminated" (compiler killed under load ~16);
  the retry reproduced cleanly — the IR5 contention class, not
  a mechanism failure.

## 4. First batch (tables: decomp/cwork/jd/table-*.json)

Selection: smallest-first, C records 40–500 B that call a sh_
helper (22 attempted), Rust ports with ≥2 shared-matching
helpers (16 attempted). Gate (both): variant exact-holds vs the
record's own fresh baseline (tier ≥, comparable equal, 0
failures, coverage ≥); a baseline that does not reproduce its
standing excludes the record before the variant runs.

- **C: 15 keeps, 7 baseline-exclusions, 0 discards.** The
  exclusions are the known recipe-sensitivity class (6
  coverage-partial baselines: 0x081fb38c, 0x08219c40,
  0x0821a79c, 0x082375c4, 0x0828c26c, 0x082b2a1c; 1
  no-comparable: 0x08225e0c) — standings untouched, variants
  never run.
- **Rust: 16 keeps, 0 exclusions, 0 discards.**
- **Every keep's .text delta is 0 B** (total +0 B over 31
  records) — the expected signature of pure source
  reorganisation under always-inline sharing.
- **Lines removed from record files: 635** (per-record
  accounting in variants-accounting.json; ~26 lines per C
  record, 8–40 per Rust port), against two shared files
  totalling ~110 lines.

## 5. Remaining programme

- C sh_ family: 1,037 clean candidates − 15 migrated − 7
  baseline-excluded = **~1,015 records** (batch cost driver is
  chain time under contention, ~2–5 min/record; the exclusions
  join the recipe-sensitivity tranche's population, not JD's).
- Rust accessor family: 21 clean files − 16 migrated = 5 left
  in this family, plus the vread/vwrite spellings (4 IX-demo
  files, IV-series territory) and future ports, which the
  standing rule (§6) routes to the shared module at port time.
- C soft-float family (~19 files) is the next C family after
  sh_; the frame-accessor idioms in C are open-coded, not
  functions, and stay out of scope until a rewrite tranche
  names them.

## 6. Standing rule draft (for the parent to adopt into briefs)

> SHARED HELPERS (Task JD): before writing a helper, check the
> shared homes — C: `decomp/src/include/` (sh_helpers.h: the
> _shc cell + sh_lsl/sh_lsr/sh_asr/sh_rrx/sh_ror); Rust:
> `decomp/src/rust/shared/mod.rs` (the volatile accessors,
> incl. the _wide forms). If your code needs a helper that is
> already there, import it (C: relative-path include; Rust:
> #[path] mod + use, wide forms via `as`) — never paste a
> private copy. If a helper you need exists in ≥3 files (or
> you are creating the third copy), add it to the shared home
> instead, in the same tranche, and migrate the existing
> copies you touch. Shared C helpers are always
> `static inline` in a header (a shared .c has nowhere to
> live in the segment); shared Rust helpers are always
> `#[inline(always)]` (a surviving symbol is chain-refused).
> Every migration is gated per record on an exact hold, like
> any other restatement; a helper whose body differs from
> the shared form is a different helper — give it its own
> name, never force the merge.

## §gates

(a) **Figures vs raw tables:** the payload was generated from
the table-*.json files by script; every keep row's comparable /
failures / blocks / byte figures in adjudication-jd.json match
its table row (31/31 by construction + spot-verified against
run logs). (b) **Counts re-derived:** keeps 15 C + 16 Rust,
exclusions 7, discards 0, lines removed 635 and total size
delta +0 B recomputed from the tables + accounting file.
(c) **Compile:** `make rust` exit 0 — all 329 ports compile
with the keeps staged; confinement build PASS
(`"confinement_pass": true`, built segment sha
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
— unchanged, as a +0 B batch requires). (d) **Name scrub:** 0
matches over all JD artefacts and both shared files (pattern
read from the scrub file, never printed). (e) **Symbol
audits:** all 16 Rust keeps compiled standalone post-staging —
defined text symbols == the entry symbol only, 16/16 (8 first
pass, 8 after contention-abort retries; the aborts were
memory kills with empty error output, each passing on retry);
C keeps' symbol surface is enforced by the chain's link
extraction during gating itself. Ledger untouched.
