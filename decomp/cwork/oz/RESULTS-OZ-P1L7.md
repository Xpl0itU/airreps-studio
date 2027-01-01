# RESULTS-OZ-P1L7 — Task OZ Phase 1-L7: fix Block-4 shard 6's seven genuine defects convicted by ASM-AUDIT-P1K6

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l7/` (verify.py +
verify-<tag>.json + gate/fndiff logs for both geometries,
blob_check.py + blob-after.txt, blob_full.py +
blob-full.txt, directed.py + directed-prefix.log +
directed-postfix.log + per-record directed-08279960
logs, diag_08279960.py ground-truth diagnosis, and
fixed-src/ — the transcription copies of all seven
records' fixed sources). Ledger and census untouched.
Corpus c untestable in every run (no harvest supplied),
as in P1-J6. Out of scope and untouched: 0x082e6690,
shard-7 records and p1j7 files.

## Verdict: 4 FIXED-and-provable, 1 FIXED-with-named-residue, 2 PULLED

| addr | cave (P1-J6) | pre-fix (P1-J6) | post-fix relocated gate | post-fix fn_diff (relocated + in-place) | directed leg | blob re-check | disposition |
|---|---|---|---|---|---|---|---|
| 0x082263f0 | 0x8377750 | gate 0/45, 34 failures, blocks 0/3; fn_diff IDENTICAL, joint 97 | **45/45 comparable, 0 failures, blocks 3/3, C-semantic — exact_hold True** | IDENTICAL, 107 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs | both blobs exit `b.w 0x82263bc` = stock tail form; riding 0x81e0c2c sibcall gone (now `bl`) | **FIXED** |
| 0x082d4a34 | 0x83782fc | gate 0/22, 21 failures, blocks 0/7; fn_diff IDENTICAL, joint 94 | **22/22 comparable, 0 failures, blocks 7/7, C-semantic — exact_hold True** | IDENTICAL, 95 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (live registers r0/r1, masked capture) | both blobs exit `b.w 0x82d11a0` = stock tail form | **FIXED** |
| 0x0829bda2 | 0x8378598 | gate 0/21, 21 failures, blocks 0/1; fn_diff IDENTICAL, joint 82 | **21/21 comparable, 0 failures, blocks 1/1, C-semantic — exact_hold True** | IDENTICAL, 82 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (live registers r0/r1, masked capture) | both blobs exit `b.w 0x82d11a0` = stock tail form | **FIXED** |
| 0x08279960 | 0x83772e4 | gate 23/29, 0 failures, blocks 7/13; fn_diff IDENTICAL, joint 0 | 23/29 comparable, **0 failures**, blocks 7/13, coverage-partial — comparable capped (see record note) | IDENTICAL, 85 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (call_model-steered main exit) | both blobs exit `b.w 0x8279918` = stock tail form | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x0825fa00 | 0x8377d18 | gate PASS 128/128, fn_diff IDENTICAL, joint 0 — defect gate-invisible (K6 §2.5) | **128/128 comparable, 0 failures, blocks 10/10, C-semantic — exact_hold True** | IDENTICAL, 258 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (dispatch capture at 0x824aa70) | both blobs exit `b.w 0x824aa70` = stock tail form | **FIXED** |
| 0x082d1942 | 0x83784b0 | gate 0/29, 0 failures (26 candidate-nonreturn), blocks 0/5; fn_diff DIVERGENT, joint 2, 61 divergent | 33/29 comparable, **0 failures**, blocks 3/5, coverage-partial — see residue | **IDENTICAL** (pre-fix DIVERGENT), 66 comparable, 0 divergent, **joint 0** (both geometries) | FAIL (C 1/2, RS 0/2) → **PASS 2/2** both legs (matched-tail capture + mismatch cap5) | RS blob: mismatch mid call now `bl 0x83091c0` @0x82d19ba + reload + pop-pc; null-link `b.w 0x83091c0` = stock form (both blobs); matched exit `b.w 0x8309150` = stock form | **FIXED-with-named-residue** |
| 0x08266534 | 0x8377140 | gate 115/134, 0 failures (steering case nonreturn), blocks 11/12; fn_diff IDENTICAL, joint 1 | 116/134 comparable, **0 failures**, blocks 12/12, C-semantic — comparable capped (see record note); the steering case itself is comparable and passing (joint 1 → 0) | IDENTICAL, 246 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (cap5 form over 0x8309e10, steering inputs) | both blobs: `bl 0x8309e10`, no tail `b.w` to the veneer; stack argument stored at [sp] before the call in both; loop log call's three stack arguments stored in both (`blob-full.txt`) | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |

Each fix below is a deliberate divergence from the twins'
prior behaviour toward stock, on a demonstrated-bug case:
the demonstration is ASM-AUDIT-P1K6's minimized joint
signature for the record (cited per record), reproduced
pre-fix in this phase by the directed legs (all FAIL
pre-fix in the convicted leg) and by the pre-fix joint
counts (all → 0 post-fix). Tail-entry registers were
re-derived from the stock bytes in this phase, and every
tail target was byte-checked for which entry registers it
actually reads; dead registers are named per record. One
register value in the first transcription was corrected
from the directed/diag evidence before landing
(0x08279960 tail r3, per its record note). No
chain-REFUSED idioms were used. C twins fixed first, Rust
ports mirrored; the six C twins that lived only in the lz
cache are restored at the in-tree paths fn_diff prefers
(`src/app/<bank>/app_fn_<addr>.c`, byte-identical to the
lz-cache text except the header standing and the fix) for
the five standing records; the two PULLED records' C twins
were removed again with the revert (their standing source
remains the lz cache, as before this phase).

## Record 1 — 0x082263f0: tail to the sibling initialiser 0x82263bc restored (both sources) — FIXED

Conviction (K6 §2.1): stock has no return exit; after the
0x81e0c2c call it runs `pop.w {r3, r4, r5, r6, r7, lr}` and
exits `b.w 0x82263bc`, whose 0/−1 result is the record's
return; both sources returned the 0x81e0c2c result.
Demonstration: 97 joint cases — 95 `r0 differs` + 2
candidate-nonreturn (the riding blob sibcall of 0x81e0c2c).
Fix: both sources bind the 0x81e0c2c result and end
`return ext_082263bc(res, a1, a2, a3);` /
`ext_082263bc(res, a1, a2, a3)`. Byte-check of the target:
it reads no entry register (it loads its own r0 from its
pool word and uses r3 as scratch), so all four carried
values are stock-state, not load-bearing. Blob re-check:
the riding sibcall is gone — both blobs now reach
0x81e0c2c by `bl` and exit `b.w 0x82263bc`, stock's form;
the directed capture at 0x82263bc passes 2/2 post-fix, so
no sibcall exit to either callee remains.

## Record 2 — 0x082d4a34: tail to the finaliser 0x82d11a0 (r1 = 6) restored (both sources) — FIXED

Conviction (K6 §2.2): sole exit `mov r0, r6; movs r1, #6;
pop.w; b.w 0x82d11a0`; both sources ended `return a0;`.
Demonstration: 94 joint cases — 92 `r0 differs`, 2
`memory writes differ` (the finaliser's byte writes).
Fix: both sources end `return ext_082d11a0(a0, 6, a2, a3);`.
Byte-check of the target: it reads r0/r1 only (r3 is
computed from r1, r2 is set on every path before use), so
a2/a3 are dead carries. Directed capture is masked to the
live pair {r0, r1}.

## Record 3 — 0x0829bda2: tail to the finaliser 0x82d11a0 (r1 = 0) restored (both sources) — FIXED

Conviction (K6 §2.3): sole exit `mov r0, r4; movs r1, #0;
pop.w; b.w 0x82d11a0`; both sources ended `return a1;`. The
count>1 branch of the finaliser (taken with r1 = 0, whose
count−1 wraps) still writes its two bytes and calls
0x8308dd0 — that branch is the callee's own body and is
preserved exactly by restoring the tail call itself; the
record's own preceding writes and calls are untouched.
Demonstration: 82 joint cases — 80 `r0 differs`, 2
`memory writes differ`.
Fix: both sources end `return ext_082d11a0(a1, 0, a2, a3);`
(r0/r1 live at the target, r2/r3 dead — record 2's
byte-check).

## Record 4 — 0x08279960: main-exit tail to the sibling handler 0x8279918 restored (both sources) — PULLED

Conviction (K6 §2.4, reclassified from testability): every
non-early-out path converges on `mov r3, r8; mov r2, sb;
mov r0, r5; movs r1, #5; pop.w; b.w 0x8279918`; both sources
returned a0 on that path. The two early-out FAIL_CODE
returns are stock's own pop-pc exits and are untouched.
Demonstration: the directed leg (the gate showed 0 failures
pre-fix because stock's tail execution goes non-comparable
on the lost cases — the comparable-cap shape the brief
predicted for this record).
Fix: both sources end
`return ext_08279918(a0, 5, buf + 9, h + 4);` — all four
registers live at the target (it moves r1→r7, r2→r4,
r3→r5, r0→r6 before any write). Register correction: the
brief's paraphrase named r3 = alloc+4; the bytes say
otherwise — r8 is computed before the alloc call as
`add.w r8, r1, #4` @0x08279998 with r1 = the halfword at
a1+2, while sb = alloc result + 9 (`add.w sb, r0, #9`
@0x08279a4). The first transcription's directed run failed
on exactly this register (ground-truth diag
`diag_08279960.py`: stock r3 = 0x14 = h+4, candidates
0x12345004); the corrected form passes 1/1 in both legs.
Directed construction: call_model steers the builder
callee 0x8282a20 to return 1 and the alloc callee
0x8281af0 to return a fixed nonzero value, so the main
exit is reached deterministically.
**Missing leg — exact-hold comparable count.** Post-fix
the relocated gate has 0 failures and fn_diff is
IDENTICAL with joint 0 in both geometries, and the
directed leg passes — but comparable stays 23 against the
baseline 29 and blocks 7/13, exactly the pre-fix standing:
on the main-exit cases the stock side tail-executes the
sibling handler's body and goes non-comparable, so no
source can reach comparable ≥ baseline at this gate. The
baseline 29 was measured under the pre-repair runner
(K6 §7). Disposition: PULLED. The fix is preserved in
this phase's transcription commit and in
`p1l7/fixed-src/` + `p1l7/directed.py`'s case set; the
sources are reverted to their pre-fix standing.

