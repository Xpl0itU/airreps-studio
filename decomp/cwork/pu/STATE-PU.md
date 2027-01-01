# STATE-PU — tooling & emulator improvement programme

Updated 2027-01-01 (Phase 2 in progress — PAUSED by
maintainer order 2027-01-01 20:41 CET; see PAUSE block).
Cold-start: read this file, then RESULTS-PU-P1.md in
the same directory (Phase 0: RESULTS-PU-P0.md).

## PAUSE (2027-01-01 20:41 CET, maintainer's order)
- ALL tooling-programme work is PAUSED: no new gate
  runs, no new tranches, no new ae2run launches. The
  only active AirReps workstream is the tooling memory
  optimization (separately chartered). This programme
  resumes only when the maintainer lifts the pause on
  that workstream's reported numbers.
- Reason (measured 20:39): AirReps ~4.0 GB of 8.0 GB
  across 7 groups; five concurrent ae2run at
  950/850/687/329/328 MB RSS (~3.1 GB) + ~0.7 GB Python
  gate drivers; Cat Gallery Gradle build in 722 MB;
  ~1.9 GB available. ae2run footprint/concurrency is
  the problem being fixed first.

## Status
- Phase 1 tranche 1 COMPLETE: backlog items 1 + 2.
  RESULTS-PU-P1.md (synthesis) + RESULTS-PU-P1-W1.md
  (fault-PC reconciliation), RESULTS-PU-P1-W2.md
  (wiring, re-run, re-pin, controls), RESULTS-PU-P1-W3.md
  (engine hygiene). Branch pu-tooling, worktree
  ~/workspace/airreps/pu-wt. W3's branch pu-p1-hygiene
  is merged into pu-tooling.
