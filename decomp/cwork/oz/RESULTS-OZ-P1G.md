# RESULTS-OZ-P1G — Task OZ Phase 1-G: fix the 8 ASM-AUDIT-P1F tail-class records (OC pattern)

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion`.
Method: OC pattern exactly — C twin fixed first, Rust port
mirrored, no silent divergence. Diagnosis: ASM-AUDIT-P1F
Block 2 (records 1–8). Re-gate per record: relocated gate
at its `oz-worklist-measured.csv` pack_fragment cave +
fn_diff corpora a,b,c via `p1g/run_gates.py` (production
daemon, no pin — `AE2RUN_BIN` unset throughout) plus the
directed capture-stub leg `p1g/directed.py` (OE
construction), which is the observing proof where the
standard gate is blind or case-starved. Acceptance:
exact-hold AND fn_diff IDENTICAL AND joint_fail(a+b) == 0
AND directed PASS. Corpus c untestable in every row (no
harvest supplied, same as P1AB/P1C). Ledger untouched.
Control: 0x0834615c fn_diff IDENTICAL (a 35/0/0, b 62/0/0)
— daemon healthy. Per-record accounts:
`p1g/account-<tag>.json`, logs `p1g/gate-<tag>.log`,
`p1g/fndiff-<tag>.json`, directed pre-fix logs
`p1g/directed-<tag>-prefix.log` (predecessor run),
post-fix `p1g/directed-<tag>-postfix.log`.

## Outcome: 6 FIXED-and-provable, 2 PULLED

| Record | Tail restored (tail-entry registers) | Directed pre → post | Relocated gate (baseline) | fn_diff a / b comparable, divergent, joint_fail | Asm re-audit | Disposition |
|---|---|---|---|---|---|---|
| 0x081ce4d0 | ext_08309dd0(toggled, a1, a2, 0x14206D4C) | FAIL 0/2 → PASS 2/2 both legs | 4 (35), 0 failures, blocks 1/1, C-semantic — comparable capped (see §7) | 4/0/0, 3/0/0, IDENTICAL, joint 0 | CLEAN (fix) | **PULLED** — exact-hold comparable leg unprovable |
| 0x081cee80 | ext_081cee50(a0, word@[0x142094D0], a2, **0x142094D0**) — correction, §8 | FAIL 0/2 → PASS 2/2 both legs | 1 (35), 0 failures, blocks 1/1, C-semantic — comparable capped (see §8) | 1/0/0, 2/0/0, IDENTICAL, joint 0 | CLEAN (fix) | **PULLED** — exact-hold comparable leg unprovable |
| 0x081cd36a | ext_081cd67c(a0, 0, a2, a3) | FAIL 0/2 → PASS 2/2 | 35 (35), 0 failures, blocks 1/1, C-semantic — exact hold | 35/0/0, 62/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |
| 0x081cd7ec | ext_081e5a60(entry regs unchanged) | FAIL 0/2 → PASS 2/2 | 35 (35), 0 failures, blocks 1/1, C-semantic — exact hold | 35/0/0, 62/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |
| 0x081ce434 | a0≤1 only: ext_081ce3d8(uxtb(a0), a1, a2, a3); a0>1 plain return kept | FAIL 2/4 → PASS 4/4 | 35 (35), 0 failures, blocks 3/3, C-semantic — exact hold | 35/0/0, 62/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |
| 0x081cb500 | byte0≠0: ext_081cb310(byte[a1+1], 0, a2, a3); byte0=0: ext_081cb3e8(byte[a1+1], 0, a2, a3) | FAIL 0/3 → PASS 3/3 | 28 (28), 0 failures, blocks 3/3, C-semantic — exact hold | 28/0/0, 67/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |
| 0x081d0134 | after the two calls: ext_081d00fc(a0, a1, a2, a3) | FAIL 0/2 → PASS 2/2 | 35 (35), 0 failures, blocks 1/1, C-semantic — exact hold | 35/0/0, 62/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |
| 0x0828d694 | ext_082665c0(0x142418F8, 0, 8, a3) — restores the 8-byte zero-fill | FAIL 0/2 → PASS 2/2 (standard gate was blind: 35/0 PASS pre-fix) | 35 (35), 0 failures, blocks 1/1, C-semantic — exact hold | 35/0/0, 62/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |

Pre-fix directed summaries are the predecessor's
`directed-<tag>-prefix.log` (every tail case FAILs in both
legs, "memory writes differ" — the capture slot is never
written); `directed.py` was re-created from those logs
(the predecessor's script was not saved) and validated by
reproducing the 0x081cd36a pre-fix FAIL exactly before
the post-fix runs.

## Per-record notes

### 1. 0x081cd36a — FIXED
Sole exit `b.w 0x081CD67C` after `movs r1, #0`. C twin
(`src/app/081c/app_fn_081cd36a.c`) and Rust mirror now
end in the tail call with r1 = 0. Pre-fix gate was
0 comparable / 35 failures; post-fix 35/0 exact hold.

### 2. 0x081cd7ec — FIXED
The record is a single `b.w 0x081E5A60`. Both sources
were `return a0`; both now tail-call with the entry
registers unchanged. Pre-fix gate 0/35 failures →
35/0 exact hold.