## Record 5 — 0x0825fa00: PASS-side success-path tail to the dispatch 0x824aa70 restored (both sources) — FIXED

Conviction (K6 §2.5): on the success path, after the
closing 0x824b548 call returns nonzero, stock runs
`pop.w {r3, r4, r5, lr}; movs r0, #1; b.w 0x824aa70`;
both sources ended `return 1;` — the dispatch's first
argument returned as if it were the result. Gate-invisible
pre-fix (128/128 PASS), as K6 records.
Fix: both sources end
`return ext_0824aa70(1, 0x060BB93C, 0, a3);`. Byte-check
of the dispatch: it reads r0 only (the table index); r1
is the closing call's pool argument, r2 = 0, r3 = the
entry a3 restored by stock's pop — stock-state carries.
Proof, as the brief requires for this record: the
directed capture leg at 0x824aa70 FAILs 0/1 pre-fix →
PASSes 1/1 post-fix in both legs (capture never written
pre-fix; arrival registers match stock post-fix), PLUS
the relocated gate holds exact-hold post-fix (128/128,
0 failures, blocks 10/10) and fn_diff is IDENTICAL with
joint 0 in both geometries.

## Record 6 — 0x082d1942: matched-path tail 0x8309150 restored (both sources) + Rust mismatch-path sibcall removed (port only) — FIXED-with-named-residue

