# STATE-PU — tooling & emulator improvement programme

Updated 2027-01-01 (Phase 2 COMPLETE — resumed after the
maintainer lifted the pause 2027-01-01 22:56 CET; see
RESUME block). Cold-start: read this file, then
RESULTS-PU-P2.md in the same directory (Phase 1:
RESULTS-PU-P1.md; Phase 0: RESULTS-PU-P0.md).

## RESUME + COMPLETION (2027-01-01 22:56 CET)
- The 20:41 pause was LIFTED by the maintainer's order
  (2027-01-01 22:56 CET). Production had switched in the
  interval: gate engine = the round-2 optimised build,
  md5 04d1e0385d22b83848f9284b2d49307e, admitted on
  origin/main by Task PZ (RESULTS-PZ.md), cap N=2.
- Phase 2's owed legs ran in order (admission record →
  0x081cc2ac re-gate + discriminating matrix → item-3
  landing → write-ups). Phase 2 is COMPLETE.
  RESULTS-PU-P2.md is the synthesis; RESULTS-PU-P2-W3.md
  is the item-3 record. Backlog items 4+ NOT started —
  the parent re-charters from the synthesis.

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
- Phase 2 item 3 COMPLETE — LANDED on origin/main @
  19162d99c. Full record: RESULTS-PU-P2-W3.md.
  Implementation: 7713ef0fb on pu-p2-item3 (ft_formed.py
  +68/−8, B-immediate tail-exit targets declared,
  choice (i)); cherry-picked clean onto origin/main
  (file had not drifted), blob md5
  4c26c3dcd117f784b9772f5a6a7618c5 verified by content.
  Control (15 records, full BEFORE/AFTER): 13 IDENTICAL
  exact-matching; 0x08309870 delta adjudicated
  out-of-class with mechanism (declaration [] both
  sides; RAM-veneer run-context instability; divergent
  part stable); 0x081cc2ac UNTESTABLE via fn_diff both
  sides (a 206/0, b 130/0).
  Admission: control runs stand on PQ's admission of
  the outgoing binary (HOST_OFF direct; not covered by
  PZ's admission of the new binary — different binary).
  New production binary 04d1e038… confirmed admitted
  under current hostsig 45258db9ba7a15ef (PZ cached
  admission served by the wrapper, ADMIT_OK True); the
  formed re-gate ran under that cover.
  0x081cc2ac formed re-gate + 2x2 discriminating
  matrix (production/outgoing binary x item-3/
  pre-change declaration): all four Rust-daemon cells
  field-identical — IDENTICAL headline, comparable 233
  (a 103, b 130), divergent 0, joint_fail 233, all rows
  (fail, fail) "r0 differs" vs stock. Attribution:
  NEITHER binary nor declaration nor interaction —
  PH's profile (235 comparable, 1 joint) was an
  artefact of the retired daemon port's tail
  abstraction; that cell is unrecoverable, named not
  chased. PR ruling input: 0x081cc2ac does NOT meet
  the landing standard (joint_fail 233/233, standard
  requires 0); faithful + divergent-clean, not
  confirmable against stock by the formed model as
  constituted. Routes left: OA relocation gate, or a
  formed-model repair of the tail-target environment
  (future backlog). Evidence: decomp/cwork/pu/p2-i3/
  (cell JSONs + rows); shards pu-scratch-p2i3/
  RESUME-W4.md + RESUME-W5.md.
- Phase 2 synthesis RESULTS-PU-P2.md WRITTEN (this
  resume). Q1/Q2 verdicts final (sections above).
- Follow-on not started: backlog items 4+ — the
  parent re-charters from the Phase 2 synthesis.
  (Item 7 scoping was never started.)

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
  erased bytes at 0x240, exc 6). BOTH ADJUDICATED in
  Phase 2 (Q1/Q2, verdict (b) candidate defects — see
  Status). v7/v8 do NOT meet the re-pinned profile;
  the blockers are the named candidate-side fixes.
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
