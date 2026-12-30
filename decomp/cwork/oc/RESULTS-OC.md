# RESULTS-OC — fix what NX convicted

Charter: `decomp/cwork/RESULTS-NX.md` (origin/main `63dda2cd1`). Boundaries held throughout: nothing flashed; v5's published package/manifest byte-frozen (its defects recorded, not retro-edited); JV3's candidate stays UNPUBLISHED pending the fresh NX-standard validation this report hands over.

## Headline

| Phase | Result |
|---|---|
| 0 — runner fix | DONE. ae2run now distinguishes call arrivals from tail-branch arrivals and executes the tail target's body. Branch `oc-fix`, tip `264e47f35`. |
| 1 — convicted records (77) | **60 FIXED, 16 PULLED, 1 BLOCKER.** Four batch branches, each gated under the Phase-0 runner with its own byte-identical daemon build. |
| 2 — class census (static leg) | DONE. 2,095 of 7,441 in-C records carry the class statically; 2,029 of them are new beyond NX's convicted set. Branch `oc-census`, commit `8204b2cb0`. Dynamic confirmation NOT run — queued by name, not silently expanded into Phase 1. |
| 3 — handover | This file: per-record ledger (§2), exact re-validation population (§5), NR integration route (§6), NY overlap flag (§7). |

Phase 1 denominators: NX convicted 77 = shipped-150's 64 + JV3-new 12 + pool single 0x0822f010. Batches: A 20 (15 fixed / 5 pulled), B 20 (15 / 5), C 20 (18 fixed / 1 blocker / 1 pulled), D 17 (12 / 5). 60 + 16 + 1 = 77. Every FIXED row: C twin fixed first, Rust port mirrored, re-gated under the fixed runner — fn_diff corpora a+b, C leg 0 failures, RS leg 0 failures, joint_fail 0, verdict IDENTICAL. Full per-record gate artefacts live in the batch reports (`RESULTS-OC-P1A/B/C/D.md` on branches `oc-p1a`..`oc-p1d`); this file consolidates and references them, it does not replace them.

Process note: batches A and B each halted twice on the runtime execution-risk gate despite the maintainer's blanket authorization of 2026-12-29 22:49 quoted in their briefs; they completed on re-dispatch. C and D ran clean. All four batch daemons: md5 `32ef6f1f67b95a773cbee8759916a6a1`, hostsig `ce3fd0536697590d` — byte-identical to the Phase-0 pin. Sanity control `fn_diff 0x0834615c → IDENTICAL [a:35]` passed in every batch before gating.

## §1 Phase 0 — the runner fix (branch `oc-fix`, commits `234ac1ea4` + `9649c1f5a`; full report `RESULTS-OC-P0.md`)

`decomp/tools/ae2run/src/runner.rs` only (+102/−6). The code hook in `install_vma_hooks` now classifies every out-of-span arrival via `is_call_arrival` on the previous instruction: CALL arrivals keep the old callee abstraction; NON-call arrivals (tail branch / fallthrough exit) EXECUTE the target body from the full stock image under a new Ctx `tail_exec` flag (nested CALL arrivals still abstract and return into the executing body; nested non-call branches keep executing; flag clears on return into span or sentinel; resets per run in pooled and fresh paths). Counting stays in-span only; fault semantics unmasked (stock-leg tail-callee fault → existing skip path; candidate-leg fault → nonreturn).

Regression legs, all under the in-worktree x86-64-v2 daemon (md5 above):
- Leg 1 CONVICTION PASS: the four NX exemplars' unfixed C twins now fail vs stock — 0x081dbf6c a:1/113 joint_fail (the `|=0x100000` store case → "memory writes differ (['scratch'])"), 0x082bb9d0 a:1/28 + b:1/80, 0x082827a8 a:79/79 + b:35/105, 0x0829d42c a:35/35 + b:62/62. Faithful RS ports fail identically (tallied as joint_fail — the defect axis is C+Rust vs stock, exactly as NX §1.1 states).
- Leg 2 STOCK CONTROL PASS with one named caveat: 0x0834615c IDENTICAL [a:35] exact; 0x081d1738 per-case counts match NU on every still-comparable case (C 1/case, RS 3/case), but the recorded totals 38/114 are NOT re-measurable as sums — 5 tail-arm cases now skip because stock's tail callee 0x081d1608 faults under the formed entry state, and the 20000-series steering cases regenerate with different arg0 targets (pre-existing chain drift since NU). Instrumented scratch build (removed, never committed) confirmed tail-exec fired entering 0x081d1608.
- Leg 3 CLEAN SAMPLE PASS, no movement: 12/12 NX-validated records IDENTICAL, divergent 0, joint_fail 0; placed 6 match NS tallies exactly, pool 6 match ledger standings exactly.

