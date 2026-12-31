# RESULTS-NX2-A — Independent re-validation of OC Batch A's 15 FIXED records + contested row 0x081e31bc

Audit/test only. Nothing was fixed, edited or reverted in the
oc-p1a worktree (branch `oc-p1a`, commit aaa2ddaa8). Every number
below was produced by runs executed in this pass; OC's tallies in
RESULTS-OC-P1A.md were treated as claims and re-derived.

## Method and daemon pin

- Daemon built in-worktree: `bash decomp/tools/ae2run/build.sh --v2`
  in `~/workspace/airreps/oc-p1a-wt`. Binary
  `decomp/tools/ae2run/target-v2/release/ae2run`,
  **md5 `32ef6f1f67b95a773cbee8759916a6a1` — equal to the Phase-0
  pin.** Hostsig `45258db9ba7a15ef`, variant v2.
- All gate/fuzz/contested runs used `AE2RUN_BIN=<that path>` and
  `~/workspace/airreps/decomp-tools/venv/bin/python` from the
  oc-p1a-wt tree (fuzz additionally `AE2RUN_HOST_OFF=1` and
  PYTHONPATH for capstone).
- Sanity control, before any verdict:
  `fn_diff_test.py 0x0834615c --corpora a` →
  **`0x0834615c IDENTICAL [a:35]`** (artefact
  `raw/control-0834615c.json`). Exactly the required control.
- Leg 1 (review): fresh Capstone disassembly of every record from
  the stock image (`unpacked_V310.1.865.10_fota.bin.raw`, app base
  0x081CA000), every literal pool word read from the stock bytes,
  both tbb tables decoded byte-by-byte, and the fixed C twin + Rust
  port checked exit-by-exit against the stock register state.
  Full notes: `raw/disasm-notes.md`; raw disassembly:
  `raw/disasm.txt`; literal dump script: `raw/lits.py`.
- Leg 2 (re-gate): `fn_diff_test.py <addr> --corpora a,b --out
  raw/gate-<addr>.json`, run per record in this pass.
- Leg 3 (fuzz): `nx_fuzz.py` copied from nx-f1-wt, only its
  `populations()` patched to the 15 addresses (label `nx2a`),
  budget 200 mutated cases per record, pinned daemon
  (`raw/nx_fuzz-nx2a.py`, `raw/fuzz-results.csv`,
  `fuzz/results.csv`, `fuzz/fuzz.log`).

## Outcome

**15 of 15 records pass all three legs. 8 VALIDATED,
7 VALIDATED-WITH-NAMED-RESIDUE, 0 NOT VALIDATED, 0 convictions.**
Every gate tally I measured is identical to OC's quoted tally —
no deviations to explain. Fuzz: 3,000 mutated cases total,
**0 divergences and 0 joint_fail on every record** (one record,
0x081e31bc, shows flaky=2 — the confirmed cold artefact below,
not a divergence: both flaked cases passed on the driver's
determinism re-run).

## Per-record table

Gate columns: comparable / divergent / joint_fail per corpus.
Fuzz: cases / comparable / divergences / joint_fail.

| Record | Review | Gate a | Gate b | Gate verdict | Fuzz | Verdict |
|---|---|---|---|---|---|---|
| 0x081cf064 | PASS | 35/0/0 | 62/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED |
| 0x081d1738 | PASS | 31/0/0 | 55/0/0 | IDENTICAL | 200/181/0/0 | VALIDATED-WITH-NAMED-RESIDUE (R1) |
| 0x081d7508 | PASS | 28/0/0 | 62/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED |
| 0x081dbf6c | PASS | 113/0/0 | 130/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED |
| 0x081e31bc | PASS | 28/0/0 (warmed) | 3/0/0 (warmed) | IDENTICAL | 200/103/0/0, flaky 2 | VALIDATED-WITH-NAMED-RESIDUE (R2) |
| 0x081e4da8 | PASS | 82/0/0 | 101/0/0 | IDENTICAL | 200/148/0/0 | VALIDATED-WITH-NAMED-RESIDUE (R3) |
| 0x081e4fa0 | PASS | 104/0/0 | 130/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED |
| 0x081e61a8 | PASS | 102/0/0 | 129/0/0 | IDENTICAL | 200/198/0/0 | VALIDATED-WITH-NAMED-RESIDUE (R4) |
| 0x081f2e9c | PASS (note N1) | 104/0/0 | 130/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED-WITH-NAMED-RESIDUE (R5) |
| 0x081f41bc | PASS | 97/0/0 | 142/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED |
| 0x081f4838 | PASS | 104/0/0 | 130/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED |
| 0x081f8a20 | PASS | 37/0/0 | 62/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED |
| 0x0820fc80 | PASS | 12/0/0 | 31/0/0 | IDENTICAL | 200/60/0/0 | VALIDATED-WITH-NAMED-RESIDUE (R6) |
| 0x082131d4 | PASS (note N1) | 113/0/0 | 130/0/0 | IDENTICAL | 200/200/0/0 | VALIDATED-WITH-NAMED-RESIDUE (R7) |
| 0x08222f38 | PASS | 35/0/0 | 57/0/0 | IDENTICAL | 200/178/0/0 | VALIDATED |

