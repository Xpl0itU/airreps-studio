# RESULTS-NX2-D — Independent re-validation of OC Batch D's 12 FIXED records

Continuation NX2-D2 of NX2-D (the first D worker was killed by an
infrastructure restart; its landed legs are cited below as "NX2-D
landed artefacts" and were transcribed into the D2 brief by the
coordinator). Audit/test only; nothing fixed. Worktree
`oc-p1d-wt`, branch `oc-p1d`, commit `0c7993e9e`. Nothing read,
run or copied from `~/workspace/airreps/nx2-shards/d/`.

**Outcome: 8 VALIDATED, 4 VALIDATED-WITH-NAMED-RESIDUE,
0 NOT VALIDATED, 0 convictions.**

## Method and daemon pin

- Daemon: `decomp/tools/ae2run/target-v2/release/ae2run` in
  oc-p1d-wt, md5 re-verified by D2 before its runs:
  `32ef6f1f67b95a773cbee8759916a6a1` = the Phase-0 pin.
- Control re-run by D2 (not inherited): `fn_diff_test.py
  0x0834615c --corpora a` → `0x0834615c IDENTICAL [a:35]`
  (artefact `control-0834615c.json`), matching the landed control.
- Legs: (i) fn_diff re-gates corpora a+b (NX2-D landed);
  (ii) fresh-Capstone line review incl. every tail (NX2-D landed);
  (iii) directed leg for 0x082eb4f2 (NX2-D landed);
  (iv) adversarial mutation fuzz, budget 200/record (D2, below);
  (v) 0x082eb4f2 path-coverage settlement (D2, below).

## Fuzz leg (D2)