Convictions (K6 §4): (i) shared — both sources drop the
matched-path tail `mov r0, r4; pop.w; b.w 0x8309150`
@0x082d1984 (the record's 2 joint cases, both `r0
differs`); (ii) port-only — the Rust port's `return mid;`
put the mismatch-path mid call to the veneer 0x83091c0 in
tail position, so the Rust blob tore its frame down and
`b.w 0x83091c0`, executing the RAM body at 0x04003452 with
the entry SP where stock BLs at SP−16 (all 61 divergent
cases c pass / r nonreturn).
Fix (i): both sources end the matched path with
`return ext_08309150(link, head_field, 0, a3);` (C twin:
the mid call's register state r1/r2/r3 at that point).
Fix (ii), Rust only: the mid result is bound and a
volatile post-call reload (`read_word(a0)` — the head
word the record itself just cleared) is taken before the
return, the P1-H form in Rust; the compiled blob now
reaches the mismatch mid call by `bl 0x83091c0`
@0x82d19ba, followed by the reload and a pop-pc return
(`blob-full.txt`). The C twin changes only for defect
(i): its null-link sibcall is stock's own form and is
untouched — the C blob still exits that path by
`b.w 0x83091c0`, exactly as stock does, and the C source
diff is confined to the 0x8309150 declaration and the
matched-path return.
Proof, as the brief requires: fn_diff DIVERGENT → 
IDENTICAL with the 61 divergent cases passing (66
comparable, 0 divergent, joint 2 → 0, both geometries);
blob re-check shows `bl 0x83091c0` on the mismatch path
and no sibcall exit to either veneer except the
stock-form null-link tail; directed legs PASS 2/2 in
both legs (matched-tail capture at 0x8309150, FAIL both
legs pre-fix; mismatch cap5 form over 0x83091c0, RS FAIL
pre-fix / C PASS pre-fix — the port-only signature —
both PASS post-fix).
**Named residue — gate block coverage.** Post-fix the
relocated gate has comparable 33 ≥ baseline 29 and
0 failures, and fn_diff is IDENTICAL with joint 0 in
both geometries — but blocks are 3/5 (tier
coverage-partial): the two uncovered blocks are the
tail-exit blocks, whose cases go non-comparable on the
stock side when it tail-executes the veneer RAM bodies
(the null-link and matched tails), so their coverage
cannot form at this gate for any source. Every
comparable case passes in every leg. The sources stand
at the fixed state; the residue is those two blocks.

## Record 7 — 0x08266534: compiled sibcall of the log veneer 0x8309e10 removed + r3/stack arguments restored (both sources) — PULLED

Conviction (K6 §3): sources clean at the exit, but both
compiled blobs sibcalled the early log call 0x8309e10
(veneer → RAM body 0x04003a6c) where stock BLs and
returns, with the frame torn down and stock's stack-passed
input byte (`str r5, [sp]` @0x08266552) lost; secondary
source findings at the same call — the stack argument
dropped in both sources (r3 in stock is the stored byte,
`ldrb r3, [r6, #0xf]`, which the sources already carried;
the dropped piece was the fifth, stack-passed argument) —
and the loop path's 0x8309260 log call likewise drops its
stack arguments in stock form (`str r3, [sp]` and
`strd r5, r0, [sp, #4]` @0x0826658e–96, K6 §5 note 4).
Demonstration: the sole joint case, the steering case
(arg0=0x4, arg1=0x0, arg2=0x2), both legs nonreturn
pre-fix.
Fix: both sources declare `ext_08309e10` with five
parameters and call it (0x08339008, 0x060C294D, 2,
stored_byte, input_byte) in the P1-H form (bind the
result, volatile post-call frame reload — C over a local
`_frame` anchor, Rust `read_byte(BLOCK + 15)`), and
declare `ext_08309260` with seven parameters, passing
the loop call's stack arguments (reloaded halfword,
input byte, halfword) in both sources. Post-fix blobs:
both reach 0x8309e10 only by `bl`, the stack argument is
stored at [sp] immediately before the call in both, and
both loop-call stack stores are present (`blob-full.txt`).
The steering case is comparable and passing post-fix:
gate failures 0 with no fail_detail, fn_diff joint
1 → 0, directed cap5 leg FAIL 0/1 → PASS 1/1 in both
legs (the directed case uses the steering inputs with
the stored byte poked to 2, the value the gate's joint
steering forms).
**This fix supersedes the record's NV Phase-2
optimisation keep**: that keep was measured under the
pre-repair tail-blind runner, under which the compiled
form's sibcall exit was abstracted exactly as a BL is
now (K6 §3.2, the 0x082954dc precedent in P1-L5A). The
old keep is not evidence for or against the fix.
**Missing leg — exact-hold comparable count.**
Post-fix: gate 0 failures, blocks 12/12, tier C-semantic;
fn_diff IDENTICAL joint 0 in both geometries — but
comparable is 116 against the baseline 134. The gate
formed only 115 comparable cases even pre-fix (P1-J6);
the remaining cases go non-comparable on the stock side
under the repaired runner (its log-veneer tail chains
execute RAM bodies the formed corpora do not model), so
comparable ≥ 134 cannot be reached by any source at
this gate. The baseline 134 was measured under the
pre-repair runner (K6 §7). Disposition: PULLED, fix
transcribed in this phase's transcription commit and in
`p1l7/fixed-src/`, sources reverted to pre-fix standing.

