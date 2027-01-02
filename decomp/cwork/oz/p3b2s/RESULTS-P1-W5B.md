# RESULTS-P1-W5b — widened re-gate, part 2: the full 186-record recovery population, fixed production daemon

**Verdict: all 186 pass. PASS 186 / FAIL 0 / TIMEOUT-NO-VERDICT 0, of 186.**

## Scope

The 186 OZ Step 3 recovery PASSes (fresh caves 0x0837B3E8 → 0x083905F8,
`recovery-assignment.json`; passer set = the 186 `rec190-*.json` step-3
accounts with verdict PASS, of 190 assigned; the 4 step-3 FAILs are out
of scope here). Every one was re-gated at its recovery cave geometry on
the fixed production daemon. Standard: exact-hold (comparable >=
baseline, 0 failures, full block coverage, tier == baseline tier) AND
fn_diff IDENTICAL with joint_fail(a+b) == 0, post-fix counting.
Instrument: standard `oa_fn_diff` in-tree (pops NY_C_OPT/NY_C_EXTRA at
startup, verified lines 49–50 of `cwork/tools/oa_fn_diff.py`; not
re-fixed).

## Daemon pin — three checks

Production pin: `fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run`.

- Before any verdict: md5 `e906c9c621c55534af184225483eb8ea` — match.
  The driver also asserts this md5 at every launch (3 launches: initial
  run + 2 skip-done resumes after host/service restarts killed the
  driver process; no verdict was lost, accounts are skip-done
  resumable).
- Mid-run: md5 re-asserted by the driver at each resume launch —
  match each time; every account records
  `"daemon_md5": "e906c9c621c55534af184225483eb8ea"`.
- After the last verdict: md5 `e906c9c621c55534af184225483eb8ea` —
  match.

Control, before the population run: 0x0834615c fn_diff → **IDENTICAL,
comparable 97** (`bfndiff-w5-control.json`). Required value met.

## Method

Driver `p1w5/regate190_w5.py`: the W4 driver (`p1w4/regate190_w4.py`)
re-pointed — only the pin assert, the daemon md5, AE2RUN_BIN /
AE2RUN_HOST_OFF (production pin, host off) and the account prefix
changed (`rec190-w5-*`, logs `recgate-w5-*` / `recfndiff-w5-*`); the
population was restricted to the 186 step-3 PASSers and a leg hitting
the 1,200 s cap records TIMEOUT-NO-VERDICT (none occurred). pz/w4
accounts untouched. Run under `batch-run` from `decomp/` with the
decomp-tools venv python. No admission refusal occurred.

## Results

- PASS: **186 / 186**
- FAIL: **0**
- TIMEOUT-NO-VERDICT: **0**

Non-PASS records: none. No failure signatures to quote.

## Comparable-count corrections vs the pz-era accounts

None. For all 186 records, the post-fix gate comparable and the fn_diff
comparable_total are identical to the pz-era step-3 account
(`rec190-<tag>.json`) values — 0 records differ in either number, in
either direction.

## Out-of-scope note

Four extra `rec190-w5-*` accounts exist for the step-3 FAIL addresses
(0x081f8d70, 0x0828f5bc, 0x082d0d90, 0x082d1942); they were not written
by this shard's population filter (186 PASSers only) and are not
counted in the denominators above.

## Artefacts

- Driver: `p1w5/regate190_w5.py`
- Accounts: `rec190-w5-<tag>.json` (186 in scope), gate logs
  `recgate-w5-<tag>.log`, fn_diff reports `recfndiff-w5-<tag>.json`
- Control: `bfndiff-w5-control.json`

Token-savers: rtk 8 calls, ctx 0 calls
