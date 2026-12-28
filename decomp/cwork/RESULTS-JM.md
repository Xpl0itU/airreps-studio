# RESULTS-JM — google/rust-skills adoption (2026-12-28)

Full report: `~/workspace/research_notes/rust-skills-20261228/report.md`
(catalogue, reconciliation, retroactive plan). This file is the in-tree
summary so running tranches can find the rule.

## What the repo is

Three skills, all about `unsafe` Rust (Apache-2.0). No general style,
API-design, error-handling, or testing skill exists in it today.

- `avoiding-unsafe-rust` — **adopted, adapted** → `~/workspace/custom-skills/avoiding-unsafe-rust/`
- `unsafe-rust-review` — **adopted, adapted (condensed)** → `~/workspace/custom-skills/unsafe-rust-review/`
- `unsafe-rust-review-experimental` — **not adopted** (upstream-experimental,
  duplicates the stable review skill, foreign-harness runtime bundle)

## Precedence (applies to every Rust tranche from now on)

1. Local proven rules — idiom standard v2 + the IX compatibility table,
   ponytail, fail-closed-fast-path, the proof gates.
2. The two adopted skills, as adapted.
3. General practice.

Chain-REFUSED idioms stay refused whatever any skill recommends:
`copy_from_slice`, slice `fill` / `write_bytes`, zero-init array literals,
`sort_unstable`, dynamic slice indexing, `unwrap`/`expect`, `get_unchecked`
(policy ban). Firmware ports: core-only, no new dependencies, volatile
scoped helpers remain the device/state access path (the upstream
atomics-for-shared-RAM rule applies to host tools only).

## What changes for running work

- **IV3:** its v2 audit gains a rust-skills axis per port — every unsafe
  block's justification must survive the review skill's claim-vs-code
  (anti-gullibility) check, and port-header claims must classify (axiom /
  invariant / local fact). Fixes ride the existing exact-hold
  re-adjudication route, batched with the port's v2 restatement. No
  standalone comment retrofit.
- **IR6+ / new ports:** avoiding-unsafe-rust's pass (question unsafe,
  confine to boundary, no speculative unsafe) is part of the port bar,
  under v2.
- **Host tools:** unsafe-rust-review applies in full to new unsafe
  surfaces. Measured estate: ae2run carries the tools' unsafe (426
  tokens); xtensa-rs and fw-opt have zero `unsafe` tokens. A dedicated
  ae2run review tranche is planned (parent's queue); xtensa-rs / fw-opt
  need only the recorded zero-unsafe confirmation.
- **migrate-to-rust** is scoped to greenfield/tool migrations; it does
  not govern firmware ports, and its PGO stage does not apply where
  Task IW measured it negative.

## §gates

- (a) Catalogue verified against the cloned repo's own files (read-only;
  nothing executed, built, staged, or copied file-for-file — installed
  skills are hand-authored adaptations with attribution headers).
- (b) Estate counts re-derived from disk this run: ports 329 `.rs` /
  22,611 lines / 1,992 `unsafe` tokens / 0 canonical `SAFETY:` comments;
  ae2run 44 files / 426 tokens; xtensa-rs 12 files / 0; fw-opt 2 files / 0.
- (c) IX table figures re-derived from `ix-idiom-table.json`: 23 rows,
  14 COMPATIBLE / 2 WITH-CARE / 7 REFUSED.
- (d) Name scrub: this file and the installed skills contain no personal
  name ("the maintainer" used throughout).
- (e) No shipped source, ledger row, or build file was touched by this
  task; the only in-tree artefact is this RESULTS file.
