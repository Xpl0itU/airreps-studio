# RESULTS-IV4 — Rust idiom-standard-v2 adoption, batch 2

Task IV4: rewrite the next 50 of the 133 ports IV3 left failing
idiom standard v2 (123 body-failures + 10 naming-only), smallest
risk first, with the 4 rust-skills axis-2 ports taken early. Same
rules as IV3/IX: table-approved idioms only
(`decomp/cwork/ix-idiom-table.json`; REFUSED stays refused),
exact-hold gate per record via the fw-opt Rust adapter (baseline
re-measured fresh; keep iff tier ≥ baseline, comparable equal,
0 failures, coverage ≥ baseline), per-keep accounting. Rust
skills precedence: idiom standard v2 + the IX table over the
adopted google/rust-skills adaptations over general practice;
chain-REFUSED idioms stay refused. The ledger is untouched; the
payload is `decomp/cwork/adjudication-iv4.json` (keeps only).

## §1 Batch selection

From `decomp/cwork/iv3-audit.json` (the IV3 audit snapshot; the
133-port remainder = 123 `v2_body_fail` + 10 naming-only):

- the 4 axis-2 ports first (25 unjustified unsafe blocks between
  them, §3);
- then all 20 remaining full-understanding body failures,
  smallest first (88–516 B);
- then the 26 smallest partial-understanding body failures
  (40–58 B).

Selection frozen in `decomp/cwork/iv4/sel-batch.json`; standing
sources snapshotted to `decomp/cwork/iv4/before/`, rewrites in
`decomp/cwork/iv4/variants/`, raw gate table in
`decomp/cwork/iv4/iv4-table.json`, per-keep stats in
`decomp/cwork/iv4/keep-stats.json`.

The 10 naming-only records are NOT in this batch: the audit
records no clean-name decision for any of them
(`is_name_decision: null` for all 10 in `iv3-audit.json`), so
there is no approved name to apply through the gate, and the
123 body failures outrank them in IV3's risk order. They remain
for a later batch once names are decided. Selected body-fail
records that are also entry-unnamed keep their identities (the
IT clean-name programme owns renames); their bodies are what
this batch rewrites.

## §2 Outcome

**49 keeps / 1 discard / 0 refusals** of 50 gated.

The discard is 0x081fcf2c (`copy_adjust_table`): baseline
C-semantic, 80 comparable, 0 failures, blocks 12/12, 190 B;
variant C-semantic, **89 comparable**, 0 failures, blocks
12/12, 190 B (+0). The variant's evidence is strictly stronger
(more comparable cases, same verdict, no failures), but the
batch rule — IV3's, restated in this task's brief — requires
comparable counts to be EQUAL for an exact hold, so the record
is discarded and its standing port is unchanged. No second
attempt was made: comparability is a property of the chain's
block formation, not a code defect a rewrite can aim at, and
bending the equality rule for one record would void it for
the batch.

Aggregate size delta across the 49 keeps: **−16 B**
(information only; per-keep range −8…+8 B).

Instruction-count deltas: deferred, as in IV3 — RESULTS-IU.md
(the IU benchmark snapshot) had not landed when this batch ran,
so no instruction figures are stated rather than invented.

Run note: the gate ran through a host VM reboot mid-batch
(27 of 50 baselines were already checkpointed in the table and
were not re-measured; the remaining 23 baselines and all 50
variant legs ran after the reboot against the re-admitted
daemon). Every figure below comes from the raw table on disk.

## §3 The 4 axis-2 ports

Graded with the audit's own mechanical grader
(`decomp/cwork/iv3/audit_axis2.py`, JM's discipline: a block is
justified when it sits inside a documented helper, is an
FFI-call-only scoped block, or carries an adjacent comment).
The grader reproduces the audit's before-counts exactly.

| address | unjustified before | unjustified after | gate |
|---|---|---|---|
| 0x08209fbc | 21 (of 23 blocks) | 0 (of 20) | keep, +0 B |
| 0x08299468 | 2 (of 5) | 0 (of 5) | keep, +0 B |
| 0x08294a64 | 1 (of 1) | 0 (of 14) | keep, +0 B |
| 0x0835833c | 1 (of 1) | 0 (of 16) | keep, −4 B |
| **total** | **25** | **0** | 4/4 keep |

