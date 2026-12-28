# RESULTS-LF — cp_recovery's caveat acceptance: census, daemon re-adjudication, closure

Task LF audits the caveat-shaped acceptance Task LD flagged in
`decomp/cwork/tools/cp_recovery.py` (RESULTS-LD, "Adjacent
item, named not touched"): the third copy of the frame-address
acceptance JR closed in verify_band (RESULTS-JR §3 U2) and LD
closed in bootregion_probe.py.

**Headline: the acceptance was live, it promoted standings,
and every standing that rests on it is convicted by daemon
re-adjudication. 7 standings, 7 convicted-FAIL, 0 stand. The
acceptance is now closed in both runners that carried it.
Headline if the payload is integrated: 7,226 in C of 11,228
(7,209 C-semantic + 17 C-byte), 3,997 asm** (was 7,233 in C:
7,216 + 17; asm 3,990 — arithmetic: 7,216 − 7 = 7,209;
3,990 + 7 = 3,997). Neither ledger was touched by this task.

**Integration correction (Task LI, 2026-12-28):** the
headline above was computed from the pre-KQ baseline. The
live ledger at integration stood at 7,220 in C of 11,228
(7,203 C-semantic + 17 C-byte), asm 4,003 (post-KU/LA/KY);
with this payload integrated the headline is **7,213 in C
of 11,228 (7,196 C-semantic + 17 C-byte), asm 4,010**. The
7 demotions are unchanged; only the baseline arithmetic
was stale.

## 1. What the acceptance is

`steer_recovery.classify()` (imported by cp_recovery as `sr`)
labels a differential case "caveat" when the ONLY divergence
is r0 holding a stack-window address on both sides. Both
recovery runners' Phase D then accepted such cases as
agreement: in cp_recovery.py (`diff_one`, the `caveat_deltas`
block LD cited, ~line 2273 pre-fix) a caveat case incremented
`diff_compared` — it counted toward the ≥6 compared-case
promotion floor — and the run's verdict became
"recovered C-semantic" whenever the caveat deltas were a
single constant (recorded as `frame_delta`); non-constant
deltas already failed. steer_recovery.py's own Phase D is the
same code (it is the original; cp_recovery's is the copy, and
cp_recovery loads its classifier and steered runner from
steer_recovery). This is not a diagnostic: the verdict feeds
the staging tools that write ledger standings, and it did.

Usage record: cp_recovery.py was the worker for Task CP
(61 records) and Task CQ (195 band-4 records + 5 residuals),
and was re-run by later tranches (EQ added its `--dump-cases`
mode; ES/EW/EX consumed or re-ran its machinery). A sweep of
every `adjudication-*.json` payload for `diff_caveat_cases > 0`
or a non-null `frame_delta` (the only artefacts the acceptance
leaves) finds caveat cases in exactly the CP/CQ/CA/CO-era
files — no later tranche's payload carries any. Of the
caveat-carrying records, exactly 7 were promoted on runs where
caveat cases counted (census below); the rest were stays on
coverage in their caveat-carrying runs, and two of those
(0x08295eb0, 0x0827127c) later earned their current standings
from caveat-clean CP runs (0 caveat cases in
adjudication-cp.json), and one (0x08263328, CQ stay) from
Task DY's daemon route — none of those three standings rests
on the acceptance, with the records as evidence.

## 2. Census — standings resting on the acceptance (7)

All 7 stand C-semantic today on proofs that narrate full
coverage + steered differential agreement and nowhere mention
that some compared cases diverged in r0; the caveat lives
only in the machine records:

| address | promoting run | caveat / compared | delta |
|---|---|---|---|
| 0x0826c5e0 | Task CP, cp_recovery (adjudication-cp.json) | 6 / 15 | 1048 |
| 0x082776ec | Task CP, cp_recovery (adjudication-cp.json) | 1 / 15 | 1048 |
| 0x08273a44 | Task CP, cp_recovery (adjudication-cp.json) | 6 / 17 | 1048 |
| 0x082754a0 | Task CP, cp_recovery (adjudication-cp.json) | 2 / 15 | 1048 |
| 0x08277490 | Task CA, steer_recovery (adjudication-recovery-ca.json) | 7 / 15 | 1048 |
| 0x08271b04 | Task CO, steer_recovery (adjudication-steer-band3.json) | 6 / 18 | 1056 |
| 0x08295f44 | Task CO, steer_recovery (adjudication-steer-band3.json) | 6 / 16 | 1056 |

Boot ledger: `decomp/ledger-bootregion.json` contains no
reference to cp_recovery or Tasks CA/CO/CP (grep count 0);
no boot standing rests on either runner.

## 3. Re-adjudication — 7 of 7 CONVICTED (daemon FAIL)

verify_band, daemon mode only, standing candidates (the
ledger's recorded `c_conversion.source` for each row),
gcc13@-Os; artefacts `decomp/cwork/lf/` (merged input,
per-record outputs and logs). Every run's output carries the
`frame_classification_refused` entry — JR's classifier
refusing in daemon mode — which is positive proof no Python
path adjudicated anything; no ground-truth env was set
anywhere. Every record's extended differential FAILs at
case 0 with an r0 divergence, and the tool output for each is
`DOWNGRADED to asm`:

| address | daemon detail (case 0) | blocks |
|---|---|---|
| 0x0826c5e0 | r0 differs (orig 0x20007FE8, cand 0x000000D5) | 6/9 |
| 0x082776ec | r0 differs (orig 0x10000004, cand 0x00000083) | 4/5 |
| 0x08273a44 | r0 differs (orig 0x20007FE0, cand 0x000000A6) | 12/22 |
| 0x082754a0 | r0 differs (orig 0x03FFFFF1, cand 0x000000C9) | 17/19 |
| 0x08277490 | r0 differs (orig 0x20007FE8, cand 0x0000006D) | 4/5 |
| 0x08271b04 | r0 differs (orig 0x20007FD0, cand 0x0000007E) | 7/15 |
| 0x08295f44 | r0 differs (orig 0x20007FDC, cand 0x0000000E) | 8/10 |

Stated plainly: on the daemon's seeded corpus these are not
constant-delta frame echoes — in most cases the candidate's
r0 is not a stack-window address at all. The standings are
convicted on the daemon route's own terms, which is stronger
than the caveat question that selected them: whatever the era
steered cases showed, the current daemon standard does not
reproduce these confirmations. As with KQ's 17, what is
convicted is the standing's proof; the candidates stay in the
tree and their disposition is the parent's integration call.
Daemon-proven tier for all 7: **asm**.

Payload `decomp/cwork/adjudication-lf.json`: 7 correction
entries (form asm, `lf_outcome: convicted-FAIL`), in the KQ
payload shape. Like KQ's corrections they are deliberate
demotions of rows currently in C; at integration they need
the parent's explicit handling, since the standing merge
guard refuses to let a stay overwrite a C row.

**Build impact of the corrections: none.** All 7 rows are
represented in the build by assembly cluster files (ledger
`source`: cluster_08268000.S / cluster_08270000.S /
cluster_08290000.S), not by their C candidates — demotion
changes ledger truth only; the built segment and its
confinement diff are unaffected.

Run incident, recorded: the first combined verify_band run
died when the ae2run daemon was OOM-killed mid-job under host
contention; the client refused any verdict from the killed
run (the GV guard working as designed) and nothing was
counted from it. The per-record re-runs that produced the
table above are separate, complete runs.

## 4. The closure (both runners)

- cp_recovery.py (+~50/−6) and steer_recovery.py (+~55/−6):
  in Phase D, a caveat-classified case now FAILs the steered
  differential in normal mode, with the divergence and delta
  recorded in `diff_fail`; it is not counted as agreement.
  `classify()` still labels the shape (diagnostic value), and
  the `diff_caveat_cases` / `frame_delta` result fields are
  retained so the results schema — and censuses like this one
  — keep working.
- The old acceptance survives only behind explicit research
  flags — `CP_RECOVERY_CAVEAT_RESEARCH=1` /
  `STEER_RECOVERY_CAVEAT_RESEARCH=1` — for diagnosis: each
  accepted case logs loudly to stderr (`[LF] CAVEAT RESEARCH
  MODE: … NOT a standing; the normal-mode verdict is FAIL`),
  caveat cases do not count toward the compared floor, and a
  run that accepted any is forced to verdict
  `inconclusive: caveat research (not a standing)` — a shape
  no staging path promotes. Non-constant deltas fail even in
  research mode, as before.
- Historical tranche drivers that call either runner inherit
  the refusal; a re-run now FAILs a caveat-shaped record
  instead of promoting it.

### Regression tests — `decomp/cwork/tools/test_lf.py`, 4/4

JR style (subprocess, venv python, era candidates and era
inputs, PYTHONHASHSEED=0 per CQ's reproducibility
configuration):

- T1: cp_recovery on 0x082776ec (era verdict: recovered,
  1 caveat case) refuses in normal mode — verdict
  "stays asm: steered differential FAIL", `diff_fail` names
  the frame-address divergence, exactly 1 caveat case
  recorded, no research logging.
- T2: research mode reproduces the era diagnosis
  (frame_delta 1048, caveat case counted as diagnosis) but
  returns the inconclusive verdict with `caveat_research`
  set and the loud per-case log — it cannot stand.
- T3: steer_recovery on 0x08277490 (era verdict: recovered,
  7 caveat cases) refuses in normal mode — differential
  FAIL on the first caveat case.
- T4: route control — 0x0828db40 (Task CP recovery,
  caveat-clean: 0 caveat cases) still recovers through the
  fixed cp_recovery: "recovered C-semantic", caveat 0
  (40 compared cases under the strengthened Phase D).

## 5. What this closes

With LF, every copy of the frame-address acceptance the
programme has found is closed: verify_band's classifier
(JR, audited by KQ: 17 convicted, 1 stands), the boot
probe's port (LD, audited by KV: 1 convicted), and the
recovery runners' Phase D (this task: 7 convicted). No live
tool in the tree can now promote a standing on a
frame-address divergence.

## §gates

- Name scrub over all LF files (cp_recovery.py,
  steer_recovery.py, test_lf.py, adjudication-lf.json,
  RESULTS-LF.md, cwork/lf/ artefacts): 0 matches (pattern
  from ~/workspace/.scrub-name, read by grep -f, never
  printed).
- Ledgers untouched: `git status` on decomp/ledger.json and
  decomp/ledger-bootregion.json clean. This task wrote only
  decomp/cwork/tools/cp_recovery.py and steer_recovery.py
  (the fix), decomp/cwork/tools/test_lf.py,
  decomp/cwork/lf/* (run artefacts), adjudication-lf.json
  and this file.
- Daemon-mode evidence: AE2RUN_GROUND_TRUTH / AE2RUN_CHAIN
  unset in every re-adjudication run (env -u on the command
  line); the `frame_classification_refused` entry is present
  in all 7 output records.
- Regression evidence: test_lf.py 4/4 PASS post-fix
  (T1 refusal, T2 research-mode containment, T3 steer
  refusal, T4 route control); pre-fix promotions are the era
  payload records cited in §2, not re-assertions.
- Counts re-derived: census 7 (4 cp_recovery + 3
  steer_recovery) from the full adjudication-*.json sweep;
  outcomes 7 convicted-FAIL, 0 stands, 0 partial,
  0 unverifiable; payload rows 7, matching the tally.
