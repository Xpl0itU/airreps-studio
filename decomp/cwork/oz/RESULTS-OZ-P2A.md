# RESULTS-OZ-P2A — Task OZ Phase 2-A: OY RAM-model re-gates

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion`.
Tooling consumed as-is from OY (no rebuild, no fork):
`oy-wt/decomp/cwork/oy/ram_model.py` + `ram_gate.py`
(scatter-load RAM overlay over `fn_diff_test`, corpora a+b,
production Blood daemon pin md5
`3244bc5e4d067de62ddc5fd1552c4347`, oz-wt's own copy).
`ram_model.py` self-check re-run here: pool check OK (6 copy +
6 zero triples in the reset literal pool), RAM memcpy at
0x04000379 byte-exact on 5 cases, r0 = dst+n convention.
Evidence: `decomp/cwork/oz/p2a/` (`gate-*.json/.log` per run,
`oagate-*.log`, `directed-*.log`, `ram_oa_gate.py` — a thin
wrapper that rebinds the relocated gate's own run_case to the
same overlay merge, no gate fork). Ledger untouched.

## 1. Control (tooling reproduces a standing verdict)

0x081cd36a (P1-G FIXED, sources standing in oz-wt):
baseline IDENTICAL comparable 97 (a 35/0/0, b 62/0/0),
model IDENTICAL 97 (a 35/0/0, b 62/0/0) — exactly the P1-G
standing verdict (fn_diff IDENTICAL, joint_fail 0). The
wrapper is inert where no RAM code is reached and the daemon
is healthy. PASS.

## 2. (a) The two P1-G pulls — fixes restored, re-gated

Fix sources restored by path from the audited commits
(fcd2526 + 4a4ad74) and verified byte-identical to those
texts (`git diff 4a4ad74 -- <4 paths>` empty); committed
573c15b28 before gating. Asm re-audit: P1-G's CLEAN verdict
stands unchanged because the restored sources are the
audited bytes themselves.

| Record | fn_diff seeded → RAM model | Relocated gate (RAM model) | Directed | Disposition |
|---|---|---|---|---|
| 0x081ce4d0 | 7 (a4+b3) → **97 (a 35, b 62), IDENTICAL, div 0, joint 0** | comparable **35** (= ledger baseline 35), failures 0, blocks 1/1, verdict C-semantic = tier → **exact-hold met** (seeded relocated run in P1-G formed only 4) | PASS 2/2 both legs (re-run, `directed-081ce4d0-postfix.log`) | **FIXED** — every acceptance leg now passes; restored sources stay standing (573c15b28) |
| 0x081cee80 | 3 (a1+b2) → **3 (a1+b2), IDENTICAL, div 0, joint 0** | comparable **1** (< baseline 35), failures 0, blocks 1/1 | PASS 2/2 both legs (re-run) | **STAYS PULLED** — exact-hold comparable leg still unprovable; sources reverted to stock standing (fc556c114), fix transcription preserved in 573c15b28 |

0x081cee80 minimized reason (new, replaces the P1-G §8
RAM-veneer guess): its tail target 0x081CEE50 is a
flash-resident unbounded table walk over the pointer word at
0x142094D0 (index loop, no veneer/RAM callee on the path —
disassembly in this run). Under both seeded and RAM-model
modes the stock leg itself "did not return (instruction cap
or wild branch)" on 34/35 corpus-a cases (diag run,
`oz-scratch/p2a/diag_cee80.py` output quoted in the run
notes): the formed corpora do not terminate the table within
cap, both legs identically. Class: still-testability
(formed-data termination), not RAM-callee. The RAM model
correctly does not move it.

## 3. (b) Block-6 ram-callee records (9, from the measured CSV)

Standing oz-wt sources, `ram_gate` baseline → model.
Tally per corpus a/b: comparable/divergent/joint_fail.

| Record | Baseline (seeded) | RAM model | Disposition |
|---|---|---|---|
| 0x0823ca1c | 9 (5/0/4 · 4/0/3) | **234 (104/0/0 · 130/0/0) IDENTICAL** | **FIXED-population** — unblocked, gate-proven, no source fix needed (twins already faithful). Gate-invisibility note from OY-B stands: the OC fix passes identically too, the gate cannot distinguish them here |
| 0x0825d514 | 9 (5/0/4 · 4/0/3) | **233 (103/0/0 · 130/0/0) IDENTICAL** | **FIXED-population** — same as above |
| 0x0823cce8 | 10 (6/0/1 · 4/0/0) | 237 (107/0/1 · 130/0/0) IDENTICAL headline | **Validated-with-residue** — 1 joint-fail case (corpus a) keeps it off the clean FIXED line; matches OY-B's tally and verdict exactly. Its three F21 flash-tail transcriptions remain gate-invisible (OY-B residue) |
| 0x082827a8 | 22 (6/0/4 · 16/0/14) | 20 (7/0/6 · 13/0/12) | **FAIL, cases formed — twin defect.** Comparable stays 20/215 in both modes (residue is a seeded *data* word feeding the memcpy length, not RAM code, per OY-B). On the comparable set the standing twins joint-fail 18/20; OY-B proved the OC fix exact (0/0) on the same set. No fix applied in this step (per charter) |
| 0x082d901c | 4, DIVERGENT | 92 (29 div · 63 div), DIVERGENT | **FAIL, cases formed — port defect.** Minimized repro: corpus-a `all-zero` (and every other case): C leg pass, Rust leg fail "r0 differs". The RAM blocker was masking a Rust-port defect in the oz-wt standing source; OY-B validated the OC fix text in scratch, it is not landed here. No fix in this step |
| 0x082deafc | 2, DIVERGENT | 84 (29 div · 55 div), DIVERGENT | **FAIL, cases formed — port defect.** Same minimized shape as 0x082d901c (C pass / R fail "r0 differs", corpus-a all-zero). No fix in this step |
| 0x082dec90 | baseline leg not completed here (batch SIGTERM-killed twice; OY-B's seeded baseline wedged >31 min daemon-CPU and was killed — the seeded artefact there stands as the baseline) | 84 (29/0/29 · 55/0/55) IDENTICAL headline, joint_fail = comparable | **FAIL, cases formed — twin defect.** Standing twins convicted on every comparable case (both legs fail vs stock); OY-B validated the re-applied OC fix (0/0) under the same model. No fix in this step |
| 0x0833b188 | 4 (1/0/0 · 3/0/2) | 97 (35/0/34 · 62/0/61) | **FAIL, cases formed — twin defect.** Standing twins joint-fail 95/97; OY-B validated the OC fix (arg5 forwarding + RAM tail) under the model. No fix in this step |
| 0x08309870 | 5 (1/0/0 · 4/0/4) | 97 (35/0/35 · 62/0/62) | **FAIL, cases formed — twin defect.** Standing twins (return a0) joint-fail every comparable case; the faithful form is OY-B's new C+Rust transfer to `ext_14201e24`, not landed here. No fix in this step |

Cross-check: every model tally above reproduces OY-B's
same-daemon tallies for the corresponding standing sources
(where OY-B ran the oc branches) — the two source trees agree
on 8/9; the exception is the failure *shape* of
0x082d901c / 0x082deafc (joint-fail on oc branches vs
C-pass/R-divergent here), i.e. oz-wt's C twins for those two
are already faithful and only the Rust ports are convicted.

## 4. Formed-state records (8) — leg landed, already re-gated by OY

OY's formed-state leg DID land (`oy_fndiff.py`,
derived-constraint seeding `{0x081E4F7A: [0]}`), so these are
in scope — and OY-A/OY-B already re-gated all 8 under it.
Not re-run here (no new evidence would result); dispositions
carried from RESULTS-OY-A/B:

- Validated: 0x081d014c (IDENTICAL 97/97), 0x082aeb40
  (IDENTICAL 210/210, after the stale lz-cache C twin is
  pointed at OI's fixed C), 0x08294340 (RAM model, 205
  comparable, 0/0 — also §3-adjacent).
- Coverage completed: 0x081e6128 (234 comparable, joint 0;
  relocated-gate leg still owed before an integrated claim).
- Unblocked, standing twins convicted, fixes transcribed
  and ready to gate: 0x081cc2ac, 0x081df6e0 (233 comparable,
  joint_fail = comparable).
- Still blocked with minimized non-handler reasons:
  0x082d4b00 (0x082ABC2C veneer chain faults first),
  0x08361c0c (0x0835EE90 globals walk leaves the formed
  windows).

## 5. Summary

- (a): 1 FIXED (0x081ce4d0, all legs), 1 stays PULLED
  (0x081cee80, reason re-minimized to formed-data
  termination, not RAM).
- (b): 2 FIXED-population, 1 validated-with-residue,
  6 FAIL-with-cases-formed (1 twin-defect-with-residue,
  5 convicted standing twins; 2 of the 5 are Rust-port-only
  convictions). All fixes for the convicted set exist in
  OC/OY-B artefacts; landing them is a follow-on step, not
  this one.
- (4): formed-state leg landed; all 8 records carry OY
  dispositions (§4), none left unnamed.
- Commits on oz-expansion: 573c15b28 (fix restore),
  fc556c114 (cee80 revert-to-standing), this report +
  p2a/ evidence. Ledger untouched. Nothing flashed,
  nothing published.

Token-savers: rtk 12 calls, ctx 0 calls
