# RESULTS-PU-P2-W3 — Phase 2 item 3: tail-target callee declaration

Answer first: the declaration change is proven verdict-neutral
on the fixed control sample and exonerated on the 0x081cc2ac
formed matrix; it is LANDED on origin/main @ 19162d99c
(cherry-pick of 7713ef0fb, ft_formed.py blob md5
4c26c3dcd117f784b9772f5a6a7618c5, verified by content after
push). Record 0x081cc2ac itself is NOT validated at the
landing standard on any Rust-daemon build — divergent-clean
on all 233 comparable formed cases, joint-fail on all 233.
PH's near-clean formed profile for it was an artefact of the
retired daemon port's binary; that cell is unrecoverable.

Nothing flashed, nothing published, no ledger changes, no
candidate bytes changed.

## 1. The change

Commit 7713ef0fb (branch pu-p2-item3), decomp/cwork/tools/
ft_formed.py +68/−8, choice (i): `_callees_for` (which feeds
run_case/_run_cases `callees=` and the _joint_case getter
model) now unions B-immediate tail-exit targets with the
BL/BLX callees it already collected. Exit tails are
distinguished by ARM_INS_B + immediate operand + target
outside [addr, addr+len(orig)), same in-block guard as
calls; internal branches are never declared; BX and
fallthrough stay undeclared.

## 2. Verdict-delta control (BEFORE/AFTER, complete pre-pause)

Fixed sample, 15 records, fn_diff --corpora a,b, full re-run
on both sides (not a merge). AFTER result: 13 IDENTICAL,
exact-matching BEFORE. Two non-identical records:

- 0x08309870 DIVERGENT on both sides — delta ADJUDICATED
  out-of-class. Its declaration is [] before and after (its
  exit is `bx ip` to RAM-resident 0x14201e24, the
  register-indirect class the change does not declare).
  The only control record whose declaration changed is
  0x081cc2ac (+8 tail targets: 0x81cb310, 0x81cb510,
  0x81cb558, 0x81cb580, 0x81cb598, 0x81cb5b0, 0x81cbca4,
  0x8267e20). Mechanism: corpus-b comparability for this
  RAM-veneer record is run-context unstable (53 comparable
  isolated / 61 old-code-simulated / 62 new-code single;
  BEFORE batch 53 comparable + 14 joint, AFTER batch 62 + 0,
  twice) while the verdict-relevant part — 4 divergent, all
  corpus a, same cases — is stable in every run. No input
  path runs from the declaration change to this record.
- 0x081cc2ac UNTESTABLE via fn_diff on both sides
  (a: 206 cases / 0 comparable, b: 130 / 0). The
  declaration extension alone does not make fn_diff form
  cases for this record. Its formed leg is §4.

Precision: the control runs executed with AE2RUN_HOST_OFF=1
against the then-production binary (md5
32ef6f1f67b95a773cbee8759916a6a1) directly; see §3 for what
admission covers them.

## 3. Admission record (resume leg 1, against the NEW binary)

Production switched while this phase was paused (Task PZ,
RESULTS-PZ.md): production binary is now md5
04d1e0385d22b83848f9284b2d49307e at the canonical pin.

- Pin md5 verified verbatim: 04d1e0385d22b83848f9284b2d49307e.
- Current hostsig: 45258db9ba7a15ef — unchanged from PZ's
  stamp. The standing wrapper (ae2run_host, fork-rewrite
  tree) reports the pin already in the admitted set under
  the current hostsig; ensure_binary() returned the pin in
  0.196 s, served_cached: True, ADMIT_OK: True. The cached
  PZ admission is the record; no fresh gv_admit was needed
  and none was run. (Raw: pu-scratch-p2i3/w4_admit_check.py
  + .log; shard RESUME-W4.md.)
- Coverage determination: the §2 control runs are NOT
  covered by PZ's admission of 04d1e038 — different binary,
  HOST_OFF direct invocation. They stand on PQ's fresh
  admission of the outgoing binary's exact md5 (parity 8/8,
  fail probe 36/0, RESULTS-PQ.md). The declaration change
  is harness-side (ft_formed.py), daemon-independent in
  mechanism, so the control's verdict stands as recorded.
  The §4 re-gate runs the NEW production binary and IS
  covered by the admission confirmed above.