Named non-goal: the Python ground-truth mirror `ae2._run_vma` is NOT patched (still abstracts every out-of-span arrival); it serves ground-truth harnesses only. `_callees_for` untouched.

Standing warning, confirmed by Phase 1: the fixed runner is stricter — comparable counts drop via skip on records whose tail callees cannot execute under formed entry state. That mechanism, not fix quality, decides most of the PULLED set below.

## §2 Phase 1 — per-record ledger (77)

Fix shape unless noted: dropped exit tail call restored in the C twin as a call carrying the register state stock holds at the exit branch (read off fresh stock disassembly), returning the callee's result where stock's flow does; Rust port mirrored; both legs re-gated IDENTICAL. Comparable figures are corpus a / corpus b where the batch report quotes them.

### Batch A — branch `oc-p1a`, commit `aaa2ddaa8` (report `RESULTS-OC-P1A.md`)

FIXED (15):
| Record | Comparable a/b | Note |
|---|---|---|
| 0x081cf064 | 35/62 | |
| 0x081d1738 | 31/55 | Totals 38/114 not re-measurable (§1 leg 2); 12 identical skips named. Two byte-level corrections to NX prose recorded in the batch report. |
| 0x081d7508 | 28/62 | r3 at the tail is 0, not w (disasm). |
| 0x081dbf6c | 113/130 | Phase-0 exemplar; pre-fix joint_fail a:1. |
| 0x081e31bc | 28/3 | Cold fn_diff reads DIVERGENT on 7 cases — proven daemon first-touch artefact (first adjudication in a fresh process skips 7 stock-leg ROM-veneer tail-execs; second adjudication same process 28/28). Quoted gate: warm-up adjudication discarded, then in-process run. |
| 0x081e4da8 | 82/101 | 24 handler-path skips identical per leg, named. |
| 0x081e4fa0 | 104/130 | Formatter r3 = entry a3 restored by the epilogue pop, not 0x14206EA8. |
| 0x081e61a8 | 102/129 | 3 handler-path skips identical per leg, named. |
| 0x081f2e9c | 104/130 | |
| 0x081f41bc | 97/142 | |
| 0x081f4838 | 104/130 | |
| 0x081f8a20 | 37/62 | |
| 0x0820fc80 | 12/31 | Register-indirect `bx r3` conviction; 91 stock-leg skips identical per leg, named. |
| 0x082131d4 | 113/130 | The 0x18-byte matched-entry clear, restored. |
| 0x08222f38 | 35/57 | Register-indirect `bx ip` conviction. |

