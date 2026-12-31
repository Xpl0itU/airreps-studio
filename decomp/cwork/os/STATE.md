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

PHASE 2 START: cherry-picked ok-adopt 38fd4b4a4 (476095fd9)
but its main.blood (a17d337c) LACKS the OJ tail-exec hunks —
OK's commit was content-wrong (its worktree check verified
oj-wt's file, not the committed one). Corrected: main.blood
now = oj-blood-candaddr's committed source, md5 840c6bb6 =
OJ's built source (oj-wt agrees). Build.sh pin 3244bc5e in
place. Fail-closed note: the stale copy would have failed
the pin check at build time.

PHASE 2 WORKER E START (2026-12-31): tree verified — branch
os-work HEAD 48e27b562, main.blood md5 840c6bb6 (OJ built
source), build.sh pin 3244bc5e, OJ binary 3244bc5e/1,996,480 B
in ok-wt. os-wt crate fresh: no target-blood, no admitted.json.
Vendored Unicorn seeded from oh-wt harvest (hashes match
build.sh pins a331cde7/0e029d5c/96824a90; build.sh re-verifies).
Step 1 build running.

WORKER E: BLOCKED at Step 1. build.sh REFUSED its output:
built 49a1eb8e (pristine) vs pin 3244bc5e — not installed,
nothing admitted, no target-blood/admitted.json in os-wt.
Root cause: the Phase 2 correction commit is STILL wrong.
os-wt main.blood 840c6bb6 = PRISTINE OH source (0 cand_addr
refs); oj-blood-candaddr never committed the patched source
as main.blood (patch file only). OJ's built source =
oj-scratch/verify/main.blood md5 a17d337c. Proof in /tmp:
applying blood-candaddr.patch to current main.blood yields
a17d337c exactly. FIX (coordinator): set main.blood to
a17d337c source, re-dispatch E from Step 1. Deliverables:
os/E/SUMMARY-E.md, os/E/PHASE2-RECORD.md, os/E/build.log.

E BLOCKED at build: 840c6bb6 source builds 49a1eb8e — it is
the PRISTINE OH source; the coordinator's "correction" was
itself wrong and the ok-adopt commit (a17d337c) was right.
Fixed: OJ patch (oj-blood-candaddr:decomp/cwork/oj/
blood-candaddr.patch) applied to pristine source ->
main.blood a17d337c, 13 cand_addr refs, COMMITTED BLOB md5
verified = a17d337c. Re-dispatching E from Step 1.

WORKER E2 START (2026-12-31): corrected tree verified — HEAD
1d942fd00, main.blood md5 a17d337c (13 cand_addr), build.sh pin
3244bc5e, OJ binary 3244bc5e/1,996,480 B in ok-wt, os-wt fresh
(no target-blood, no stamp, no admitted.json). Step 1 build running.

E2 STEP 1 DONE: build.sh exit 0 (42.4 s), installed binary md5
3244bc5e, 1,996,480 B, cmp CLEAN vs OJ binary in ok-wt, stamp v2
hostsig ce3fd0536697590d. Step 2 admission next.

E2 STEP 2 DONE: fresh-process ensure_binary() ADMITTED + served
os-wt target-blood binary md5 3244bc5e, hostsig ce3fd0536697590d,
588.4 s cold (gv_admit inside; load avg ~5). admitted.json: absent
before -> one entry (3244bc5e, ce3fd053, v2, 2026-12-31T16:08:08Z).
Step 3 proofs running.

E2 PROOFS: (a) PASS warm serve 0.019 s md5 3244bc5e + run_case_rs
smoke 0x0828e88e pass. (b) PASS fn_diff 0x0834615c IDENTICAL [a:35]
via production resolver (no pin; brief's AE2RUN_CHAIN=0 note =
Python GT mode, not the daemon path — deviation recorded in E2
summary). (c) PASS NZ nz5 5/5 raw-identical, RESULT: ALL EQUAL vs
composed Rust 44506103 (OH figure identical). (d) shadow running.

E2 PROOF (d) PASS: fresh shadow 94/94 ALL EQUAL (compare exit 0,
0 DIFF; llvm-nm-23 shim on PATH for both sides, probe jobs equal).
(e) relocated gates running.

E2 PROOF (e) PASS: OJ conviction-leg config (oa-wt manifest/driver,
daemon=os-wt production binary via AE2RUN_BIN, outputs in E2/gates):
validated 4/4 pass at OJ tallies; convicted 0x0821283c FAIL 79/24
and 0x08298d18 FAIL 0/18, §3 details exact; control IDENTICAL.
First attempt with nxoa-wt as WT used OI fixed twins (all pass,
= OJ's gates-nxoifix leg) — recorded, not counted. nxoa-wt/oa-wt
tracked files clean. (f) self-heal running.

E2 COMPLETE: ADOPTED. Build byte-identical (cmp clean vs OJ),
admission ADMITTED (parity 8/8, fail probe 36/0), proofs
(a)-(f) all PASS incl. shadow 94/94 ALL EQUAL, convicted
0x0821283c FAIL 79/24 + 0x08298d18 FAIL 0/18 through the
production daemon, self-heal 179.4 s re-serving 3244bc5e.
Deliverables: os/E2/SUMMARY-E2.md, os/E2/PHASE2-RECORD.md.
Not committed/pushed.

E2 DONE: ADOPTED. Build 3244bc5e byte-identical to OJ's;
admission ADMITTED (parity 8/8, fail probe 36/0); proofs
(a)-(f) all PASS (control IDENTICAL; NZ 5/5 ALL EQUAL;
shadow 94/94; relocated: 4 validated pass, 0x0821283c FAIL
79/24 + 0x08298d18 FAIL 0/18 at NXOA tallies; self-heal
179.4 s byte-identical). Phase 2 record folded into
RESULTS-OS.md. Landing to origin/main.