### Named residues

- **R1 — 0x081d1738:** corpus-a 12 of 43 cases skip in both legs
  identically (tail-arm cases whose stock leg faults inside
  0x081d1608 under formed entry state). Review independently
  confirms OC's two byte-level corrections to the NX dossier:
  the tbb table at 0x081d1742 (bytes `06 0a 0d 11 14 17 1a 20 20
  20 20 1d`) maps a0=10 to the `bx lr` arm (return), not the tail;
  and there is no register shuffle at 0x081d1752 (r2 = entry a1 via
  the entry `mov r2, r1`, except a0=2 where the arm sets r2=1).
  The fix follows the bytes on both points, in C and in Rust.
- **R2 — 0x081e31bc:** corpus-b comparable is low (3 of 68; both
  legs skip identically on formed descriptor pointers / the ROM
  veneer), and the record's validation protocol is the warmed
  procedure of the contested section below. Fuzz comparable
  103/200 with flaky=2 (same artefact).
- **R3 — 0x081e4da8:** corpus-a 24 of 106 cases skip in both legs
  identically — cases that reach the 0x08267e20 error handler,
  whose crash path faults the stock leg under formed state
  (the class named in OC's note 4; per-leg skip counters equal).
- **R4 — 0x081e61a8:** same handler crash-path skip class, small:
  corpus-a 3 of 105, corpus-b 1 of 130, identical in both legs.
- **R5 — 0x081f2e9c (review note N1):** in the stock bytes, r2
  (=0xB) and r3 (=first-read key byte) at the tail branch to
  0x081ecd40 are the values set *before* the `bl 0x081f4214` —
  formally post-call residue; the twins pass the pre-call values.
  Equivalence therefore rests on 0x081f4214 preserving r2/r3,
  which is exercised empirically on all 104+130 gate cases and
  200 fuzz cases (the stock leg executes the real callee): zero
  divergences. r1 at the tail is explicitly re-read by stock
  after the call and matches.
- **R6 — 0x0820fc80:** low comparable on every leg (gate a 12/103,
  b 31/130, fuzz 60/200) from formed descriptor-pointer sparsity;
  skips are identical in both legs (stock faults on cases whose
  entry pointer does not name a formed descriptor). All 12+31+60
  comparable cases pass, and the review confirms the indirect
  `bx r3` restoration (target, `(4, v, a1, word[v+16])`, return
  use) byte-for-byte.
- **R7 — 0x082131d4 (review note N1):** same leftover-arg class
  as R5: stock r3 at the tail branch to 0x0820e48e is formally
  the post-`bl 0x08309260` residue (last explicit write is
  `mov r3, r4` before the call); the twins pass entry+0x18.
  Exercised on all 113+130 gate cases and 200 fuzz cases: zero
  divergences. r0/r1/r2 at the tail are explicitly set after the
  call in stock and match.

### Review highlights (leg 1, all from fresh bytes, not prose)

- Every literal the fixes rely on was read out of the stock
  image and matches: handler address 0x081F48A9 at 0x081f4880
  (0x081f4838), tags 0x0601A201/0x0601A243 (0x081e4da8),
  0x0601B4BE (0x081e61a8), 0x06074154 / 0x060741A9 (0x0820fc80),
  state table 0x14235088 / claim cell 0x14235050 / head cells
  (0x08222f38), and all others listed in `raw/disasm-notes.md`.
- 0x081f8a20: the tbb table at 0x081f8a34 (bytes `25 05 09 0d 11
  15 19 1d 21`) maps d=0 to the log path and d=1..8 to the eight
  handlers in exactly the order the C switch and the Rust match
  dispatch, each with (a0, a2, a2, d). The d=0 log call's result
  is discarded by stock (fallthrough `movs r0, #0`); the twins
  do the same.
- 0x081e4fa0: the epilogue `pop.w {r3, lr}` restores the *entry*
  a3 into r3 before the tail branch — OC's correction of the NX
  dossier is right; both twins pass a3.
- 0x081d7508: exit block sets r3=0 before the tail (NX's
  `mov r3, r2` does not exist in the bytes); both twins pass 0.
- 0x08222f38: the type byte is re-read after the calls in stock
  (`ldrsb.w r0, [r4]` at 0x08222f74) and both twins re-read it
  too; the indirect `bx ip` target and (sext byte, 1, 0x81, 0)
  match.
- No other divergence was seen in any record: all non-tail
  calls, stores, branch senses and return-value uses in the
  twins match the stock disassembly.

## Contested row 0x081e31bc — ruling: OC's claim CONFIRMED

OC's claim: in a fresh daemon process, the first adjudication of
this record reports 7 corpus-a cases as stock-leg (C-leg) skips
(UC_ERR_INSN_INVALID / UC_ERR_EXCEPTION — first tail-executions
through the 0x0830a170 veneer into the ROM region); a second
adjudication in the same process passes all 28; the RS leg,
always adjudicated second, passes all 28 even cold; the cold
fn_diff verdict is DIVERGENT on exactly those 7 (C skip / R pass)
pairs.

Protocol run in this pass (drivers `raw/contested_once.py`,
`raw/contested_twice.py`; artefacts `raw/contested-cold-*.json`,
`raw/contested-twice-*.log`):

**(i) Five fresh processes, one cold corpus-a adjudication each**
(plus one earlier trial run of the same driver, same result —
6 cold observations total):

| Run | C leg pass | C leg skip | Skip cases | Fault classes | R leg |
|---|---|---|---|---|---|
| cold-1 | 21 | 7 | all-zero, all-one, count2, count4, count8, field-index, string | UC_ERR_INSN_INVALID, UC_ERR_EXCEPTION | 28 pass, 0 skip |
| cold-2 | 21 | 7 | identical set | identical | 28 pass, 0 skip |
| cold-3 | 21 | 7 | identical set | identical | 28 pass, 0 skip |
| cold-4 | 21 | 7 | identical set | identical | 28 pass, 0 skip |
| cold-5 | 21 | 7 | identical set | identical | 28 pass, 0 skip |

**(ii) Three fresh processes, adjudication run twice in-process**
(measure-both):

| Process | Trial 1 (cold): C | Trial 1 paired | Trial 2 (warm): C | Trial 2 paired |
|---|---|---|---|---|
| twice-1 | 21 pass, 7 skip | divergent 7, joint_fail 0 | 28 pass | divergent 0, joint_fail 0 |
| twice-2 | 21 pass, 7 skip | divergent 7, joint_fail 0 | 28 pass | divergent 0, joint_fail 0 |
| twice-3 | 21 pass, 7 skip | divergent 7, joint_fail 0 | 28 pass | divergent 0, joint_fail 0 |

R leg in every trial: 28 pass, 0 skip — **the RS leg is never
affected cold**, in 8/8 cold adjudications.

**(iii) Exactness:** the artefact reproduces *exactly* as claimed
— same 7 cases by name, same two fault classes, C leg only,
first adjudication only, in 5/5 cold runs and 3/3 cold trials.
The warmed gate I ran (one discarded warm-up adjudication, then
corpora a+b in the same process, `raw/gate-0x081e31bc-warmed.json`)
gives IDENTICAL, a 28/0/0, b 3/0/0 — OC's quoted numbers. The
fuzz run corroborates independently: 2 cases flaked on first
touch and passed the driver's determinism re-run (flaky=2,
divergences 0).