## Landing

- Transcription commit (on `oz-expansion`): all seven
  records' fixes, C twins first + Rust mirrors, including
  the six C twins restored at in-tree paths, plus the
  p1l7 evidence.
- FIXED / FIXED-with-named-residue records' sources stand
  at the fixed state (5 records): `decomp/src/app/0822/
  app_fn_082263f0.c`, `decomp/src/app/082d/app_fn_082d4a34.c`,
  `decomp/src/app/0829/app_fn_0829bda2.c`,
  `decomp/src/app/0825/app_fn_0825fa00.c`,
  `decomp/src/app/082d/app_fn_082d1942.c` (standing in-tree
  path, defect (i) only) and their Rust mirrors.
- PULLED records (0x08279960, 0x08266534): sources
  reverted to pre-fix standing in the commit following
  the transcription; the fixes survive in the
  transcription commit, in `p1l7/fixed-src/`, in the
  per-record notes above, and in `p1l7/directed.py`'s
  case sets. (P1-L5A / P1-L6 precedent.)
- Evidence: `decomp/cwork/oz/p1l7/`. Ledger untouched.
  Nothing published, nothing flashed.

## Count

**4 of 7 FIXED-and-provable** (0x082263f0, 0x082d4a34,
0x0829bda2, 0x0825fa00); **1 FIXED-with-named-residue**
(0x082d1942 — gate blocks 3/5, comparable 33 ≥ baseline
29, 0 failures, fn_diff IDENTICAL with the 61 divergent
cases passing, joint 0, directed 2/2); **2
PULLED-with-missing-leg** (0x08279960 — comparable
23 < baseline 29; 0x08266534 — comparable 116 < baseline
134; both fixes asm-correct and directed-proven, joint
0, 0 failures, but the exact-hold comparable count is
unreachable past their stock-side tail executions).

Skipped: no re-audit of the other 53 P1-K6 records (out
of scope; P1-K6 cleared them); 0x082e6690 and all
shard-7 / p1j7 files untouched per the brief.

Token-savers: rtk 5 calls, ctx 0 calls
