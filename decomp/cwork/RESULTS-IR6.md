# RESULTS-IR6 — Rust port batch 6 (first idiom-standard-v2-native batch)

Task IR6, 2026-12-28. All figures re-derived from the raw
tables in `decomp/cwork/ir6/` (see §gates). The ledger was
not touched; integration is the parent's step, from
`decomp/cwork/adjudication-ir6.json` (60 rows).

## 1. Outcome

- **60 attempts, 60 keeps, 0 discards.** Every keep is an
  exact hold: variant tier = baseline tier (C-semantic
  throughout), comparable equal, 0 failures, blocks
  covered equal.
- Attempts = IR5's deferred set (4) + a fresh stratified
  draw (56) from IJ–IJ4 readability keeps not already
  ported, span ≥ 40 B, seed 20270107.
- **1 baseline exclusion** (not an attempt): 0x08209d9c,
  §5. The 56th fresh attempt is the next draw record,
  0x082383c8.
- Size totals over the 60 keeps: C candidate .text
  **7,586 B** → Rust candidate .text **8,196 B**
  (**+610 B, +8.0%**). Information only; size is never
  the gate.
- FP_HARD: zero FP records exist in the draw (the pool
  scan over all 210 eligible records found fp_hard 0,
  confirming IR5's population result). The FP Rust build
  class remains unexercised.

## 2. The deferred head (4/4 keeps)

IR5's two pre-written ungated ports were gated as found
first (both correct: 0x081ec024 35/0, 8/8; 0x082e8c66
7/0, 4/4), then all four records were shipped as v2
ports and re-gated:

| record | comparable | blocks | C → Rust |
|---|---|---|---|
| 0x081ec024 list_find_node_by_probe | 35/0 | 8/8 | 42 → 64 B |
| 0x082e8c66 copy_strided_word_pairs | 7/0 | 4/4 | 38 → 52 B |
| 0x081d7228 set_register_field_from_arg | 35/0 | 3/3 | 44 → 46 B |
| 0x083445d8 ring_buffer_push_word | 36/0 | 6/6 | 46 → 46 B |

0x083445d8's first v2 run aborted on a transient
baseline-leg compile failure ("compilation terminated",
the IR5 contention precedent); the retry kept cleanly.
Tables: table-def-asfound.json, table-def-v2.json,
table-def-retry.json.

## 3. The fresh draw (56/56 keeps)

Pool: 210 eligible records (ij 24, ij2 57, ij3 61,
ij4 68; all gcc13@-Os; reconciliation 485 = 269 ported
+ 210 pool + 4 deferred + 2 chain-refusal symbol
candidates). Draw: 83 records stratified (S 70 / M 11 /
L 2), walked in order. 102 would-be pool records were
excluded up front as IT2's migration set; IV2/IV3's
refactor sets are disjoint by construction (already
ported records).

Per-chunk results (5-record gate chunks; C → Rust .text
deltas): b1a +8 net (5 keeps), b1b +100, b1c +60,
b2a +12, b2b +48, b2c −16, b3a −2 (1 keep) then
b3a-retry +56 (4 keeps), b3b +26 (4 keeps) then
b3b-retry −30, b3c +120, b4a +80, b4b +110, b4c +0.
Full per-record figures are in the chunk tables
(table-b1a … table-b4c, plus the two retry tables).

Notable records:

- **0x082155ec keeps** (+14): IR2's lone discard,
  re-ported fresh to v2; the earlier failure does not
  reproduce against the v2 form.
- **0x082d5760 was REFUSED as first written**: the
  const (offset, value) store table was materialised by
  LLVM through `__aeabi_memcpy4`, a refused symbol
  class. Rewritten as the C's own straight-line store
  sequence (24 volatile byte stores in the render's
  exact order) and re-gated: keep, −30 B. The lesson is
  recorded in the port's header: const-table iteration
  over owned arrays is a memcpy risk in this build;
  straight-line stores are the chain-honest shape for
  fixed store patterns.
- **0x082d49f8** (b3a): first run aborted on the same
  transient baseline compile failure class as
  0x083445d8; retry kept (+14).
- The b1 batch's original single 15-record gate run was
  lost when the host VM ran out of memory and rebooted
  (2026-12-28 ~13:25 UTC) before ir_run wrote its table;
  no verdicts survived, so the batch was re-gated from
  scratch in 5-record chunks with a checkpoint commit
  after each chunk. No figure from the lost run is used
  anywhere.

## 4. Quality accounting (v2 from the first line)

- Understanding: **full 19 / partial 41** of 60
  (port-meta-deferred.json, port-meta-b1…b4.json).
- Naming: the 19 fully-understood records carry
  descriptive entry names (`descriptive__<addr>`
  mechanics until IT's migration reaches them); the 41
  partial records keep `fn_<addr>` honestly.
- Unsafe: **805** counted unsafe units across the 60
  files (`unsafe {` blocks + `unsafe fn` boundary
  helpers, counted mechanically from the shipped
  sources; per-file counts in the port-meta files).
  All unsafe is scoped at the raw-access boundary per
  the v2 standard; no function-wide unsafe blocks; no
  refused idiom appears in any object (§gates (d)).
- ARM register-shift semantics (`1 << (a0 & 0xFF)`)
  are reproduced with an explicit ≥32 guard where the
  C relies on them (0x081cd39c, 0x08346874), per the
  IR2 precedent; a Rust shift would mask the count and
  diverge. Frame records use the v2 MaybeUninit +
  volatile-zero-loop pattern; unaligned accesses use
  read/write_unaligned per the IX WITH-CARE row;
  volatility is transcribed exactly per record,
  including deliberately mixed plain/volatile sources
  and dead volatile loads the C keeps.

## 5. Baseline exclusion: 0x08209d9c

`mode_set_state_byte` (draw index 54) was not ported.
Its shipped C declares its callee by the clean name
`build_and_send_record_3`; that name is defined in no
C file in the tree and appears in neither names.json,
the rename map, nor the name registry (`by_clean_name`
holds build_and_send_record → 0x08271cdc and
build_and_send_record_2 → 0x0827b290 only). Running
the baseline leg directly fails in
`ft_formed._link_extract` with "undefined symbol
build_and_send_record_3 is not an ext_<addr> binding,
a registered clean name, or the record's own func_
self-call". The live baseline therefore does not
reproduce under the current chain: baseline exclusion,
standing untouched, shipped C kept, no port written
(the variant leg would refuse the same symbol, and no
address for the callee is evidenced anywhere, so none
was guessed). Recorded in
`decomp/cwork/ir6/baseline-exclusions.json`. The record
becomes portable once the registry names the callee;
that is IT2/JM territory, flagged for the parent.

## 6. Rust-skills adoption (steer of 2026-12-28 13:45)

The adopted google/rust-skills repo was read as text
only. Precedence applied: local v2 standard + IX table
> rust-skills > general practice.

Applied / consistent with our stack: unsafe confined
to small typed boundary helpers with control flow in
safe code (already v2's core); byte reconstruction
(from_le_bytes / to_le_bytes) preferred over pointer
casts for buffer assembly; MaybeUninit discipline for
uninitialised buffers; no speculative
get_unchecked / unreachable_unchecked (also IX-refused
by policy).

Deliberately NOT applied, conflicts cited:
(1) Atomics instead of volatile for shared memory —
the ports model firmware fixed-address MMIO and
shared-state accesses whose chain-measured semantics
are the volatile accesses; Atomic types cannot be
formed on arbitrary integer addresses in this no-std
single-file build and would change the access shape.
(2) Vetted external crates — the port build is
single-file rustc, core-only, no dependencies by
construction; crates are not available to it.
(3) Per-site `// SAFETY:` formal proof comments from
unsafe-rust-review — not adopted mid-batch: the tree's
uniform convention is the file-header proof summary +
per-helper doc comments (v2 standard, all 269 prior
ports); switching inside one batch would split the
tree. Flagged for JM's reconciliation to settle
programme-wide.
(4) read_unaligned avoidance in favour of byte
reconstruction — applied for buffer transfers, but
read/write_unaligned kept where the original access is
itself a single unaligned typed access (IX WITH-CARE
row); byte-splitting would change the access pattern
on shared/device memory.

## 7. Cumulative Rust state

- Before IR6: 269 of 485 IJ–IJ4 keeps (55.5%).
- After IR6: **329 of 485 (67.8%)**; of the wider 635
  rewritten records, 329 (51.8%).
- `make rust` compiles all 329 ports clean.
- Ports are not segment-placed (no Rust build path into
  a package; JC2's tranche owns that gap). Nothing in
  this batch changes any package.

## §gates

- (a) Figures vs raw tables: every chunk's printed
  verdict lines were checked against its table JSON on
  disk before the chunk's checkpoint commit; the §1/§3
  totals were re-derived programmatically from the 16
  keep tables (60 unique keeps asserted; the only
  non-keep rows in any table are the two transient
  ABORTs and the one REFUSAL, each superseded by a keep
  in its retry table). An early background handoff for
  the deferred v2 gate carried figures that did not
  survive disk contact and was disregarded; the disk
  tables are the sole source.
- (b) Counts re-derived: payload builder asserts
  duplicate keeps are an error and re-checks every
  keep's exact-hold conditions; output
  `adjudication-ir6.json` = 60 rows.
- (c) Sources compile as a set: `make rust` (RUSTC=
  ~/.cargo/bin/rustc) — all 329 ports compile, exit 0.
- (d) Per-object symbol audit: all 60 new ports
  compiled standalone with the chain's exact rustc
  flags (thumbv7em-none-eabi, opt-level=s,
  target-cpu=cortex-m4); 172 undefined symbols total,
  every one an `ext_<addr8>` binding or the record's
  own entry symbol; **zero** refused-class symbols (no
  __aeabi_memcpy/memset/memclr, no panic_bounds_check,
  no unwrap_failed, no sort machinery).
- (e) Name scrub: the pattern in `~/workspace/.scrub-name`
  (read, never printed) matches 0 files across
  decomp/src/rust/, decomp/cwork/ir6/ and
  adjudication-ir6.json. Segment confinement with all
  keeps staged (C sources of record removed):
  `build_segment.py --model 865 --baseline custom` →
  `"confinement_pass": true`.