PULLED (5):
| Record | Reason |
|---|---|
| 0x081d9e5c | PLACEMENT defect, not a source defect (NX §1.2: its 16 B placed span overwrites the live neighbouring block at 0x081d9e68). Pool source untouched. Disposition: PULLED from any future placement. v5 itself stays byte-frozen. |
| 0x081dec34 | Mid-function continuation (0x081de118 → whole 0x081de0a4 function) not faithfully expressible: with the fix, joint_fail a:1/b:4, every tail case "r0 differs" only (memory agrees; the gate's call model returns the input r0, the continuation's real return is 0x081de0a4's). Evidence `p1a/diag-081dec34.log`. |
| 0x081cc2ac | Gate-blocker: comparable 0 on both corpora; every case skips identically in both legs — stock faults inside the tail callee under formed state (handler paths reach 0x08267e20's check at 0x81e4f7a, which fails, and its crash path deliberately writes 0xFFFFFFF1). Fix was register-faithful per disasm but is unverifiable under the fixed runner. |
| 0x081d014c | Same gate-blocker mechanism as 0x081cc2ac. |
| 0x081df6e0 | Same gate-blocker mechanism as 0x081cc2ac. |

Root shared by the three gate-blocker pulls and the handler-path skips on two FIXED records: the fixed runner cannot complete any case whose stock flow reaches 0x08267e20's crash path under formed state. Clearing them needs a harness whose formed state satisfies the handler's check (or full-image emulation), not different source fixes.

### Batch B — branch `oc-p1b`, commit `0408de318` (report `RESULTS-OC-P1B.md`)

FIXED (15):
| Record | Comparable a/b | Note |
|---|---|---|
| 0x08240a0c | 35/62 | Plus a compiled-form class found en route: stock calls RAM veneers with plain `bl` (abstracted); the twins' sibcall form executed seeded RAM and faulted (baseline joint_fail 35/62). Call form restored with an asm barrier in C / `black_box` in Rust; no source-semantics change. |
| 0x08245604 | 28/61 | |
| 0x08254a7c | 103/130 | Same compiled-form veneer class as 0x08240a0c (baseline joint_fail 12/130). |
| 0x082551bc | 104/130 | |
| 0x0825b18a | 35/62 | |
| 0x0825e02c | 103/130 | |
| 0x0825e8fc | 88/128 | Tallies unchanged from baseline — the formed corpora do not isolate this path; noted honestly on the row. |
| 0x0826369c | 123/130 | Twin also gained the flag-byte read at 0x142404AF that stock performs. |
| 0x0826378c | 125/130 | |
| 0x08267e78 | 114/130 | Both F6 defects: state-1 tail restored; `ext_08267818` now takes 6 args so w8/w12 land at [sp]/[sp+4] where the callee's va-walk reads them. |
| 0x082821ec | 35/62 | |
| 0x0828662c | 103/130 | |
| 0x0828b0ec | 10/133 | Corpus a: 77 of 87 cases are both-legs stock skips under formed entry state, named on the row. |
| 0x0828be94 | 103/129 | |
| 0x0822f010 | 55/129 | SPECIAL, RS-side only (C twin untouched): LLVM if-converted the port's conditional dereference into a predicated load inside an IT block; the runner's modelled unmapped-read path faults inside the IT block across the a1 band 0x8000..0x7fffffff. Asm barrier on a1 keeps the load behind a real branch; compiled form now matches the C twin. All six F2 minimised cases re-run through the F2 driver's own machinery: C pass / R pass on every one. |

PULLED (5):
| Record | Reason |
|---|---|
| 0x0823ca1c | Faithful fix written; corpus b IDENTICAL 130/130 with the fix, corpus a DIVERGENT — 12 cases, C-leg stock-side faults executing seeded RAM at 0x040039C5 via veneer 0x08309260 vs R-leg passes. The RAM-resident-callee mechanism (same as Batch D's pulls). |
| 0x0825d514 | Same mechanism as 0x0823ca1c (same veneer, same 12 cases). |
| 0x0823cce8 | Baseline already DIVERGENT on corpus a with the same 12 cases, on its default path (correctly transcribed per NX) through the same veneer — no fix to the three flash-resident F21 paths can lift the record. Never edited. |
| 0x082827a8 | Fix written; compiled C candidate verified by disassembly to emit the genuine sibcall with exactly stock's registers; still DIVERGENT (a joint_fail 78, b joint_fail 6) — the tail chain 0x08283798 → 0x081fc7c8 → thunk 0x08309de0 lands in RAM memcpy at 0x04000379, which executes as an exit tail. (Phase-0 exemplar: its conviction under the fixed runner stands; the fix cannot be gate-proven while the chain's last hop is RAM-resident.) |
| 0x08226c14 | SPECIAL, frame-geometry (R1 F17): 5th-stack-argument fix written per the dossier; fn_diff with the fix is IDENTICAL with tallies identical to baseline (gate-blind, as NX predicted). Directed case in the dossier's shape (entry slot 0xA5A5A5A5 over a 0x11-filled stack window; the unfixed candidate's compiled read site provably holds 0x11111111) still returns pass for stock, fixed and old candidates alike — the defect flows only through r3 at an abstracted call (not in the compare set) and through stack-resident descriptor memory (not compared). No leg can prove it → PULLED per the brief. Transcription + directed-case evidence recorded (`p1b-08226c14-directed.txt`) for the runner follow-up. |

### Batch C — branch `oc-p1c`, commits `016c32f38` (fixes) + `c5dfa9c30` (blocker) + `fd683326c` (report) (report `RESULTS-OC-P1C.md`)

FIXED (18): 0x0828d7dc, 0x0828f5a4, 0x0829d42c, 0x082ac034, 0x082b08f8, 0x082b09b8, 0x082b54c4, 0x082b8f64, 0x082b99c8, 0x082bb9d0, 0x082bd16c, 0x082c0948, 0x082cab84, 0x082cacec, 0x082d4914, 0x082d4994, 0x082d4e24, 0x082de19c. All corpora a+b, divergent 0, joint_fail 0. Named points:
- The five submit-records (0x082b08f8, 0x082b09b8, 0x082b54c4, 0x082b8f64, 0x082b99c8 → 0x082d11a0): one pattern, verified per record. Pre-fix spot-check 0x082b08f8: joint_fail 28/61 → post-fix 0/0.
- 0x082c0948 (branch-sense inversion): directed proof added — 8 hand-built cases (both same-sign + both opposite-sign pairings per signed test, output bytes pre-set 0xFF so clears are observable): post-fix 8/8 pass both legs; the pre-fix twins joint-fail 6/8, passing only the opposite-sign cases. NX's blind spot closed for this record.
- 0x082cacec: 5th stack arg forwarded via the tree's established 5-arg `ext_` AAPCS pattern (gate-invisible under call abstraction; no regression on 214 comparable cases — named).
- 0x082ac034: 24/28 corpus-a cases skip identically in both legs (stock tail chain faults under formed state; per-leg status table in artefacts) — named, FIXED.
- 0x082de19c: C + RS arg values fixed at ext_08308BD0 per NX.
- Correction to the dossier: 0x082bd16c's gate-fail 4th argument is the masked gate value `m`, not a3 as R2's text states (fresh disassembly of both arms; gate passes on 104 comparable cases).

BLOCKER (1):
| Record | State |
|---|---|
| 0x082d4b00 | Fix faithful, corpus b 31/31 pass, but corpus a is 100% stock-leg skip in both legs with byte-identical fault text (candidate-independent) → corpus-a comparable = 0, which the Phase-1 rule bars from FIXED. Kept as its own commit `c5dfa9c30` for accept/revert. NOT counted fixed; NOT in the cleared set; decision owed (§5). |

PULLED (1):
| Record | Reason |
|---|---|
| 0x082d901c | Fix applied and verified on every comparable case (corpus a C leg 27 fail → 27 pass, b 63/63), but the C leg's all-one/all-zero cases skip (stock RAM-thunk tail execution faults under the C leg's steered state) while the R leg's instances pass → headline DIVERGENT. Proven pre-existing and candidate-independent (pre-fix twin run: same 2 skips, identical fault text; artefact `corpus-a-901c-prefix.log`). Skips not identical across legs, so the skip rule forbids claiming FIXED. C+RS edits reverted; the full fix is recorded in the batch report for a future steering/runner fix. |