- Phase 2 Q1 COMPLETE — verdict (b) candidate
  trajectory defect. RESULTS-PU-P2-W1.md on pu-tooling
  @ b01dda0fa; artefacts decomp/cwork/pu/p2-q1/.
  Mechanism: placed in-span record 0x081CEE8C (census
  span 24 B, placed form writes 28 B) overwrites the
  4 B prologue of 0x081CEEA4 (flash-geometry
  register-range fn); its table-build store never
  happens, entry 0 stays (0,0); index query 0x08309160
  returns −1; stock RAM walker 0x14200CB8 (byte-ident
  stock RAM code) walks to RAM2 end → BusFault
  {27,825,526, exc 5, 0x142C0000, pc 0x14200CDC}.
  0x142C0000 = first byte past modelled RAM2
  [0x14200000, 0x142C0000); stock never reads there;
  stock probe re-run reproduced the pinned assert
  endpoint exactly. NO model change. Covers v7 A + B.
  For PR: record 0x081CEE8C, victim 0x081CEEA4; fix
  route = fit/relocate + PH guard union (PR's).
- Phase 2 Q2 COMPLETE — verdict (b) candidate
  trajectory defect. RESULTS-PU-P2-W2.md on pu-tooling
  @ c6fd53c79; artefacts decomp/cwork/pu/p2-q2/.
  Mechanism: record 0x081CF064 (4 B) placed in v8 as
  TRUNCATE in-span; stock's 4 B are a single
  `bl 0x081CEF64` (a tail call; its C twin models a
  full function); v8's bytes are the Rust port's first
  4 B (`push {r7,lr}; mov r7,sp`) — call skipped,
  frame never popped → caller 0x081CF1F4 returns with
  SP 8 low (0x0402FF68 vs stock 0x0402FF70); its
  `pop {r3,r4,r5,pc}` @ 0x081CF212 loads saved-r4 (=8)
  as PC; execution NOP-slides 0x8→0x23E through the
  registry and falls into erased 0x240 → UsageFault
  {6,929,369, exc 6, 0x240}. NOT a computed jump.
  Boot-region erased extent [576, 12288) re-verified
  capture-backed (byte-identical to source build,
  sha256 f0860892…) — model excluded, no model change.
  Divergence point: v8 insn 3,389,023 @ 0x081CF064.
  In v7 the record was RELOCATED (thunk in-span),
  which is why v7 does not fault here. For PR: record
  0x081CF064; TRUNCATE placement of a tail-call record
  is the defect class.
- Phase 2 item 3 IN PROGRESS — PAUSED mid-completion.
  Implementation COMMITTED on branch pu-p2-item3
  (worktree ~/workspace/airreps/pu-p2i3-wt) @ 7713ef0fb:
  ft_formed.py +68/−8, declares B-immediate tail-exit
  targets in the callee declaration (choice (i)).
  Original worker errored on a runtime restart drain
  (not a work failure); continuation worker W3b was
  dispatched and is now PAUSED under the 20:41 order.
  Disk state: ~/workspace/airreps/pu-scratch-p2i3/ —
  before.json + before.log (control BEFORE, 15 records,
  COMPLETE: 13 IDENTICAL; 0x08309870 DIVERGENT [a:35
  b:53] 4 divergent; 0x081cc2ac UNTESTABLE [a:0 b:0]
  via fn_diff), after.log (control AFTER, 12/15
  records, through 0x081cc65c; after.json never
  written), run_before.sh / run_after.sh (exact
  invocations; after batch: AE2RUN_BIN=<oz-wt
  target-v2 Rust daemon>, AE2RUN_HOST_OFF=1,
  fn_diff_test.py --corpora a,b), probe_cc2ac.py,
  admit_*.log (admission unresolved: retired port's
  binary rejected "parity sample too small (2)"; one
  Rust-daemon gv_admit attempt died mid-job, no
  verdict taken). W3b's own checkpoint (READ FIRST on
  resume): pu-scratch-p2i3/W3B-STATE.md — full state,
  pointers, exact resume invocations per step.
  W3b progress before the pause bit: AFTER control
  DONE (full 15 re-run under batch-run, not a merge;
  after.json + after.log in scratch; W3's partial log
  preserved as after_partial_w3.log, matches on all
  12 records it covered; result: 13 IDENTICAL exact-
  matching BEFORE, 0x08309870 DIVERGENT (delta),
  0x081cc2ac UNTESTABLE via fn_diff a 206/0 b 130/0).
  The 0x08309870 delta is ADJUDICATED: out-of-class —
  its declaration is [] before and after (its exit is
  `bx ip` to RAM-resident 0x14201e24, the register-
  indirect class the change does not declare); the
  ONLY control record whose declaration changed is
  0x081cc2ac (+8 tail targets, listed in W3B-STATE).
  Mechanism: corpus-b comparability for this
  RAM-veneer record is run-context unstable (isolated
  corpus-b new code 53 comparable; old-_callees_for-
  simulated single 61; new-code single 62; BEFORE
  batch 53/14 joint; AFTER batch 62/0, twice) while
  the verdict-relevant part (4 divergent, all corpus
  a, same cases) is stable in every run. Report
  write-up of this adjudication is still owed in
  RESULTS-PU-P2-W3.md.
  REMAINING on resume, in order: (1) 0x081cc2ac
  formed-harness (OY proto) re-gate — prepared as
  pu-scratch-p2i3/probe_cc2ac_proto.py, NOT run;
  PH pre-change tallies: a 105 comparable/0 div/1
  joint, b 130/130/0/0, IDENTICAL, 235 total;
  (2) admission retry — last attempt (fork-rewrite
  corpora, production binary md5 32ef6f1f…, the PQ
  pin) reached parity 3/8 then the daemon died
  mid-job (EOFError, exit 2) during host OOM kills;
  retry invocation in W3B-STATE.md; note the gate
  runs executed with AE2RUN_HOST_OFF=1 against the
  binary directly, no resolver admission covered
  them in-process; (3) write RESULTS-PU-P2-W3.md on
  pu-p2-item3 + commit. Housekeeping: scratch
  worktree pu-p2i3-pre-wt was created for an A/B
  check, nothing ever ran in it — removable on
  resume.
- Phase 2 synthesis RESULTS-PU-P2.md NOT written —
  owed on resume, after item 3 closes. Q1/Q2 verdicts
  above are final and citable by PR now.
- Follow-on not started: backlog item 7 scoping
  (per-access MMIO classification at the stock assert
  wall) — only if Q1/Q2/item 3 close early and cleanly;
  they did not (item 3 open), and the pause supersedes.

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
