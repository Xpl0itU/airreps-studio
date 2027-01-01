# STATE-PU — tooling & emulator improvement programme

Updated 2027-01-01 (Phase 0 complete). Cold-start: read
this file, then RESULTS-PU-P0.md in the same directory.

## Status
- Phase 0 COMPLETE: RESULTS-PU-P0A.md (audit),
  RESULTS-PU-P0B.md (research), RESULTS-PU-P0.md
  (synthesis + ranked 12-item backlog). Branch
  pu-tooling, worktree ~/workspace/airreps/pu-wt.
- Phase 1 NOT started: tranche 1 = backlog items 1
  (fault-PC reconciliation + wire setBootRegion into
  the acceptance boot leg) and 2 (emulator-engine
  hygiene audit). Item 1's reconciliation first.

## Key facts a successor must not re-derive
- Boot fault: cycle 6,938,006, wild index-derived read
  at 0x1c20b608; ~24.0M insns is the handler-spin total.
  Model exists (`setBootRegion()`), unwired in
  emulator/cli.ts + build_custom_firmware.py boot leg.
  Fault-PC discrepancy 0x081e50d2 vs 0x081E5A82
  unreconciled.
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
  its acceptance; PU gates no PR populations.
- Any tool change that could move a verdict requires a
  fixed-sample before/after control run, delta named.
