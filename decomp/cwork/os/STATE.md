# Task OS — state (coordinator)
Phase 1 in progress. Mirror patch committed: os-work 3c4cef5b2
(ae2_probe.py _run_vma chook: classify out-of-span arrival by
last executed insn; non-call executes from image, call abstracts).
Worktrees: os-wt (patched), os-old-wt (a0f239b24, old mirror).
Binaries: composed 44506103 (nxoa-daemon-src), OC 32ef6f1f
(oc-wt), incumbent Blood 49a1eb8e (oh-wt target-blood), OJ
3244bc5e (ok-wt target-blood).
Workers: A admission-sample agreement; B exemplars+clean;
C broader sample + blast radius; D admission matrix + (iv).

A DONE: admission sample 8/8 agree (repaired mirror x composed
and x OC daemon); 0x081cb500 py==rs FAIL tuple identical.
Old-mirror control 6/8: OK mismatch reproduced exactly + extra
detail-only mismatch 0x081cb512 (skip counts 126/2 vs 112/16),
also fixed by repair. NOTE: worker A copied sample .c sources
into os-wt/os-old-wt (untracked) — exclude from commits.

D DONE: admission matrix — repaired mirror: OJ ADMITTED 36/0,
composed ADMITTED 36/0, incumbent Blood REJECTED at 0x081cb500
(py FAIL/rs PASS, exact inverse of OK), prod Rust v2 REJECTED
same text. Old mirror: OJ rejected (OK reproduced), incumbent
ADMITTED. OC-daemon gv_admit died 3x mid-job (box OOM; no parity
mismatch in completed records) — admissibility OPEN via that
route; agreement itself proven by A run 2 (8/8 vs OC daemon).
Coordinator to retry OC gv_admit once B/C land.
(iv) DONE: cache key (md5,hostsig) only — mirror not in key,
repair invalidates nothing. Blood incumbent cached admission
(oh-wt, current hostsig ce3fd053) survives. Prod Rust v2 entry
already stale-hostsig (c9b9d560) — does not serve from cache
today regardless. Rotation post-repair: fresh gate rejects
both incumbents at 0x081cb500, resolver raises, no fallback.

B DONE: clean 12/12 perfect agreement (counts == OC-P0 leg 3).
Fixed twins (p1a/p1c): both modes pass, jf 0. Unfixed exemplars:
modes agree in-tree; tallies differ from OC-P0 by tree case
generation (fixed-tree runs reproduce 37/45 — steering drift,
mode-symmetric, explained). 0x082827a8: tally DISAGREEMENT —
PY comparable collapses (6/79 a, 16/136 b), RS jf 79/35.
COORDINATOR DIAGNOSIS: tail chain ends bx ip -> 0x04000379
(RAM-resident code, seeded garbage in BOTH engines; identical-
input probe: mirror AND daemon both fault UC_ERR_INSN_INVALID).
No verdict flip (IDENTICAL both modes/trees, div 0 in PY;
comparable subset joint-fails in both). Class = OC's pre-named
RAM-callee pull class (RAM-dump runner is the named unblock).
Old mirror "agreed" only by abstracting the tail (the convicted
blindness). Recorded as named-surface exception in RESULTS-OS,
NOT counted as tally agreement. Coordinator retrying OC
gv_admit (D's open item) in background.

Coordinator OC gv_admit retry: parity records 1-6 printed ok
(incl. 0x081cb500) before box OOM killed the pipeline (6 OOM
kills in session). Leg-1 parity for OC daemon established 8/8
by A run 2 (direct comparison) + 6/8 by gv_admit itself. Full-
gate completion for the OC binary = environment-blocked only;
OC daemon is not the adoption candidate (OJ Blood is, ADMITTED
in D). Will retry once more after C lands, else close as named
open item. Waiting on C (broader sample + flip list).

C DONE: broader sample 16/16 EXACT agreement. Flip list 31
entries, 0 unexplained. formed_failprobe 16 -> 0 mismatches
(composition shift: 0x081d47cc/0x081e1c54 originals no longer
complete the probe case under tail execution; backfilled,
36 comparisons stand). formed_parity common prefix: 0x081e54ec
70 -> 0 (repair fixes agreement); 0x081d47cc 40 -> 175 and
0x081e1c54 69 -> 280 "worse". COORDINATOR DIAGNOSIS (probe-
proven): both records' stock legs tail-chain into seeded RAM
garbage (e.g. PC=0x04003a70, wild write fault). On identical
clean-state inputs py == rs EXACTLY (skip, same fault text).
In formed_parity's long batches the DAEMON's pooled instances
leak state across cases (case 29: skip first-in-process ->
pass after cases 0..28, same process) — daemon verdicts on
garbage-executing cases are batch-history-dependent; the
mirror (fresh Uc per run) is deterministic. Same mechanism
covers 0x082827a8's fn_diff tally gap. Cover surface anchors
to verify_band._run_cov (separate twin, not _run_vma);
21/21 verdicts identical, no flips.
PHASE 1 VERDICT (coordinator): GREEN with named exceptions
E1 (0x082827a8 tallies) + E2 (formed_parity batch tallies on
the two records) — both one mechanism, both documented;
no unexplained flip anywhere; admission gate fully proven.
Proceeding to RESULTS-OS Phase 1 commit, then Phase 2.
