# RESULTS — Task IV (Rust quality refactor, batch 1)

Bringing the pre-bar Rust ports up to the maintainer's
2026-12-28 rules: human-written Rust (not a transliteration
of the decompiled C), proper variable/parameter/function
names, understanding-first (fully understood code is named
from that understanding and written in safe Rust;
`unsafe` survives only at the genuinely raw boundary,
minimal and why-commented). All figures re-derived from
the raw tables in `decomp/cwork/iv/tables/`; the payload
`decomp/cwork/adjudication-iv.json` is script-generated
from those tables.

## 1. Audit (deliverable: `decomp/cwork/iv/iv-audit.json`)

Population: the **164** ports landed by IR (30), IR2
(59), IR3 (60) and IR4 batch 1 (15) — IR4 batches 2–4
already meet the bar and are out of scope. Every port was
audited mechanically (indicators stated in the audit
script; the refactor decision per record was made by
reading the port and its C original):

- Transliteration verdicts: **24 idiomatic / 98 mixed /
  42 raw port**.
- **140 fall short** of the bar; 3 of those are Task IT's
  clean-name pilot set (0x081cf78c, 0x0835be7c,
  0x08364062) and are excluded here, leaving a refactor
  population of **139** (incl. this batch's 50).
- Shortfall indicators across the 164: 114 ports carry
  register-style entry parameters (`a0`–`a3` or unused
  `_aN`), 51 use the raw frame-model transliteration, 117
  keep an `fn_<addr>` entry. Unsafe: 206 blocks total,
  of which the audit classifies 7 as internal (helper /
  static-cell) and the rest as boundary blocks — the
  dominant early style is one file-wide boundary block
  with register-style names, not stray internal unsafe.
- Understanding grades (audit): 47 ports carry an
  evidence-named entry (graded full); the rest are
  partial (mechanics traced, purpose not established).

## 2. Refactor batch 1 — outcome

Selection: the 50 smallest-risk shortfalls — all 31
fully-understood records first (evidence-named entry or
an IS/IS2 name decision on file), then the 19 smallest
partial-understanding records. Per record the baseline
was the **current port's standing measured fresh** (all
50 reproduced C-semantic, 0 failures — no baseline
anomalies), and the refactored variant had to hold it
exactly (tier, comparable, 0 failures, blocks covered)
through `fw_opt_driver_rs.py`.

- **50 keeps, 0 discards, 0 refusals.**
- Per record the refactor: entry parameters and locals
  renamed from the traced data flow; structure made
  idiomatic where the semantics allow (match arms, early
  returns, extracted pure arithmetic); unsafe narrowed to
  scoped blocks around the actual raw operations (FFI
  calls, volatile/MMIO accesses, the chain's frame
  model), each carrying its why-comment. Two records
  (0x08243124, 0x082431ae) moved their plain slot-byte
  merge out of unsafe entirely into safe array code.
- **Entry renames: 14**, every one an existing IS/IS2
  name decision applied under the current `__<addr>`
  mechanics (IT owns the clean-name migration):
  copy_halfwords_to_indexed_slot__082dec90,
  get_buffer_write_two_byte_header__081f4618,
  indexed_byte_low_nibble_update__08243124,
  store_value_split_bytes__081cc090,
  poll_status_until_clear__081d1138,
  hw_field_table_select__0835ead4,
  get_record_init_fields__08364e20,
  ring_buffer_advance_count__0834460e,
  hw_timestamp_read_add__0835e978,
  init_buffer_descriptor__082ee9f8,
  get_buffer_write_two_byte_header__081f470c,
  state_byte_clamp_transition__08255fd8,
  state_byte_transition__082cacec,
  checked_end_pointer__082827a8.
- Unsafe accounting across the batch: block count
  55 → 66 — the count rises because single file-wide
  blocks were split into scoped blocks per raw
  operation; the surface inside unsafe fell, **800 →
  737 lines (−63)**, and no keep carries an internal
  unsafe beyond the one justified case
  (set_bit_in_register__081ccf70's `sh_lsl` carry cell,
  the C's own file-static, commented as such).
- Size (information only): baseline candidate .text
  4,914 B → variant 4,888 B (**−26 B** net across 50
  records; 48 of 50 byte-size-identical).
- Instruction-count deltas: **deferred** — IU's counting
  route has not landed as a reusable tool (no
  RESULTS-IU yet); sizes are recorded per keep in
  `decomp/cwork/iv/keep-stats.json`.

## 3. Remaining refactor population (batch 2)

**89 records**: the shortfalls not attempted here (139 −
50), all partial-understanding except the handful of
fully-understood records past the batch's risk ordering,
plus the standing note that 24 population records already
meet the bar and the 3 IT-pilot records are IT's to
finish. The audit table (`iv-audit.json`) carries the
per-record indicators for the whole 164, so batch 2
draws from it directly.

## §gates

(a) Payload proofs script-generated from the batch table
over raw chain output; an independent 6-row sample
re-derived against the table matched exactly (comparable
counts, byte figures, source paths).
(b) All counts re-derived from the artefact files
(audit JSON, selection, table) by script at write time.
(c) All 50 keeps compile under the recorded rustc
configuration (thumbv7em-none-eabi, opt-level=s,
panic=abort); per-object nm audit of all 50: the only
defined text symbol is the entry symbol, undefined
surface ⊆ the record's `ext_` callees — 0 violations.
The set-wide `make rust` also completed clean after the
batch landed ("rust: all ports compile", run with the
toolchain path passed explicitly — plain `make rust`
fails in this shell only because `rustc` is not on PATH,
a pre-existing environment fact, not a port defect).
(d) Name scrub: 0 matches for the maintainer's personal
name across all IV artefacts and touched sources.
(e) Confinement: `build_segment.py --model 865
--baseline custom` with keeps staged —
`"confinement_pass": true`, built sha256 unchanged
`3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
(the ports are not segment-placed, as in every IR
tranche). No .CUSTOM package built.

Incidents: one baseline (0x082eb4f2) waited ~14 minutes
behind a daemon stall shared with other tranches; it
completed on the same run and its verdict rests on the
completed driver output only. Nothing in this batch
rested on a killed or partial run.
