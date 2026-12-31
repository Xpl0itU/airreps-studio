# RESULTS-OZ-P1H — Task OZ Phase 1-H: fix the two C-twin-only defects from Phase 1-E (0x081cd35c, 0x081cd370)

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1h/` (repro.py, check_blob.py,
verify.py, repro-*-after-{status,values}.json,
blob-*-after.txt, gate/fndiff logs + JSONs, verify-*.json).
Both records are C-side findings under the maintainer's
triple-source rule: the stock assembly and the Rust port agree;
the C twin was wrong. Rust sources byte-untouched. Ledger
untouched.

## Verdict: both FIXED AND PROVABLE

| addr | cave | minimized case | fn_diff relocated | fn_diff in-place | gate relocated | gate in-place | disposition |
|---|---|---|---|---|---|---|---|
| 0x081cd35c | 0x08326722 | corpus-a all-zero | IDENTICAL, 97 comparable, 0 divergent, joint_fail(a+b)=0 | IDENTICAL, 97 comparable, 0 divergent, joint_fail(a+b)=0 | exact-hold 35/35, 0 failures, blocks 1/1, C-semantic | 35/35, 0 failures, blocks 1/1, C-semantic | FIXED (C twin only) |
| 0x081cd370 | 0x0832665c | corpus-a all-zero | IDENTICAL, 97 comparable, 0 divergent, joint_fail(a+b)=0 | IDENTICAL, 97 comparable, 0 divergent, joint_fail(a+b)=0 | exact-hold 35/35, 0 failures, blocks 1/1, C-semantic | 35/35, 0 failures, blocks 1/1, C-semantic | FIXED (C twin only) |

Corpus c untestable in every run (no harvest supplied), as in
Phase 1-E. Acceptance met in full for both records: fn_diff
IDENTICAL AND joint_fail(a+b)==0 AND gate exact-hold, both
geometries.

## Shared root cause (proven from the bytes, both records)

Stock (14 B each): `push {r0, r1, r4, lr}`; `movs r4, #0`
(0x081cd35c) / `movs r4, #1` (0x081cd370); `str r4, [sp]`;
`bl 0x081cd560`; `add sp, #8`; `pop {r4, pc}`. The `str`
writes the constant into the pushed-r0 stack slot, which is
the callee's stack-passed argument: the callee at 0x081cd560
reads it back as `ldrb.w r4, [sp, #0x30]` after its own
48-byte frame (push.w 28 B + sub sp,#0x14) and branches on it
(`cmp r4, #0` / `cmp r4, #1` at 0x081cd588/0x081cd590/
0x081cd594). The exit from the wrapper itself is a true BL
followed by a pop-pc return.

The runner's callee model (ae2_probe.py, Task EB/DZ): a call
exit (BL/BLX) is abstracted identically for stock and
candidate — PC := LR, modelled return — while a NON-call exit
(a tail branch) is NOT abstracted: the target body executes
from the image (Task OS repair of the NX blind spot).

The C twins render the call as the function's last action
(`return ext_081cd560(...)` after the frame reload, whose
result was dead). GCC 13 at -Os therefore sibling-called it.
The compiled C blobs (fn_diff's own compile path, pre-fix)
end: frame stores merged to a single `str [sp, #0x3f0]`,
`add.w sp, sp, #0x800`, `pop {r4, r5, r6, r7}`, then
`b.w 0x081cd560` — a tail branch with SP restored to the
entry value. Under the runner that branch executes the real
callee with its stack argument read from caller-leftover
stack at the entry SP, not the constant, and its real return
replaces the modelled one. The Rust ports call with a true
BL in both geometries, so they pass everywhere — exactly the
Phase 1-E signature (39 reported divergent cases, all
c_status=fail / r_status=pass, "r0 differs"; per-corpus
tallies: corpus a 35/35 divergent, corpus b 62/62 divergent).
This is why the Phase 1-F asm audit cleared both twins: the
source renders exits/tables/pools/callees correctly; the
defect exists only in the compiled blob's exit form, the
same invisibility class as the frame mechanism, different
mechanism (compiler sibling-call, not a frame read).

Minimized case (both records): fn_diff corpus-a case
all-zero (r0=r1=r2=r3=0, zero formed image) — the records
take four scalar args and no pointer structure, so all-zero
is the smallest seeded input, and it already diverges.
Ground-truth read-out (ae2 Python reference, diagnosis only,
no verdict taken from it; `p1h/repro.py values`): stock
r0 = 0x30003800 (modelled callee return), Rust r0 =
0x30003800, C r0 = 0xffffffff (the real callee's return on
the leftover stack argument). Post-fix read-out: stock = C =
Rust = 0x30003800 on the same case.

## The fix (C twins only, one line of code each)

In `decomp/src/app/081c/app_fn_081cd35c.c` and
`app_fn_081cd370.c`, the post-call frame reload
`r4 = *(uint32_t *)(_frame + 1016);` became
`r4 = *(volatile uint32_t *)(_frame + 1016);`, with a comment
naming the reason. The volatile reload must complete after
the call returns, so the frame stays live across the call
and GCC cannot sibling-call it. The compiled blobs after the
fix (fn_diff compile path, `p1h/blob-*-after.txt`): push
{r4, r5, r6, r7, lr}; the constant store at frame+1008 kept
(`str [sp, #0x3f0]` = 0 / 1 respectively, modelling stock's
`str r4, [sp]`); `bl 0x081cd560`; volatile reload
`ldr [sp, #0x3f8]`; pop-pc return. No tail branch remains.
Blob sizes 40 B → 44 B (0x081cd35c) and 42 B → 46 B
(0x081cd370); size is not an acceptance leg for the C twin
(the gated fit build is the Rust port's, unchanged).

## Re-verification (fresh runs, this phase; `p1h/verify.py`)

Per record, standing build, production Blood daemon
(AE2RUN_BIN unset), exactly the Phase 1-E acceptance:

- Relocated gate (oa_gate_driver.py at the P1-D cave):
  comparable 35/35 = baseline, failures 0, blocks 1/1,
  verdict C-semantic = baseline tier — exact-hold, both
  records.
- Relocated fn_diff (oa_fn_diff.py at the cave, corpora
  a,b,c): IDENTICAL, comparable 97 (a 35 + b 62), divergent
  0, joint_fail(a+b) = 0, both records.
- In-place gate (fw_opt_driver_rs.py at the entry): 35/35,
  0 failures, blocks 1/1, C-semantic, both records.
- In-place fn_diff (fn_diff_test.py): IDENTICAL, comparable
  97, divergent 0, joint_fail(a+b) = 0, both records.
- Asm checklist re-run for the affected path (the call
  exit): compiled C twin now exits the call via BL to the
  single stock callee 0x081cd560 and returns via pop-pc,
  matching the Phase 1-F checklist rows for both records
  (exit "return pop pc", callee 0x81cd560, no TBB/TBH, no
  register-indirect transfer, no literal pool in span) —
  unchanged from P1F except that the compiled exit form now
  matches the source render it audited.

## Notes for the coordinator

- The S705 EK twins (`src/app/081c/fn_081cd35c__081cd35c.c`,
  `fn_081cd370__081cd370.c`) carry the same
  `return ext_081cd560(...)` shape with the stack store
  rendered as a dead local; they belong to a different
  image/proof chain and were NOT touched. Flagged here as an
  observation only.
- Any other record whose C twin ends in a bare
  `return ext_...(...)` with only dead frame work after it is
  a candidate for the same compiled-sibcall class; the
  source-level asm audit cannot see it — only the compiled
  blob's exit form or fn_diff can. Not surveyed in this
  phase (out of scope).

Skipped: no Rust source touched (diagnosis proved the ports
do not share the defect: BL exit in both geometries, pass on
all 97 comparable cases pre- and post-fix); ledger untouched
per brief.