### 3. 0x081ce434 — FIXED
Two exits: a0>1 keeps `bx lr`; the a0≤1 path now
tail-calls 0x081CE3D8 with r0 = uxtb(a0). Directed
sanity cases (a0=0x100 — the >1 path — and a0=2) pass
before and after, confirming the no-tail path is
untouched. Pre-fix gate 33 comparable / 2 failures →
35/0 exact hold.

### 4. 0x081cb500 — FIXED
Both exits are tail branches (r0 = byte[a1+1], r1 = 0
on both: set explicitly on the ≠0 path, already the
loaded byte 0 on the =0 path). Two capture stubs
(0x081CB310 / 0x081CB3E8, separate slots) — directed
3/3. Pre-fix gate 0/28 failures → 28/0 exact hold.

### 5. 0x081d0134 — FIXED
After the unchanged 0x081D003C / 0x081D0004 calls, both
sources tail-call 0x081D00FC with the entry registers
(r0 = a0 restored from r4 in the C render, matching
stock's `mov r0, r4` before the pop). Pre-fix gate
1 comparable / 34 failures → 35/0 exact hold.

### 6. 0x0828d694 — FIXED
The sources performed stock's tail-argument setup
(r0 = 0x142418F8, r1 = 0, r2 = 8) and then returned,
dropping the fill. Both now tail-call 0x082665C0 with
(0x142418F8, 0, 8, a3). The standard gate was blind
pre-fix (35/0 PASS — the return value coincides with
the fill entry's return); the directed leg is the
observing proof: pre-fix FAIL 0/2, post-fix PASS 2/2,
gate stays 35/0 exact hold, fn_diff IDENTICAL joint 0.

### 7. 0x081ce4d0 — PULLED (fix asm-correct, one leg unprovable)
Fix as planned: toggle, then tail-call the 0x08309DD0
veneer with (toggled, a1, a2, 0x14206D4C). Directed leg
(the observing proof — the standard gate's comparable
set never convicts the veneer arrival): pre FAIL 0/2 →
post PASS 2/2 in both legs, capture words equal to
stock's, including r3 = 0x14206D4C. Post-fix relocated
gate: 0 failures, blocks 1/1, verdict C-semantic;
fn_diff IDENTICAL, joint_fail(a+b) 0. **Missing leg:
exact-hold comparable count.** The gate corpus forms
only 4 adjudicable cases for this record (pre-fix
account: 1 comparable + 3 failures = the same 4; the
ledger baseline 35 came from the fw-opt harness with
callee abstraction). On the remaining cases the
original itself does not complete under the gate model
— its tail chain leaves flash through the veneer to
RAM 0x0400163D — so no source can reach comparable ≥
baseline at this gate. The known RAM-veneer risk named
in the task. Sources reverted to stock standing; the
fix transcription is preserved in commit fcd2526 and
in `p1g/directed.py`'s case set for the follow-up that
can form comparable cases past the veneer (formed-state
/ RAM-code model).

### 8. 0x081cee80 — PULLED (fix asm-correct with one correction, one leg unprovable)
**Correction (asm wins over the brief's plan):** the
plan's fourth tail argument was entry a3. Stock loads
r3 from its pool word (0x142094D0) as its first
instruction, so tail-entry r3 = 0x142094D0, not a3.
The C twin passes its r3 local (the pool address —
correct as written); the Rust mirror first passed a3
and its directed leg failed on the captured r3
(0x30004400 vs stock 0x142094D0 in the debugging run);
corrected to the constant 0x142094D0, directed PASS
2/2 both legs. Post-fix relocated gate: 0 failures,
blocks 1/1, C-semantic; fn_diff IDENTICAL, joint 0.
**Missing leg: exact-hold comparable count** — the
gate corpus forms only 1 adjudicable case (pre-fix:
0 + 1 failure, the same single case); on the rest the
original does not complete (the tail target
0x081CEE50 consumes the formed word at 0x142094D0 and
calls the 0x08309260 veneer chain). Same disposition
as §7: sources reverted to stock standing, fix
transcription in commits fcd2526 + 4a4ad74.

## Asm re-audit (P1-B checklist, per record)
For every record: (a) exits in the fixed sources now
match stock's exit forms with the tail-entry registers
in the table above — for the 6 FIXED records this is
additionally proven by the directed capture words and
the full-corpus gates; (b) no TBB/TBH in any span;
(c) no register-indirect exit except 0x081ce4d0's
veneer `bx ip` (recorded in ASM-AUDIT-P1F, unchanged);
(d) pool words unchanged and matched (0x14206D4C,
0x142094D0, 0x142418F8); (e) callee sets now equal
stock's, including the tail-position callees
(0x0828d694's 0x082665C0 restored — its item (e)
finding closed). Verdict: CLEAN for the 6 FIXED
records; for the 2 PULLED records the fix itself
audits CLEAN but the records stay at stock standing
pending the missing gate leg.

## Process note
Mid-run the worktree was externally restored to its
21:09 UTC state once, wiping the first application of
these edits and the predecessor's `directed.py`; the
edits were re-applied, committed immediately
(fcd2526, 4a4ad74), and `directed.py` re-created and
validated against the predecessor's pre-fix logs.
Unrelated pre-existing working-tree changes in this
worktree (P1-C source reverts and doc deletions by
another workstream) were left untouched throughout.
