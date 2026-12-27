# Phase 4 tooling — research pointer

Status: research complete 2026-12-27 (Task HZ). Full report:
`~/workspace/research_notes/phase4-audio-loop-rust-tooling-20261227/report.md`
(workspace research notes, outside this repo, like the Ghidra and
Rust/Unicorn performance reports before it).

Headline verdicts:

- **A5 (FE82/FE86 family) stays walled.** No new public source
  exists. Sharpened shape: in the ANC kernel's loop body, the FE
  word is the *only* instruction that can write the store's base
  register, and its entire input is the constant 1 — any working
  semantics must consult state beyond the operand. Signal metrics
  for all five modes remain BLOCKED (named, per the harness's
  loud-degradation design); a fabricated store-base assumption
  would measure the assumption, not the firmware, and is not
  being built.
- **The loop runs now in its cost/handler form:** instruction/
  cycle deltas on the pinned drives (boot, stream_init, PEQ,
  ANC-gain handlers) plus handler behaviour deltas, both sides
  under the identical assumption set. One sensitivity flag: A1's
  candidate set diverges at the division-by-100 helper.
- **Execution core:** port our own TS Xtensa core to Rust
  (measured TS rate 2.79 Minsn/s; full candidate run 4.35 s).
  QEMU has no overlay for this configuration (nearest public
  core: HiFi2 yes, HiFi Mini no) and Unicorn has no Xtensa at
  all — both closed. C-native tools are never ported; their
  route is the Task GR flag matrix (already applied to
  libunicorn/ae2run).

Ranked build plan (details, estimates and gates in the report):
1. **xtensa-rs** (PORT) — Rust port of the standalone Xtensa
   core + assumption track; gate is a bit-exact differential
   against the TS core on every pinned drive.
2. **fw-opt** (PORT) — the loop-spec §4 iteration harness for
   the 7,238 CM4 conversions: variant build, daemon behaviour
   verdict, size + instruction deltas, keep/discard table.
3. **size-ledger** (PORT) — per-function stock-vs-build size
   accounting from build artefacts.
4. **trace-prof** (PORT) — hot-path ranking on both cores, on
   top of xtensa-rs.
