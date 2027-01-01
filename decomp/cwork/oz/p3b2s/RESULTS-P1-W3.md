# RESULTS-P1-W3 — Task PR-P1-W3: R3 reproduction on the NEW production gate binary

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`.

## HEADLINE: fault class reproduces FULLY on the new binary for every adjudicated record — 18/18 still FAIL with numbers identical to the PQ-era run; the 2 R2 timeout records clear (complete legs, PASS). Count over the 20: 18 reproduce / 2 do not (both were never adjudications)

New production binary for every verdict below: md5
**04d1e0385d22b83848f9284b2d49307e**, verified before the
first gate and re-verified after the last gate (both
checks: oz-wt pin path and the main checkout path, both
04d1e0385d22b83848f9284b2d49307e). No verdict came from
oz-wt's old in-worktree pin 32ef6f1f67b95a773cbee8759916a6a1.
Control first: 0x0834615c fn_diff **IDENTICAL, comparable
97**, joint 0 on the new binary (`bfndiff-pz-control.json`)
— control passed before any flipped record ran.
Standard: exact-hold (comparable >= baseline, 0 failures,
full block coverage, tier == baseline) AND fn_diff
IDENTICAL with joint_fail(a+b)==0; per-leg cap 1,200 s;
recipe_env exactly as W1B passed it. Instrument: fixed —
`oa_fn_diff.py` on disk still carries the bdcb04e42
NY_C_OPT/NY_C_EXTRA pop (lines 49–50), and
`blob_fn_diff.py` carries the same pop (lines 24–25).
No population files, ledger, or build inputs touched.

## 1. How the binary was established (adaptation, recorded exactly)

The p3b2s drivers hard-code oz-wt-relative resolution:
every tool resolves the daemon through oz-wt's own
`tools/gl/ae2run_host.ensure_binary()`, whose V2 pin is
oz-wt's `target-v2/release/ae2run` — still the OLD pin
32ef6f1f… from the W0 cherry-picks. Minimal adaptation:
that pin path (gitignored, untracked) is now a **symlink
to the main checkout's production pin**
`/home/hatch/workspace/airreps/fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run`,
and its `.hostsig.json` a symlink to the production
stamp beside it. The old oz-wt binary + stamp are
preserved at `~/workspace/airreps/oz-w3-scratch/ae2run-oz-old-32ef6f1f67b95a773cbee8759916a6a1`
(md5 verified 32ef6f1f…). Fresh admission was then run
in oz-wt under the standing procedure
(`ae2run_host.admit()` on the resolved V2 pin):
**ADMIT True**, and oz-wt's `admitted.json` now records
md5 04d1e0385d22b83848f9284b2d49307e under hostsig
45258db9ba7a15ef (2027-01-01T22:37:00+0000);
`ensure_binary()` in oz-wt returns the pin path serving
04d1e038…. No `AE2RUN_DAEMON` override, no
`AE2RUN_BIN`, no scratch pin: every leg ran through the
resolver's default route. `fork-rewrite` ensure was
independently re-verified to serve 04d1e038… (PZ §7
route). Drivers: W1B's `regate_build_rustfix.py` /
`regate190_rust.py` copied to `regate_build_pz.py` /
`regate190_pz.py`, differing only in the pin assert
(04d1e038…), the recorded daemon_md5, and the account
names (`regate-pz-*`, `rec190-pz-*` and their gate /
fn_diff artefacts). A mid-batch runtime restart killed
the first set-(c) driver after 9 accounts; it was
relaunched under batch-run and skip-done resumed the
remaining 4 cleanly; the pin md5 was re-verified at
the relaunch (04d1e038…) as well as after the last gate.

## 2. Set (b) 7 — build-form (regate_build_pz.py; also discharges R1)

Format: W1B PQ-era (binary 32ef6f1f…) || NEW binary
(04d1e038…). gate comparable/baseline, failures, blocks
covered/total, tier, exact-hold; fn_diff verdict,
comparable, divergent, joint_fail(a+b).

- 0x081cd37e: PQ FAIL | gate 32/35 fail 3 blocks 4/7 tier FAIL exact False | fn_diff DIVERGENT comp 97 div 7 joint 0 || NEW FAIL | gate 32/35 fail 3 blocks 4/7 tier FAIL exact False | fn_diff DIVERGENT comp 97 div 7 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x7, Rust leg fail x7 [`r0 differs`].
- 0x081d4440: PQ FAIL | gate 2/122 fail 0 blocks 7/13 tier FAIL exact False | fn_diff DIVERGENT comp 252 div 124 joint 0 || NEW FAIL | gate 2/122 fail 0 blocks 7/13 tier FAIL exact False | fn_diff DIVERGENT comp 252 div 124 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x124, Rust leg nonreturn x105 [`did not return (instruction cap or wild branch)`], absent x19.
- 0x0825ef5c: PQ FAIL | gate 1/113 fail 0 blocks 3/4 tier FAIL exact False | fn_diff DIVERGENT comp 243 div 116 joint 0 || NEW FAIL | gate 1/113 fail 0 blocks 3/4 tier FAIL exact False | fn_diff DIVERGENT comp 243 div 116 joint 0 || NO FLIP — reproduces, identical numbers. **R1 discharged**: both legs complete this run (W1B's rustfix re-run had timed out on both legs). Signature: C leg pass x116, Rust leg nonreturn x106 [`fault: Unhandled CPU exception (UC_ERR_EXCEPTION)`], absent x10.
- 0x0826c8e8: PQ FAIL | gate 95/97 fail 1 blocks 4/6 tier FAIL exact False | fn_diff DIVERGENT comp 232 div 2 joint 0 || NEW FAIL | gate 95/97 fail 1 blocks 4/6 tier FAIL exact False | fn_diff DIVERGENT comp 232 div 2 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x2, Rust leg fail x1 [`r0 differs`], absent x1.
- 0x0828d694: PQ FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 || NEW FAIL | gate 0/35 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x39, Rust leg nonreturn x39 [`fault: Invalid instruction (UC_ERR_INSN_INVALID)`].
- 0x0828e328: PQ FAIL | gate 0/103 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 336 div 107 joint 0 || NEW FAIL | gate 0/103 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 336 div 107 joint 0 || NO FLIP — reproduces, identical numbers. **R1 discharged**: fn_diff leg complete this run (W1B's rustfix fn_diff leg was killed mid-run). Signature: C leg pass x107, Rust leg nonreturn x107 [`fault: Invalid instruction (UC_ERR_INSN_INVALID)`].
- 0x082de898: PQ FAIL | gate 0/28 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 117 div 32 joint 0 || NEW FAIL | gate 0/28 fail 0 blocks 0/1 tier FAIL exact False | fn_diff DIVERGENT comp 117 div 32 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x32, Rust leg nonreturn x32 [`fault: Invalid instruction (UC_ERR_INSN_INVALID)`].

Set (b): **7/7 reproduce.**

## 3. Set (c) 11 complete FAILs — recovery form (regate190_pz.py)

- 0x081fea6c: PQ FAIL | gate 103/108 fail 1 blocks 7/14 tier FAIL exact False | fn_diff DIVERGENT comp 238 div 5 joint 0 || NEW FAIL | gate 103/108 fail 1 blocks 7/14 tier FAIL exact False | fn_diff DIVERGENT comp 238 div 5 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x5, Rust leg absent x4, fail x1 [`r0 differs`].
- 0x082603a0: PQ FAIL | gate 0/103 fail 0 blocks 0/3 tier FAIL exact False | fn_diff DIVERGENT comp 336 div 107 joint 0 || NEW FAIL | gate 0/103 fail 0 blocks 0/3 tier FAIL exact False | fn_diff DIVERGENT comp 336 div 107 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x107, Rust leg nonreturn x107 [`did not return (instruction cap or wild branch)`].
- 0x0822ba44: PQ FAIL | gate 0/113 fail 0 blocks 0/9 tier FAIL exact False | fn_diff DIVERGENT comp 346 div 117 joint 0 || NEW FAIL | gate 0/113 fail 0 blocks 0/9 tier FAIL exact False | fn_diff DIVERGENT comp 346 div 117 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x117, Rust leg nonreturn x107 [`did not return (instruction cap or wild branch)`], absent x10.
- 0x082a0d20: PQ FAIL | gate 37/40 fail 1 blocks 3/9 tier FAIL exact False | fn_diff DIVERGENT comp 101 div 3 joint 0 || NEW FAIL | gate 37/40 fail 1 blocks 3/9 tier FAIL exact False | fn_diff DIVERGENT comp 101 div 3 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x3, Rust leg absent x2, fail x1 [`memory writes differ (['win_00000000'])`].
- 0x081ce5f4: PQ FAIL | gate 103/104 fail 1 blocks 3/4 tier FAIL exact False | fn_diff DIVERGENT comp 234 div 1 joint 0 || NEW FAIL | gate 103/104 fail 1 blocks 3/4 tier FAIL exact False | fn_diff DIVERGENT comp 234 div 1 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x1, Rust leg fail x1 [`r0 differs`].
- 0x08255fd8: PQ FAIL | gate 0/87 fail 0 blocks 0/5 tier FAIL exact False | fn_diff DIVERGENT comp 301 div 91 joint 0 || NEW FAIL | gate 0/87 fail 0 blocks 0/5 tier FAIL exact False | fn_diff DIVERGENT comp 301 div 91 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x91, Rust leg nonreturn x83 [`did not return (instruction cap or wild branch)`], absent x8.
- 0x081d5cf0: PQ FAIL | gate 53/56 fail 1 blocks 2/5 tier FAIL exact False | fn_diff DIVERGENT comp 118 div 3 joint 0 || NEW FAIL | gate 53/56 fail 1 blocks 2/5 tier FAIL exact False | fn_diff DIVERGENT comp 118 div 3 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x3, Rust leg absent x2, fail x1 [`r0 differs`].
- 0x082156e4: PQ FAIL | gate 81/82 fail 1 blocks 2/6 tier FAIL exact False | fn_diff DIVERGENT comp 212 div 1 joint 0 || NEW FAIL | gate 81/82 fail 1 blocks 2/6 tier FAIL exact False | fn_diff DIVERGENT comp 212 div 1 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x1, Rust leg fail x1 [`memory writes differ (['win_00000000', 'page_06078000'])`].
- 0x08257b20: PQ FAIL | gate 79/83 fail 1 blocks 4/8 tier FAIL exact False | fn_diff DIVERGENT comp 212 div 4 joint 0 || NEW FAIL | gate 79/83 fail 1 blocks 4/8 tier FAIL exact False | fn_diff DIVERGENT comp 212 div 4 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x4, Rust leg absent x3, fail x1 [`r0 differs`].
- 0x081e7abc: PQ FAIL | gate 62/63 fail 1 blocks 9/10 tier FAIL exact False | fn_diff DIVERGENT comp 125 div 1 joint 0 || NEW FAIL | gate 62/63 fail 1 blocks 9/10 tier FAIL exact False | fn_diff DIVERGENT comp 125 div 1 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x1, Rust leg fail x1 [`r0 differs`].
- 0x082d5f30: PQ FAIL | gate 0/35 fail 0 blocks 0/8 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 || NEW FAIL | gate 0/35 fail 0 blocks 0/8 tier FAIL exact False | fn_diff DIVERGENT comp 132 div 39 joint 0 || NO FLIP — reproduces, identical numbers. Signature: C leg pass x39, Rust leg nonreturn x39 [`fault: Invalid instruction (UC_ERR_INSN_INVALID)`].

Set (c): **11/11 reproduce.**

## 4. R2 timeouts — full-record re-runs (regate190_pz.py)

- 0x081cebb4: PQ INCOMPLETE (both legs hit the 1,200 s cap, rc -1; no adjudication) || NEW **PASS** | gate 79/79 fail 0 blocks 4/4 tier C-semantic exact True | fn_diff IDENTICAL comp 209 div None joint 0 || FLIP vs the W1B timeout label — with complete legs the record passes at exactly its outgoing-daemon numbers (79/79, comp 209). Its W1B FAIL was a timeout artefact, not the fault class.
- 0x08274d3c: PQ INCOMPLETE (gate leg complete PASS 113/113; fn_diff leg hit the cap, rc -1, no output) || NEW **PASS** | gate 113/113 fail 0 blocks 10/10 tier C-semantic exact True | fn_diff IDENTICAL comp 243 div None joint 0 || FLIP vs the W1B incomplete label — fn_diff leg complete this run, IDENTICAL at its outgoing comparable 243. Not the fault class.

R2: **2/2 discharged, both PASS.** R1 (§2) also
discharged in full.

## 5. Ruling

The candidate-leg fault class (Rust leg faulting /
non-returning / under-covering against a passing C leg)
**reproduces on the new production binary
04d1e0385d22b83848f9284b2d49307e**: all 18 records that
carried complete FAIL adjudications on the PQ-era binary
FAIL again, every one with identical gate comparable /
failures / blocks / tier and identical fn_diff
comparable / divergent counts, joint_fail 0 throughout.
No root-cause is adjudicated here (per charter); the
per-record raw signatures are captured in §2–§3 from
the `-pz` accounts. The only flips in the batch are
the 2 R2 records, which were never adjudications —
their timeouts do not reproduce and both PASS complete.

Accounts: `regate-pz-<tag>.json` x7,
`rec190-pz-<tag>.json` x13, plus their `bgate-pz-*`,
`bfndiff-pz-*`, `recgate-pz-*`, `recfndiff-pz-*`
artefacts and `bfndiff-pz-control.json`, all in
`decomp/cwork/oz/p3b2s/`. No W1B account overwritten.

Token-savers: rtk 15 calls, ctx 0 calls