No landed fuzz results existed in `oc-p1d-wt/decomp/cwork/nx2d/`
(only D's script copy, no results CSV), so the fuzz was run from
scratch. `nx_fuzz.py` copied from nx-f1-wt into this output dir
with ONLY `populations()` patched to return the 12 Batch D
addresses (batch label nx2d); executed from the in-tree mirror
`decomp/cwork/nx2d2/f1/` (byte-identical copy — the script
resolves its tools relative to its own path) with
`AE2RUN_BIN=<pinned daemon>`, `AE2RUN_HOST_OFF=1`, decomp-tools
venv python, budget 200/record. Raw CSV: `fuzz-results.csv`
(its population column reads `placed`, the script's `--pop`
selector; the population itself is exactly the 12 addresses).
Divergences count only after the script's determinism re-run +
minimisation; none occurred, so no findings were produced.

Totals: **2400 cases, 2019 comparable, 0 divergences,
0 joint_fail, 0 flaky.** Per record in the table below.
Joint-fail observation: NX saw joint-fails on the pre-fix
0x082f3108 and 0x083652c8; the FIXED records show joint_fail 0
in both the re-gates and all 200 fuzz cases each (195 and 200
comparable respectively).

## Settlement of 0x082eb4f2 (leg 2)

Fresh Capstone disassembly by D2 (`disasm-082eb4f2.txt`,
regenerated from the stock flash image; record 42 bytes):

- Entry: `r4 = [r0+0x1c]`, `r5 = udiv(r4, r3)`, then
  `cbz r1, #0x082eb514` at 0x082EB4FA splits the two F11 paths.
- **Path A (a1 != 0, fall-through):** computes with
  `r6 = [r0+0x20]`, stores new word at `[r0+0x20]` (0x082EB50A)
  and `[r0+0x1c]` (0x082EB50C), `pop {r4,r5,r6}`, tail
  `b.w 0x082eb490` at 0x082EB510.
- **Path B (a1 == 0, branch to 0x082EB514):**
  `r2 = mls(r5, r3-r2, r4)`, branches to 0x082EB50C, stores
  `[r0+0x1c]` only, same pop + the same tail instruction at
  0x082EB510. Both paths tail-call 0x082EB490, as OC stated.

Which legs observe which path (the branch is on entry a1 only,
decided at the record's 4th instruction):

- **Path A** is observed by corpus b: D2 probe
  (`probe_eb4f2_corpusb.py`, `probe-eb4f2-corpusb.json`) ran all
  62 corpus-b boundary seeds through the pinned daemon bucketed
  by effective a1 — the 24 comparable cases are exactly the
  a1 != 0 cases (24 comparable, 0 divergent, 0 joint_fail;
  37 a1 != 0 seeds skip on the stock-side callee fault).
  Matches the gate tally b:24.
- **Path B** is observed by the directed leg (NX2-D landed):
  a1=0 → 12 cases, all comparable, stock/C/RS all pass,
  0 divergent, 0 joint_fail. Corpus b's single a1 == 0 seed
  skips (not comparable); the directed leg's a1=1 cases
  (12) skip identically in stock and both candidates.
- Corpus a observes neither path: fault_probe (NX2-D landed)
  shows the stock leg skips on all 6 corpus-a profiles —
  a stock-side formed-state fault in the tail-executed
  0x082EB490, candidate-independent.

Both tail paths are observed by at least one passing leg, so
per the brief's ruling: **VALIDATED-WITH-NAMED-RESIDUE** —
residue: corpus-a formed states unobservable (stock fault,
candidate-independent, fault_probe-proven).

## Per-record table

Gate = fn_diff corpora a+b re-gate (NX2-D landed; all IDENTICAL,
divergent 0, joint_fail 0; comparable a/b as shown; all match
OC's quoted tallies exactly). Review = fresh-Capstone line
review (NX2-D landed). Fuzz = D2 (cases/comparable/div/joint).

| Record | Gate comp a/b | Review | Fuzz | Verdict |
|---|---|---|---|---|
| 0x082eb4f2 | 0/24 | clean; settlement above | 200/101/0/0 | VALIDATED-WITH-NAMED-RESIDUE (corpus-a unobservable, stock fault) |
| 0x082eb60e | 25/38 | clean; r3 EXACT (callee chain 0x082EB490 preserves r3 via entry push / exit pop) | 200/115/0/0 | VALIDATED |
| 0x082ec204 | 7/15 | clean | 200/38/0/0 | VALIDATED |
| 0x082f3108 | 55/128 | clean; SMLAW-accumulate / SMULW-store g20 pair at dest+0x10/+0x14 verified | 200/195/0/0 | VALIDATED |
| 0x08308ad0 | 37/67 | clean with leftover-arg note (below) | 200/197/0/0 | VALIDATED-WITH-NAMED-RESIDUE (r3 at copy call) |
| 0x0833f324 | 66/62 | clean; BASEPRI clear on the shared countdown-zero path in stock, `msr basepri` present in compiled C (obj offset 146) and RS (offset 152) | 200/200/0/0 | VALIDATED |
| 0x0833fa28 | 35/62 | clean with leftover-arg note (below); 5th float arg in s0 (hard-float ABI) verified | 200/200/0/0 | VALIDATED-WITH-NAMED-RESIDUE (post-call r1–r3) |
| 0x08357fac | 22/62 | clean with leftover-arg note (below) | 200/197/0/0 | VALIDATED-WITH-NAMED-RESIDUE (r2 at tail) |
| 0x0835be7c | 35/62 | clean | 200/200/0/0 | VALIDATED |
| 0x08361df4 | 103/130 | clean; r3 EXACT (record's own push/pop of entry a3) | 200/200/0/0 | VALIDATED |
| 0x0836248c | 28/54 | clean | 200/176/0/0 | VALIDATED |
| 0x083652c8 | 35/62 | clean; entry guards restored to stock sense (exit when 0x20/0x80 clear), call arg x verified | 200/200/0/0 | VALIDATED |

## Residue statements (named, gate-unobservable leftover args)

In each case stock carries a callee's leftover register value
at a call/tail where the twins carry the last value the record
itself placed there; no source language can name the leftover.
The difference is present in every gate and fuzz case and is
unobservable to the gate (callee models do not consume it):
gate IDENTICAL and fuzz 0 divergences with it in place.

- 0x08357fac: r2 at the 0x08363D10 tail = record's last
  placement (1); stock carries the 0x08366168 log callee's
  leftover.
- 0x0833fa28: post-call r1–r3 at the 0x0833BCE4 tail =
  record's last placements (1, 1, 0x14206DA0); stock carries
  0x0833F950 callee leftovers.
- 0x08308ad0: r3 at the mid-body copy call = stock's
  realloc-callee leftover; the twins carry tgt. Same class as
  the two above (extra find by NX2-D beyond the brief's list).

Not residue: 0x082eb60e's r3 and 0x08361df4's r3 are EXACT
(preserved by the callee chain's push/pop, resp. the record's
own push/pop of entry a3) — no approximation.

## Convictions

None. No record was convicted by any leg; no minimised
reproduction exists to attach.

## Artefacts (this dir)

`account-d.csv` (machine account), `fuzz-results.csv` (raw
fuzz), `nx_fuzz.py` (patched script as executed),
`control-0834615c.json`, `disasm-082eb4f2.txt` +
`disasm_eb4f2.py`, `probe-eb4f2-corpusb.json` +
`probe_eb4f2_corpusb.py` + `probe-eb4f2.log`, `run.log`,
`STATE.md`. The fuzz run's parent shell was OOM-killed after
`== DONE rc=0 ==` was written and all 12 CSV rows had landed;
the CSV is complete (header + 12 rows).