### Batch D — branch `oc-p1d`, commit `0c7993e9e` (report `RESULTS-OC-P1D.md`)

FIXED (12):
| Record | Comparable a/b | Note |
|---|---|---|
| 0x082eb4f2 | 0/24 | F11 tail 0x082EB490 both paths. Corpus-a 0-comparable is pre-existing (unfixed baseline also UNTESTABLE [a:0]: stock's tail-executed 0x082EB490 faults under every corpus-a formed state, both legs, named). Counted FIXED on corpus b + the named a-residue — the weakest FIXED row in this ledger; the re-validation pass should rule on it explicitly (§5). |
| 0x082eb60e | 25/38 | F9 masked tail 0x082EB59E. |
| 0x082ec204 | 7/15 | F10: all exits tail 0x082EB51C, per-path r4/r2 from disasm; named stock-leg tail-chain skips. |
| 0x082f3108 | 55/128 | SPECIAL (NX §1.2): the two missing GAINS+0x50 writes added (dest+0x10/+0x14; SMLAW-accumulate / SMULW-store per disasm). |
| 0x08308ad0 | 37/67 | SPECIAL: mid-body copy call ext_08309de0(n+sz, n, sz, tgt) restored. |
| 0x0833f324 | 66/62 | SPECIAL: in-range exit tail-calls 0x0833BC24 with pre-increment/pre-zeroing args; BASEPRI clear (`msr basepri, 0`) restored on both countdown-zero exits — C inline asm, Rust `core::arch::asm!` single `msr basepri`. No neighbouring port had an MSR pattern; this sets it. |
| 0x0833fa28 | 35/62 | F15: both exits tail-call 0x0833BCE4; s0 carried via a fifth `float`/`f32` parameter (hard-float ABI). |
| 0x08357fac | 22/62 | F16 tail 0x08363D10 with the kept r5 value; F25 arg4 = 0. |
| 0x0835be7c | 35/62 | F17 thunk 0x08366578 → flash 0x082665C0. |
| 0x08361df4 | 103/130 | F19: success tail 0x0835EE90; null path tail-calls logger thunk 0x08366848 instead of returning its first argument. |
| 0x0836248c | 28/54 | F20 tail 0x0835EE90(a0, 7, copied_byte, end). |
| 0x083652c8 | 35/62 | SPECIAL (F22+F23): entry guards inverted back to stock sense; call arg = x not x−y. Directed guard-bit evidence: corpus-a `all-zero` (mode 0x00, both bits clear → exit) PASS and `all-one` (0xFF, both set → full body) PASS in both legs, 35 pass / 0 fail / 0 skip per leg. |

PULLED (5) — one mechanism for four: the exit tail lands in RAM-resident code absent from the flash image; the fixed runner executes pseudo-random seeded RAM there, so faithful fixes read DIVERGENT purely on C-leg stock-side seeded-RAM fault skips vs RS passes. Faithful fixes were written and compiled candidates disasm-verified to emit the true sibcall with stock's exact registers before pulling.
| Record | Reason |
|---|---|
| 0x082deafc | Thunk 0x08309200 → RAM 0x0401F3D9. 48 asymmetric cases. |
| 0x082dec90 | Same thunk/mechanism as 0x082deafc. 48 asymmetric cases. |
| 0x0833b188 | Thunk 0x0833FEF0 → RAM 0x040006D1. 30 asymmetric cases; corpus b was IDENTICAL 62/62 — the F13a arg5 fix itself is sound; the F13b RAM tail is the blocker. |
| 0x08309870 | The veneer itself (`bx r12` → ccni_send at 0x14201E25). Never edited, per the brief's decision rule (baseline DIVERGENT: 4 C-fault cases + 5 joint_fail from seeded-RAM execution). PULL with mechanism stated, as briefed. |
| 0x08361c0c | Different evidence: UNTESTABLE [a:0 b:0] at baseline and with the fix alike — stock's tail-executed 0x0835EE90 chain faults under every formed case for this record; comparable 0 either way. |

Named residues (Batch D): four tail arguments are stock callee-leftovers no source language can name exactly (0x082eb60e r3, 0x08357fac r2, 0x08361df4 r3, 0x0833fa28 post-call r1–r3); each is carried as the last value the record itself placed in that register, and each record gates IDENTICAL with 0 failures. Flagged, not silent.

## §3 The PULLED set shares two follow-ups (queued, not cleared)

1. **RAM-resident callees** — 0x0823ca1c, 0x0825d514, 0x0823cce8, 0x082827a8 (B), 0x082deafc, 0x082dec90, 0x0833b188, 0x08309870 (D), 0x082d901c (C, steering-side variant): a runner that models RAM-resident callees from a real RAM dump unblocks all nine. Every transcription needed is already written out in the batch ledgers.
2. **Handler crash-path formed state** — 0x081cc2ac, 0x081d014c, 0x081df6e0 (A), 0x082d4b00 (C, blocker variant), 0x08361c0c (D): a harness whose formed state satisfies 0x08267e20's check (or full-image emulation) unblocks these.
Plus 0x08226c14 (compare set covering r3-at-call / stack-resident descriptor memory) and 0x081dec34 (call model returning the continuation's real return value). And 0x081d9e5c needs no runner work at all: it is excluded from placement, permanently, unless re-placed with a span that does not overwrite 0x081d9e68.

All 16 PULLED records revert to stock/asm standing. None is cleared, none is fixed-by-implication.

## §4 Phase 2 — class census (branch `oc-census`, commit `8204b2cb0`; report `RESULTS-OC-P2-static.md`, data `phase2-census.csv`, detector `detect.py`)

Static leg over the whole in-C population, integrated from the branch as landed (not re-run):
- In-C population: **7,441**.
- Records with ≥1 exit tail branch: **2,431**.
- **AFFECTED 2,095** (exit tail to a real-callee / mid-function / veneer target the C twin never calls): 66 already NX-convicted + **2,029 NEW**.
- Rendered-clean (tail branch present but the twin calls the target): 204.
- Records with ≥1 UNKNOWN-class exit (register-indirect, runtime-decided): 122.
- Twin source not found anywhere: 1; 42 records' twins recovered via git history (`need-recovery.json`).
- Control: of 56 true placed tail-class convictions, the detector flagged 54; the 2 exceptions are the register-indirect pair 0x0820fc80 (`bx r3`) and 0x08222f38 (`bx ip`), classed UNKNOWN and queued for priority dynamic confirmation — both were in Phase 1 Batch A and are FIXED there on dynamic evidence.

The 2,095 are a STATIC candidate queue for dynamic confirmation under the fixed runner, NOT proven defects — stated that way in the P2 report and here. Phase 1 was not expanded into them. Follow-on sequencing is the parent's: dynamic confirmation of the 2,029 new + 122 UNKNOWN, priority to placed-relevant records.

## §5 Exact re-validation population (for the fresh NX-standard pass)

Cleared-by-nothing: a record is re-validated only if it is named here.

**Population R1 — the 60 FIXED records** (validate the fixed sources on their batch branches, per record, NX-standard: fixed-runner fn_diff a+b + fuzz + three-way where counts moved):
- From `oc-p1a` (`aaa2ddaa8`): 0x081cf064, 0x081d1738, 0x081d7508, 0x081dbf6c, 0x081e31bc, 0x081e4da8, 0x081e4fa0, 0x081e61a8, 0x081f2e9c, 0x081f41bc, 0x081f4838, 0x081f8a20, 0x0820fc80, 0x082131d4, 0x08222f38.
- From `oc-p1b` (`0408de318`): 0x0822f010, 0x08240a0c, 0x08245604, 0x08254a7c, 0x082551bc, 0x0825b18a, 0x0825e02c, 0x0825e8fc, 0x0826369c, 0x0826378c, 0x08267e78, 0x082821ec, 0x0828662c, 0x0828b0ec, 0x0828be94.
- From `oc-p1c` (`016c32f38`): 0x0828d7dc, 0x0828f5a4, 0x0829d42c, 0x082ac034, 0x082b08f8, 0x082b09b8, 0x082b54c4, 0x082b8f64, 0x082b99c8, 0x082bb9d0, 0x082bd16c, 0x082c0948, 0x082cab84, 0x082cacec, 0x082d4914, 0x082d4994, 0x082d4e24, 0x082de19c.
- From `oc-p1d` (`0c7993e9e`): 0x082eb4f2, 0x082eb60e, 0x082ec204, 0x082f3108, 0x08308ad0, 0x0833f324, 0x0833fa28, 0x08357fac, 0x0835be7c, 0x08361df4, 0x0836248c, 0x083652c8.
- Explicit ruling owed on 0x082eb4f2 (corpus-a comparable 0, pre-existing; §2 Batch D) and on 0x081e31bc (daemon first-touch artefact; warm-up procedure must be part of its validation protocol).

**Decision owed before R1 closes — 0x082d4b00** (commit `c5dfa9c30` on `oc-p1c`, separately revertible): accept on corpus-b evidence + candidate-independent corpus-a skip proof, or revert. It is in no cleared set until that decision lands.

**Explicitly NOT in the population** (stock/asm standing, named so nothing clears by implication): the 16 PULLED — 0x081cc2ac, 0x081d014c, 0x081d9e5c, 0x081dec34, 0x081df6e0, 0x08226c14, 0x0823ca1c, 0x0823cce8, 0x0825d514, 0x082827a8, 0x082d901c, 0x082deafc, 0x082dec90, 0x08309870, 0x0833b188, 0x08361c0c. Plus the Phase-2 queue (2,029 new static candidates + 122 UNKNOWN) — unconfirmed, unvalidated, untouched.

**JV3 consequence:** JV3's candidate (189 placed, 76 NX-convicted) stays unpublished. Of its 76 convicted, OC's Phase 1 population covers the records listed above; any JV3 rebuild draws only on R1-validated fixes, excludes every PULLED record and 0x081d9e5c from placement, and re-runs the package legs. The rebuild itself is the parent's sequencing, after R1.

## §6 NR role-adoption fix — integration route statement

Facts (JV3 §5, branch `jv3`; NR on branch `nr-fix`, tip `fe177ca0d`): both NR units (0x081fa540, span 136 B; 0x081fab14, span 756 B) are promoted entries whose build inputs are the shared cluster assembly `decomp/src/app/cluster_081f8000.S` (via modules.json). Their cherry-picked C forms compile to 220 B vs the 136 B span and 1,200 B vs the 756 B span, and a segment built WITH the C sources cherry-picked still reproduces the standing OFF bytes — the cluster .S wins as build input, so the fix never reaches the build. The fix itself: one added test per unit at its finalisation boundary (adopted 0x40 ∧ AWS link byte at 0x14241944 ≠ 0x40 skips the finalising side effects); directed scenario differential passed at NR time.

Route, reconciled with OA (`RESULTS-OA.md`, branch `oa`): OA's entry-thunk route is proven in principle (286 of 330 placement refusals rescuable in principle, 278 after the .bss exclusion), but its proven in-segment caves total 10,827 B with the largest single cave at 764 B — smaller than 0x081fab14's 1,200 B C form. The erased-flash Tier-2 home could hold it but extends the segment and its loader leg is unproven (emulator probe pending). Therefore:
- **Primary route: realise the fix in the cluster .S byte-form source** (the artefact the build actually consumes), then re-run NR's scenario differential against the rebuilt segment. This needs no cave, no segment extension, no thunk.
- The OA cave/thunk route is **blocked on cave geometry for 0x081fab14** unless its C form shrinks below 764 B; it remains available for 0x081fa540 (220 B) if the .S route proves unworkable, and the Tier-2 segment-extension route stays unproven and is not recommended as the primary path.
- OC Phase 1 did not touch the cluster units (outside its convicted population); this statement is coordination, not a claim of work done. The programme divergence list still holds exactly one deliberate divergence (this fix), staged as source only, in no package.

## §7 NY overlap flag

OC changed C-twin and Rust sources for 60 records (+1 blocker commit). NY's recipe measurements (snapshot-6 population) on those records predate the fixes and will move; the counts most affected are exactly the truncated-body counts NX §1.5 already flagged as findings (0x081d1738, 0x082131d4). OC changed nothing about recipes, flags, or NY's files. NY should re-measure the 60 from their batch branches when it integrates them; before-numbers for those records are not comparable to after-numbers.

## §8 What did not run / residues

- Phase 2 dynamic confirmation: not run (by charter — census only). 2,029 + 122 queued by name in `phase2-census.csv`.
- Ledger integration: `decomp/ledger.json` untouched by every OC branch (children were barred from it). The parent integrates the 60 fixes' standings via the standard payload route when R1 validates them; until then the ledger still shows the pre-fix standings and the batch RESULTS files are the record of truth for OC's work.
- fn_diff exposes no per-block counts; batch reports quote full cases/comparable/divergent/joint_fail per corpus instead of fabricating block numbers. Corpus-a formed block figures appear only where the batch report recorded them (Batch A).
- Nothing flashed. v5 byte-frozen. JV3 unpublished.
