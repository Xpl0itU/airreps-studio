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
chain-REFUSED idioms stay refused.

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

<!-- FILLED FROM iv4-table.json: keeps/discards/refusals -->

Instruction-count deltas: deferred, as in IV3 — RESULTS-IU.md
(the IU benchmark snapshot) had not landed when this batch ran,
so no instruction figures are stated rather than invented.

## §3 The 4 axis-2 ports

Graded with the audit's own mechanical grader
(`decomp/cwork/iv3/audit_axis2.py`, JM's discipline: a block is
justified when it sits inside a documented helper, is an
FFI-call-only scoped block, or carries an adjacent comment).

<!-- FILLED: per-port before/after unjustified counts; total 25 -> 0 -->

## §4 Per-keep accounting

<!-- FILLED FROM keep-stats.json: aggregates + table -->

## §5 Remaining population

<!-- FILLED: 133 - keeps -->

## §gates

<!-- FILLED: (a) payload vs raw tables, (b) counts re-derived,
(c) make rust clean + per-object symbol audit, (d) name scrub 0,
(e) confinement with keeps staged -->
