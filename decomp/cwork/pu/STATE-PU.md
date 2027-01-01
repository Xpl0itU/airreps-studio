# STATE-PU — tooling & emulator improvement programme

Updated 2027-01-01 (Phase 1 tranche 1 complete).
Cold-start: read this file, then RESULTS-PU-P1.md in
the same directory (Phase 0: RESULTS-PU-P0.md).

## Status
- Phase 1 tranche 1 COMPLETE: backlog items 1 + 2.
  RESULTS-PU-P1.md (synthesis) + RESULTS-PU-P1-W1.md
  (fault-PC reconciliation), RESULTS-PU-P1-W2.md
  (wiring, re-run, re-pin, controls), RESULTS-PU-P1-W3.md
  (engine hygiene). Branch pu-tooling, worktree
  ~/workspace/airreps/pu-wt. W3's branch pu-p1-hygiene
  is merged into pu-tooling.
- Next tranche (recommended, not started): adjudicate
  the two mapped-boot candidate faults (W2 §6 Q1/Q2 —
  they decide PU-model vs PR-candidate ownership and
  gate PR's successor acceptance), then backlog item 3
  (tail-target callee declaration), item 7 behind it.

## Key facts a successor must not re-derive
- THE FAULT PC IS 0x081E5A82. "0x081e50d2" is a
  decimal→hex transcription error in prose (born in
  RESULTS-NX-S1, propagated to LO/JV2/LX/MS*/OV/P0).
  Erased-config fault event, exact: {cycle 6938006,
  exc 5, addr 0x1C20B608, pc 0x081E5A82}.
- The acceptance boot leg is MAPPED by default now:
  cli.ts maps the source-built boot region (hard exit 2
  if bootregion.bin absent — build it via
  decomp/tools/bootregion_build.py; git-ignored output,
  present in pu-wt only); `--erased-boot-region` is the
  explicit opt-in and reproduces the old endpoint
  verbatim (24,002,595 insns, end 0x4000920). Every
  trace declares `bootRegion`.
- Stock MAPPED endpoint (the re-pin): line-501 assert
  crash {exc 6, addr 0xFFFFFFF1, pc 0x08267E62} @ cycle
  37,198,443, budget stop, ipsr 6; end PC is NOT an
  identity. Pin lives in build_custom_firmware.py
  build_model() with attribution. B-1 accepted unknown
  stands past the assert.
- Candidates under the mapped leg: v7 A/B fault @
  27,825,526 (RAM2 0x14200CDC reads unmapped
  0x142C0000, exc 5); v8 faults @ 6,929,369 (executes
  erased bytes at 0x240, exc 6). Both unadjudicated —
  W2 §6 Q1/Q2. v7/v8 do NOT meet the re-pinned profile
  until answered.
- Controls: boot wiring moved no function-gate verdict
  (before/after byte-identical). Named limit: the
  fn_diff control sample currently returns UNTESTABLE
  on the daemon admission gate (hostsig
  999f08362a63de18) on both sides — PQ-lane state.
- Engine: Unicorn native 2.1.4 on both harness paths
  (Python wheel exact; Rust crate range "2.1" → lock
  2.1.5, native 2.1.4), runtime-verified.
- TB-cache trap is REAL on this engine under instance
  reuse (experiment: decomp/cwork/pu/hygiene_exp.py)
  but no standing runner reuses an instance across
  host code writes — exposure scope: none. Binding
  rule for any future pooled/reused runner:
  remove_cache every host-written code range before
  re-execution.
- Exec-page store tax: clean negative (ratios ~1.0×);
  all regions PROT_ALL and staying that way. Long
  Unicorn runs are gate batches dominated by
  fresh-instance image setup, not guest stores.
- Rust tail-exec fix exists (oc-fix line, in pq-wt,
  admitted per PQ W3, 94/94 shadow). Landing is PQ's
  route. PU does not touch pin/resolver.
- The ~608 symbolic-pointer figure is RETIRED
  (ungrounded). Backlog item 12 re-censuses it.
- OY formed-state models: on main, zero chain call
  sites; integration surface = ft_formed.run_case +
  fn_diff_test option; no daemon change.
- Callee declaration collects BL/BLX only
  (ft_formed.py:1440-1443). Tail queue 2,095 + 122
  UNKNOWN is a candidate queue, not defects.
- DSP: 11 modules, #00 entered only, #10 constructed
  drive only, no audio frame ever run; dspCore.ts
  steady-state header is stale.

## Coordination
- PQ owns 0x081cb500 diagnosis + daemon revert; PR
  (firmware campaign) consumes PU outputs as inputs to
  its acceptance (the mapped boot pin + W2 §6 questions
  are already handed over in report text); PU gates no
  PR populations.
- Any tool change that could move a verdict requires a
  fixed-sample before/after control run, delta named.
