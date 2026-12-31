# RESULTS-OE-CHECK — independent re-validation of OE's fix for 0x082d4e24 (lookup_code)

**Disposition: VALIDATED — 0x082d4e24 joins the placeable set of 59
from RESULTS-NX2 §8, making 60.**

Branch `oe-check` (from `oe-fix` tip 93f87788b). Worktree
`~/workspace/airreps/oe-check-wt`. Audit/test only: no source
fixed, `decomp/ledger.json` untouched, v5 untouched, no package
built, nothing flashed. All runs used a daemon built fresh in
this worktree (below), not OE's binary.

## Leg 2 — daemon pin, control, standard re-gate (this run)

Daemon built in-worktree: `decomp/tools/ae2run/build.sh --v2`;
binary `decomp/tools/ae2run/target-v2/release/ae2run` md5
`32ef6f1f67b95a773cbee8759916a6a1` — exactly the OC/NX-2/OE pin
(hostsig ce3fd0536697590d). All legs below ran with
`AE2RUN_BIN=<that binary>` and the decomp-tools venv python.

Sanity control: `fn_diff_test.py 0x0834615c --corpora a` →
**IDENTICAL [a:35]** (artefact
`decomp/cwork/oe-check/control-0834615c.json`).

Standard re-gate: `fn_diff_test.py 0x082d4e24 --corpora a,b`
(artefact `decomp/cwork/oe-check/gate-0x082d4e24.json`):

| Corpus | Cases | Comparable | Divergent | Joint_fail | Verdict |
|---|---|---|---|---|---|
| a | 39 | 32 | 0 | 0 | IDENTICAL |
| b | 62 | 57 | 0 | 0 | IDENTICAL |

Comparable total 89 = 32+57, divergent 0, joint_fail 0 —
independently re-derived; tallies match OE's claim exactly.

## Leg 3 — OE's directed leg, unmodified, both directions

Script `decomp/cwork/oe/directed_082d4e24.py` run byte-unmodified
(it imports the harness from the oe-wt tree at the committed
oe-fix tip; the pre-fix run follows OE's own §5 procedure —
oc-p1c twins checked out into oe-wt, run, restored).

- **Fixed twins** (log `decomp/cwork/oe-check/directed-fixed.log`):
  **C pass 17/17, RS pass 17/17.** Includes the NX-2
  reproduction (a0=4, a1=0): stock tail (6, 6, a2, a3) matched
  by both legs.
- **Pre-fix oc-p1c twins** (log
  `decomp/cwork/oe-check/directed-prefix.log`): **C pass 8/17,
  RS pass 8/17 — all 9 a0=4 cases FAIL, all 8 sanity cases
  PASS, both legs.** Reproduction case FAILs `r0 differs` in
  both legs against expected stock tail
  (6, 6, 0xA2A2A2A2, 0xA3A3A3A3). The leg still convicts the
  old code, so its pass on the new code is evidence, not a
  formality.
- After the pre-fix run the fixed twins were restored
  (`git checkout HEAD --`); oe-wt tracked tree verified clean
  and both file blobs match oe-fix HEAD
  (C `b2f0b4ae8…`, RS `1f46e3ce2…`).

## Leg 1 — line review (independent worker, read-only)

Full evidence in the worker's report; summary of verdicts:

- **Stock disassembly: PASS.** Fresh Capstone decode of the
  56 bytes at 0x082d4e24 (image
  `firmware/unpacked_V310.1.865.10_fota.bin.raw`, FLASH base
  0x08122000): TBB table at 0x082D4E2E = bytes `0a 0c 11 02`,
  targets a0=1→0x82D4E42, a0=2→0x82D4E46, a0=3→0x82D4E50,
  a0=4→0x82D4E32. a0=4 arm: `subs r1,#1; cmp r1,#1; ite ls;
  movls r1,#4; movhi r1,#6; mov r0,r1; b.w 0x8309900` —
  code = 4 iff a1 ∈ {1,2}, else 6 (a1=0 wraps); r2 written on
  no in-range arm (the table bytes decode linearly as
  `lsrs r2, r1, #0x10` but are data, never executed).