**Ruling: CONFIRMED.** The cold DIVERGENT is a daemon first-touch
artefact on the ROM-veneer tail execution, not candidate
behaviour. This record's validation protocol, stated as part of
its verdict: *run one discarded adjudication of the record in
the daemon process first, then measure* — under that protocol
the record is IDENTICAL on both corpora with 0 failures, and it
carries residue R2 above.

## Artefacts

All under `~/workspace/airreps/nx2-shards/a/`:

- `account-a.csv` — per-record account (record, batch, review
  verdict, tails checked, gate verdict, comp a/b, divergent,
  joint_fail, fuzz cases/comparable/divergences/joint_fail,
  verdict, residue).
- `raw/gate-0x*.json` + `.log` — my gate runs (0x081e31bc:
  `gate-0x081e31bc-warmed.json`).
- `raw/control-0834615c.json` — sanity control.
- `raw/contested-cold-1..5.json`, `raw/contested-twice-1..3.log`,
  `raw/contested_once.py`, `raw/contested_twice.py`,
  `raw/warm_gate.py` — contested protocol.
- `raw/disasm.txt`, `raw/disasm-notes.md`, `raw/dis15.py`,
  `raw/lits.py`, `raw/records.json`, `raw/srcs-c-*.txt`,
  `raw/srcs-rs-*.txt` — review leg.
- `raw/fuzz-results.csv`, `fuzz/results.csv`, `fuzz/fuzz.log`,
  `fuzz/nx_fuzz.py` (the patched copy) — fuzz leg.
- `STATE.md` — checkpoint log.

Skipped / not done, per the brief's scope: no source changes
(audit only); block-coverage was not re-measured (not one of the
three legs); nothing outside the 15 records was gated.
Risk the reader must know: verdicts rest on the emulator chain
only — no hardware evidence is claimed, and the two N1 records
(R5/R7) rest partly on callee register-preservation behaviour
that the gate and fuzz legs exercise but the bytes alone do not
prove for unobserved inputs.