The fixes are folded into the v2 restatements themselves (per
JM's no-standalone-retrofit rule): hand-rolled volatile accesses
became documented scoped helpers, the two function-wide blocks
were split into per-operation scopes with control flow in safe
code, and the poll loop in 0x08299468 moved out of its unsafe
block, leaving only the single call inside. Across all 49
keeps, unjustified blocks go 25 → 0.

## §4 Per-keep accounting

Idiom classes applied, uniformly across the batch: scoped
volatile read/write helpers (documented, `#[inline(always)]`)
for every raw access; one scoped block per FFI call; frame
zeroing as a single scoped block; function-owned buffers via
`MaybeUninit` + `assume_init_mut` with plain accesses after
initialisation; scans and walks as iterator adapters
(`find_map`, `fold`, array iteration) where the C's loop is a
scan; named mechanical offset constants in place of literal
offset arithmetic; parameters renamed from the port headers'
traced mechanics (neutral names where no role is established).
No REFUSED idiom appears in any keep (gate §c).

Unsafe lines are the meaningful direction: one function-wide
block splitting into per-operation scopes raises the block
count while shrinking the line count, exactly as in IV3.

| measure (49 keeps) | before | after |
|---|---|---|
| unsafe blocks | 80 | 314 |
| unsafe lines | 1228 | 416 (−66%) |
| axis-2 unjustified blocks | 25 | 0 |
| aggregate text delta | — | −16 B |

| address | symbol | ΔB | blocks | lines |
|---|---|---|---|---|
| 0x081ccf70 | set_bit_in_register__081ccf70 | +0 | 2 -> 10 | 39 -> 24 |
| 0x081d1138 | poll_status_until_clear__081d1138 | -4 | 1 -> 5 | 22 -> 11 |
| 0x081d8d58 | log_dump_four_records__081d8d58 | +0 | 1 -> 6 | 14 -> 6 |
| 0x081d9e5c | map_arg_one_to_four_else_neg1__081d9e5c | +0 | 0 -> 0 | 0 -> 0 |
| 0x081ddc9c | fn_081ddc9c | +0 | 1 -> 3 | 9 -> 3 |
| 0x081e4fc8 | report_status_bits__081e4fc8 | +4 | 1 -> 17 | 36 -> 23 |
| 0x081e61a8 | fn_081e61a8 | +0 | 1 -> 4 | 13 -> 4 |
| 0x081eb1b8 | count_matching_records__081eb1b8 | +0 | 1 -> 5 | 23 -> 5 |
| 0x081ec070 | fn_081ec070 | +0 | 1 -> 6 | 28 -> 10 |
| 0x081fb3b6 | fn_081fb3b6 | +0 | 1 -> 3 | 11 -> 9 |
| 0x081fd3f4 | fn_081fd3f4 | +0 | 1 -> 4 | 16 -> 10 |
| 0x08202eb8 | fn_08202eb8 | +0 | 1 -> 5 | 21 -> 5 |
| 0x08202fd0 | fn_08202fd0 | +0 | 1 -> 4 | 14 -> 10 |
| 0x082045e0 | claim_byte_slot__082045e0 | +0 | 1 -> 7 | 15 -> 7 |
| 0x08209fbc | fn_08209fbc | +0 | 23 -> 20 | 28 -> 20 |
| 0x0821d744 | fn_0821d744 | +0 | 1 -> 6 | 16 -> 6 |
| 0x08220c20 | fn_08220c20 | +0 | 1 -> 3 | 10 -> 3 |
| 0x08238dbc | init_record_from__08238dbc | +0 | 1 -> 7 | 62 -> 7 |
| 0x0823d220 | fn_0823d220 | +0 | 1 -> 5 | 12 -> 11 |
| 0x08240a0c | fn_08240a0c | +0 | 1 -> 5 | 13 -> 5 |
| 0x08243124 | indexed_byte_low_nibble_update__08243124 | -4 | 2 -> 5 | 11 -> 11 |
| 0x082431ae | fn_082431ae | -4 | 2 -> 5 | 11 -> 11 |
| 0x082434b8 | fn_082434b8 | +0 | 1 -> 6 | 19 -> 12 |
| 0x0824511c | pack_fields_and_send__0824511c | +0 | 1 -> 5 | 27 -> 11 |
| 0x08254a44 | fn_08254a44 | +0 | 1 -> 4 | 7 -> 4 |
| 0x0825b18a | fn_0825b18a | +0 | 1 -> 1 | 8 -> 1 |
| 0x0825c210 | build_and_send_two_messages__0825c210 | +4 | 3 -> 19 | 51 -> 25 |
| 0x08294a64 | fn_08294a64 | +0 | 1 -> 14 | 41 -> 20 |
| 0x08299468 | fn_08299468 | +0 | 5 -> 5 | 12 -> 5 |
| 0x082a0c48 | fn_082a0c48 | +0 | 1 -> 4 | 15 -> 4 |
| 0x082a13e4 | lookup_with_fallbacks__082a13e4 | -8 | 1 -> 7 | 25 -> 7 |
| 0x082a6a00 | fn_082a6a00 | +0 | 1 -> 5 | 13 -> 5 |
| 0x082a8278 | fn_082a8278 | +0 | 1 -> 6 | 12 -> 6 |
| 0x082ade88 | clear_table_bytes__082ade88 | +0 | 1 -> 5 | 20 -> 5 |
| 0x082aeae2 | append_tag_and_submit__082aeae2 | +8 | 1 -> 6 | 38 -> 6 |
| 0x082c2154 | state_transition__082c2154 | +0 | 1 -> 11 | 47 -> 11 |
| 0x082c5d40 | state_byte_step__082c5d40 | +0 | 1 -> 9 | 41 -> 9 |
| 0x082cc010 | fn_082cc010 | +0 | 1 -> 3 | 20 -> 3 |
| 0x082d057c | fn_082d057c | +0 | 2 -> 9 | 34 -> 9 |
| 0x082dc472 | copy_record__082dc472 | +0 | 1 -> 10 | 31 -> 10 |
| 0x082de130 | fn_082de130 | +0 | 1 -> 6 | 26 -> 6 |
| 0x082e8370 | pack_byte_fields__082e8370 | -8 | 1 -> 5 | 63 -> 5 |
| 0x082eb4f2 | fn_082eb4f2 | +0 | 1 -> 2 | 22 -> 2 |
| 0x082f3108 | fixedpoint_transform3__082f3108 | +0 | 1 -> 2 | 71 -> 2 |
| 0x08306348 | fn_08306348 | +0 | 1 -> 5 | 23 -> 11 |
| 0x08308ad0 | grow_buffer__08308ad0 | +0 | 1 -> 6 | 29 -> 6 |
| 0x0833fa28 | fn_0833fa28 | +0 | 1 -> 3 | 11 -> 3 |
| 0x08346e0c | link_node_and_count__08346e0c | +0 | 1 -> 5 | 31 -> 5 |
| 0x0835833c | fn_0835833c | -4 | 1 -> 16 | 67 -> 22 |

## §5 Remaining population

133 − 49 keeps = **84 ports** still failing v2: **74
body-failures** (123 − 49, including this batch's discard
0x081fcf2c, whose standing port is unchanged) plus the **10
naming-only** records, which still have no recorded clean-name
decision. The 4 axis-2 ports are closed (§3). The audited
snapshot remains `iv3-audit.json`; the live tree has moved
since (IV3/IV4 restatements integrated, IR6 ports landed), so
a future batch re-audits before selecting, as this one did.

## §gates

- (a) **Figures vs raw tables:** all 49 payload verdicts'
  figures were re-parsed and compared against
  `iv4/iv4-table.json` programmatically — 49/49 match (the
  whole payload, not a sample). Audit counts re-derived from
  `iv3-audit.json`; axis-2 before-counts reproduce the IV3
  audit's exactly under its own grader.
- (b) **Counts re-derived:** keeps/discards recounted from the
  table's `decision` fields (49 keep / 1 discard / 0 refused);
  unsafe before counts from the audit, after counts recomputed
  on the staged sources with the audit's own span counter.
- (c) **`make rust` clean** for the whole port set with the
  keeps staged (RUSTC passed explicitly, per the standing
  environment note): "rust: all ports compile". Per-object
  symbol audit on the 49 touched ports: each object defines
  exactly one `T` symbol (its entry) and references **zero**
  refused symbols (`__aeabi_memcpy/memset/memclr*`,
  `panic_bounds_check`, `unwrap_failed`, `copy_from_slice`,
  sort) — 49/49 clean.
- (d) **Name scrub:** 0 matches across the 49 staged sources,
  the iv4 data files, the payload, and this file (pattern read
  from the scrub file, never printed).
- (e) **Confinement:** `python3 decomp/tools/build_segment.py
  --model 865 --baseline custom` with all keeps staged —
  `"confinement_pass": true`, built segment sha
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`,
  unchanged as expected (these ports are not segment-placed;
  reported as measured).