## 4. 0x081cc2ac formed re-gate + discriminating matrix

Method: the OY formed proto (call_model merge
{0x081E4F7A:[0]} into ft_formed/gi_formed run_case,
corpora {a,b}), identical mechanics in every cell; only
the two named variables change. ft_formed.py is the only
file that differs between the two trees (fn_diff_test.py
md5 9d94afa0f31bf2cfb963b201d41c2d97 and gi_formed.py md5
47bf7dbd6c1052928f48d51a7cd2fb30 identical in both;
pre-change ft_formed md5 5107b70216d8c1293fa853cf0ec549d6
= origin/main blob; item-3 ft_formed md5
4c26c3dcd117f784b9772f5a6a7618c5 = 7713ef0fb blob).
Binaries md5-verified before the runs.

| Cell | Binary | Declaration | a: cases/comp/div/joint | b: cases/comp/div/joint | Comparable total |
|---|---|---|---|---|---|
| PH (baseline) | retired port's | pre-change | 107 / 105 / 0 / 1 | 130 / 130 / 0 / 0 | 235 |
| A | production 04d1e038 | item-3 | 103 / 103 / 0 / 103 | 130 / 130 / 0 / 130 | 233 |
| B | outgoing 32ef6f1f | item-3 | 103 / 103 / 0 / 103 | 130 / 130 / 0 / 130 | 233 |
| C | production 04d1e038 | pre-change | 103 / 103 / 0 / 103 | 130 / 130 / 0 / 130 | 233 |
| D | outgoing 32ef6f1f | pre-change | 103 / 103 / 0 / 103 | 130 / 130 / 0 / 130 | 233 |

Headline in every Rust-daemon cell: IDENTICAL. In every
Rust-daemon cell, all 233 comparable rows are (fail, fail)
pairs, both legs' detail "r0 differs" vs stock, 233/233.
No cell restores the PH a-corpus case count (103 vs 107 —
case formation itself differs by daemon).

Attribution: NEITHER. Removing the declaration change
alone (A→C) changes nothing; swapping the binary alone
(A→B) changes nothing; both together (A→D) change
nothing; an interaction would require only cell A to
shift. The one factor left standing is PH's cell itself,
run on the retired daemon port's binary — the port whose
runner abstracted tail arrivals. Under the Rust daemon's
faithful tail execution, the formed model's shared
environment mismatches stock on both legs equally at this
record's tail-call exits. PH's cell is UNRECOVERABLE (the
binary no longer exists as a runnable pin); named, not
chased. Raw evidence: decomp/cwork/pu/p2-i3/
(cc2ac_proto_after_py.json = cell A, cc2ac_cell{B,C,D}.json
+ _rows files); shard reports pu-scratch-p2i3/RESUME-W4.md
and RESUME-W5.md.

## 5. Dispositions

Item 3 — LAND. Proven verdict-neutral on the control
sample (§2) and exonerated on the only record whose
declaration it changes (§4). Landed on origin/main @
19162d99c (cherry-pick of 7713ef0fb onto 084d08d54, clean;
the file had not drifted on main since the commit's
parent). Post-push content verification: git show
origin/main:decomp/cwork/tools/ft_formed.py md5 =
4c26c3dcd117f784b9772f5a6a7618c5, the item-3 blob exactly.

0x081cc2ac — for PR's landing standard, stated in full:
comparable 233 (a 103, b 130), divergent 0, joint_fail 233.
It does NOT meet the landing standard (which requires
joint_fail 0; PC refused a landing over a single joint
case). The transcription is triple-source faithful and
divergent-clean on every comparable case, but the formed
model as constituted cannot confirm it against stock
under faithful tail execution: both legs fail identically
vs stock on r0, a shared environment-model mismatch at
the record's tail exits, not a candidate divergence. The
fn_diff leg is UNTESTABLE. Routes that could still form
it: the OA relocation gate, or a formed-model repair that
models the tail-target environment faithfully (future
backlog). The standing twins remain convicted 233/233 as
a gate fact (PC/PH), unchanged by this phase.

Token-savers (coordinator + workers, this resume): rtk 4
calls, ctx 0 calls. W4 reported rtk 0 / ctx 0 without the
required "none — reason" form; named here as a reporting
wart, its evidence was complete and is cited above.