- **Fix confinement: PASS.** Blob diff oc-p1c → oe-fix, code
  lines only — C: `code = (a1 <= 2u) ? 4u : 6u;` →
  `code = (a1 == 1u || a1 == 2u) ? 4u : 6u;` and
  `return ext_08309900(code, code, (d == 3u) ? (a1 >> 16) : a2, a3);`
  → `return ext_08309900(code, code, a2, a3);`. RS mirror:
  `level <= 2` → `level == 1 || level == 2`, the
  `let r2 = if d == 3 { level >> 16 } else { a2 };` line
  removed, call passes plain `a2`. a0=1/2/3 arms and the
  out-of-range return byte-unchanged in both twins; all other
  diff lines are comments (flagged comment-only).
- **Compiled candidates: PASS.** C candidate (58 B) emits
  `b.w 0x8309900` at 0x082d4e4a, a0=4 block
  `subs r1,#1; cmp r1,#1; ite hi; movhi r1,#6; movls r1,#4`.
  RS candidate (68 B) emits `b.w 0x8309900` at 0x082d4e64,
  a0=4 block `subs r0,r1,#1; cmp r0,#2; mov.w r0,#6; it lo;
  movlo r0,#4`. Both are the genuine wrapping (a1−1) unsigned
  test; neither candidate writes r2 on any arm.
- **One wording correction to RESULTS-OE (substance PASS):**
  there is no separate bring-in commit on oe-fix. Commit
  `016c32f38` exists only on `oc-p1c`; on oe-fix the single
  commit `2136c08d1` performs the oc-p1c bring-in and the fix
  together (the C file is created new; the RS file is edited
  from oe-fix's own pre-image, which lacked the tail call —
  the tail-call restoration in the diff is the oc-p1c
  bring-in, not new OE code). The underlying claim — OE's
  baseline is the oc-p1c twins and the only delta beyond the
  bring-in is the a0=4 fix — is proven by the blob diffs.
  RESULTS-OE §2's "first brings those two files into this
  branch unchanged, then applies the OE correction" describes
  two commits; the branch has one. Bookkeeping only; no byte
  impact.

## Leg 4 — fuzz at the a0=4 × a1 boundary

The standard fn_diff fuzz corpora structurally cannot observe
this record's tail arguments: the tail target is a RAM thunk,
unseeded RAM execution faults the stock leg and both legs skip
identically (NX-2 §4) — no weaker substitute claim is made on
that route. The observing instrument is the directed leg's
capture-stub construction; OE-CHECK extended its sweep with
ten further a1 values at a0=4 (script copy
`decomp/cwork/oe-check/fuzz_ext_082d4e24.py`, only the
A1S/A2S lists changed; log `decomp/cwork/oe-check/fuzz-ext.log`):
a1 ∈ {5, 6, 0x7FFF, 0x8000, 0xFFFF, 0x10001, 0x20000,
0x7FFFFFFF, 0x80000000, 0xFFFFFFFE}, each with an a2 chosen so
a1>>16 differs from a2 — **19/19 cases PASS in both legs**
(the 10 new sweeps plus the reproduction and 8 sanity cases).
Together with OE's original sweep (a1 ∈ {0,1,2,3,4,0x10000,
0x1FFFF,0xFFFFFFFF}), the boundary is covered at every
neighbourhood of the (a1−1) wrap and the a1>>16 discrimination
points.

## Conclusion

Every OE claim re-derived independently and confirmed: the
a0=4 semantics, the confined diff, the genuine tail form in
both compiled candidates, the standard gate IDENTICAL
89/0/0, and a directed leg that convicts the pre-fix twins
8/17 while passing the fixed twins 17/17 (plus 19/19 on the
extended boundary sweep). The one correction is commit-history
wording in RESULTS-OE, with no byte impact.

**0x082d4e24 is VALIDATED. The placeable set is now 60
(RESULTS-NX2 §8's 59 + this record).**
