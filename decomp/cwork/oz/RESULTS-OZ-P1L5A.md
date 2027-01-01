# RESULTS-OZ-P1L5A — Task OZ Phase 1-L5A: fix Block-4 shard 4's eleven shared source-level defects convicted by ASM-AUDIT-P1K4

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l5a/` (verify.py +
verify-<tag>.json + gate/fndiff logs for both geometries,
blob_check.py + blob-after.txt + blob-082603a0-full.txt,
directed.py + directed-prefix.log +
directed-postfix.log + per-record directed-<tag>-*.log,
diag_08202eb8.py diagnosis). Ledger and census untouched.
Corpus c untestable in every run (no harvest supplied),
as in P1-J4. Out of scope and untouched: the shard-4
sibcall four + 0x082de898 (P1-L5B, landed c67e878fb on
top of this phase's fix commit), 0x08353534, p1j5/ files.

## Verdict: 8 FIXED-and-provable, 3 PULLED

| addr | cave (P1-J4) | pre-fix (P1-J4) | post-fix relocated gate | post-fix fn_diff (relocated + in-place) | directed leg | blob re-check | disposition |
|---|---|---|---|---|---|---|---|
| 0x081d6a90 | 0x8372d5c | gate 0/35, 35 failures, blocks 0/1; fn_diff IDENTICAL, joint 97 | **35/35 comparable, 0 failures, blocks 1/1, C-semantic — exact_hold True** | IDENTICAL, 97 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs | both blobs: `bl 0x81d5eb8`, exit `b.w 0x81d6a4c` = stock tail form (riding sibcall also gone) | **FIXED** |
| 0x08202eb8 | 0x8374678 | gate 0/80, 1 failure, blocks 0/4; fn_diff IDENTICAL, joint 10 | 2/80 comparable, **0 failures**, blocks 4/4, C-semantic — comparable capped (see record note) | IDENTICAL, 12 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (full r0–r3 capture) | both blobs exit `bx r3` = stock form | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x08204fc4 | 0x83741f4 | gate 5/122, 1 failure, blocks 2/5; fn_diff IDENTICAL, joint 131 | 10/122 comparable, **0 failures**, blocks 5/5, C-semantic — comparable capped (see record note) | IDENTICAL, 140 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs | both blobs exit `b.w 0x81fa474` = stock tail form | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x0822ba44 | 0x8373b38 | gate 0/113, 103 failures, blocks 0/9; fn_diff IDENTICAL, joint 233 | **113/113 comparable, 0 failures, blocks 9/9, C-semantic — exact_hold True** | IDENTICAL, 243 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs | both blobs exit `b.w 0x822b738` | **FIXED** |
| 0x08255fd8 | 0x83742fc | gate 0/87, 79 failures, blocks 0/5; fn_diff IDENTICAL, joint 214 | **87/87 comparable, 0 failures, blocks 5/5, C-semantic — exact_hold True** | IDENTICAL, 222 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 1/3 → **PASS 3/3** both legs (the 1 pre-fix pass is the state-6 sanity case) | both blobs exit `b.w 0x8255ca0` and `b.w 0x8256e10` | **FIXED** |
| 0x0825d288 | 0x8373680 | gate 3/103, 100 failures, blocks 6/6; fn_diff IDENTICAL, joint 229 | **103/103 comparable, 0 failures, blocks 6/6, C-semantic — exact_hold True** | IDENTICAL, 233 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 1/2 → **PASS 2/2** both legs (the 1 pre-fix pass is the a0=0 sanity case; capture covers the callee's writes) | both blobs exit `b.w 0x8244074` on the a0≠0 path only | **FIXED** |
| 0x082603a0 | 0x8373cec | gate 0/103, 103 failures, blocks 0/3; fn_diff IDENTICAL, joint 233 | **103/103 comparable, 0 failures, blocks 3/3, C-semantic — exact_hold True** | IDENTICAL, 233 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs | both blobs exit `b.w 0x81fa474`; the 0x8309920 stack argument is in both compiled forms (C `str r3, [sp]`, RS `str r5, [sp]`, `blob-082603a0-full.txt`) | **FIXED** |
| 0x082867b0 | 0x8373e9c | gate 86/88, 1 failure, blocks 5/7; fn_diff IDENTICAL, joint 43 | **88/88 comparable, 0 failures, blocks 7/7, C-semantic — exact_hold True** | IDENTICAL, 224 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs (field=0 and field=0x500 cases; capture replaces the callee, so its arrival registers are observed directly) | both blobs exit `b.w 0x8286768` | **FIXED** |
| 0x082954dc | 0x8372e7c | gate 0/104, 3 failures, blocks 0/4; fn_diff IDENTICAL, joint 9 | 3/104 comparable, **0 failures**, blocks 3/4, coverage-partial — comparable capped (see record note) | IDENTICAL, 9 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs | both blobs: `bl 0x81fc310`, exit `b.w 0x82832ec` = stock tail form (riding log-call sibcall also gone) | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x081d4440 | 0x8372564 | gate 121/122, 0 failures, blocks 12/13; fn_diff IDENTICAL, joint 1 | **122/122 comparable, 0 failures, blocks 13/13, C-semantic — exact_hold True** | IDENTICAL, 252 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (call_model-steered v=0 case = K4's joint case; pre-fix both legs nonreturn-fault, exactly K4 §2.10's signature) | both blobs exit `b.w 0x81dd85c` on the a0=5 path; the a0∈{3,4} `b.w 0x81d40b0` remains stock form | **FIXED** |
| 0x0836173c | 0x8373e3c | gate 54/54 exact-hold; fn_diff IDENTICAL, joint 4 | **54/54 comparable, 0 failures, blocks 11/11, C-semantic — exact_hold True** | IDENTICAL, 134 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (formed walk: tag=0x40, count=2, node2 flag even — stock returns 0, pre-fix twins returned 1) | no callees; loop form unchanged | **FIXED** |

Each fix below is a deliberate divergence from the twins'
prior behaviour toward stock, on a demonstrated-bug case:
the demonstration is ASM-AUDIT-P1K4's minimized joint
signature for the record (cited per record), reproduced
pre-fix in this phase by the directed legs (all FAIL
pre-fix, PASS post-fix, both legs) and by the pre-fix
joint counts (all → 0 post-fix). Tail-entry registers
were re-derived from the stock bytes in this phase, and
every tail target was byte-checked for which entry
registers it actually reads; dead registers are named
per record. No chain-REFUSED idioms were used. C twins
fixed first, Rust ports mirrored; the ten C twins that
lived only in the lz cache are restored at the in-tree
paths fn_diff prefers (`src/app/<bank>/app_fn_<addr>.c`,
byte-identical to the lz-cache text except the header
standing and the fix).

## Record 1 — 0x081d6a90: tail to 0x81d6a4c restored (both sources) — FIXED

Conviction (K4 §2.1): stock's 27-call chain ends
`pop.w {r3, lr}`, exit `b.w 0x81d6a4c` with r0 = the
chain's last result, r3 = the restored entry a3; both
sources plain-returned the last result. Demonstration:
all 97 joint cases fail `r0 differs`.
Fix: both sources end `return ext_081d6a4c(v, a1, a2,
a3);` / `ext_081d6a4c(v, a1, a2, a3)`. The target reads
r0/r1 (it pushes both) and writes r2/r3 before use, so
the carried a2/a3 are stock-state-exact, not load-bearing.
Directed: capture at 0x81d6a4c, all-zero and
distinct-a1/a2/a3 cases.

## Record 2 — 0x08202eb8: register-indirect tail `bx r3` restored (both sources) — PULLED

Conviction (K4 §2.2): stock exits `bx r3`, r3 =
word[result+0x14], with r0 = the table byte, r1 = 0;
both sources returned the byte. Demonstration: 10 joint
cases across `r0/r4/r5/r6 differs` and one memory-writes
case.
Fix: both sources read the target word once and call
through it — C by function-pointer cast, Rust by the
0x081cc874 port's scoped transmute form — with
(val, 0, 0, target): r3 = the target itself is exact
(stock loads it into r3 last); r2 is dead post-call
leftover (its last architectural value in stock is the
0 set before the log call; the target's provenance is
data, so no stronger claim is made). Directed: the
lookup callee is modelled (run_case call_model) to
return a RAM result whose +0x14 word points at the
capture stub (thumb bit set); the full r0–r3 capture
matches stock, FAIL pre-fix → PASS post-fix. (An earlier
construction that poked a return-stub over the lookup
callee faulted identically on stock and both candidates
— call exits to known callees are abstracted before the
image bytes execute; `diag_08202eb8.py` records the
diagnosis, ground-truth only.)
**Missing leg — exact-hold comparable count.** Post-fix
the relocated gate has 0 failures and blocks 4/4, and
fn_diff is IDENTICAL with joint 0 in both geometries —
but the corpora form only 2 adjudicable gate cases (12
fn_diff cases): on the rest the stock side tail-executes
through a formed pointer the harness cannot form, so no
source can reach comparable ≥ baseline 80 at this gate.
The baseline 80 was measured under the pre-repair runner
(K4 §7). Disposition: PULLED. The fix is preserved in
the transcription commit 3bb20fcc9 on this branch and
in `p1l5a/directed.py`'s case set; the sources are
reverted to their pre-fix standing for the follow-up
that can form comparable cases past a data-dependent
tail (formed-state / RAM-code model).

## Record 3 — 0x08204fc4: main-exit tail to 0x81fa474 restored (both sources) — PULLED

Conviction (K4 §2.3): the main exit is `pop.w {r3, r4,
r5, lr}`, r1 = pool 0x14207088, r0 = 0x13, `b.w
0x81fa474`; both sources returned 0x13. The early
log-veneer tail is carried and untouched. Demonstration:
131 joint cases, all `r0 differs`.
Fix: both sources end `return ext_081fa474(0x13,
0x14207088, a2, a3);`. Byte-check of the target: it
reads r0/r1 only (r2 is set inside before use, r3 is
an output scratch), so a2 is dead there and a3 matches
stock's restored r3. Directed capture stores only the
live pair {r0, r1} (the full-register capture compared
stock's post-call r2 leftover, which no source can
reproduce; the live pair matches exactly).
**Missing leg — exact-hold comparable count.** Post-fix:
gate 0 failures, blocks 5/5; fn_diff IDENTICAL joint 0
in both geometries with 140 comparable cases — but the
gate corpus forms only 10 adjudicable cases, so
comparable 10 < baseline 122 at the gate and exact-hold
cannot be reached by any source (the gate's remaining
cases do not complete on the original under the gate
model past the 0x81fa474 tail chain). Same class as
records 2 and 9 and as P1-L4's two PULLED records.
Disposition: PULLED, fix transcribed in 3bb20fcc9,
sources reverted to pre-fix standing.

## Record 4 — 0x0822ba44: tail to 0x822b738 restored (both sources) — FIXED

Conviction (K4 §2.4): main exit sets r1 = r5 (the saved
result), r0 = r4 (= a0), frame teardown, `b.w
0x822b738`; both sources returned a0 after the log call.
Demonstration: all 233 joint cases fail `r0 differs`.
Fix: both sources end `return ext_0822b738(a0, saved,
2, tag);` — stock's r2 = 2 and r3 = tag are carried
exactly; the target reads r0/r1 only. The Rust port's
discarded `_saved` local is renamed `saved` to carry it.

## Record 5 — 0x08255fd8: both dropped tails restored (both sources) — FIXED

Conviction (K4 §2.5): state ≤ 2 exits `b.w 0x8255ca0`
(r1 = 0xC, r0 = r2 = 0 — stock sets `movs r2, #0`
immediately before the pop) and state 3–5 exits `b.w
0x8256e10` (r0 = r5 = entry a2); both sources rendered
plain returns. Demonstration: all 214 joint cases fail
`r0 differs`.
Fix: the ≤2 path ends `return ext_08255ca0(0, 0xC, 0,
b);` (r3 dead at the target — it is overwritten from
the pool before use; b is stock's last r3 value); the
3–5 path ends `return ext_08256e10(a2, 0x060B1811, 1,
6);` (the target reads r0 only; the rest is stock's
register state at the branch). Directed: separate
capture slots per tail, state=1 / state=4 / state=6
(sanity) cases.

## Record 6 — 0x0825d288: tail to 0x8244074 restored (both sources) — FIXED

Conviction (K4 §2.6): on the r4≠0 path stock sets
r1 = 0, `pop.w {r4, lr}`, r0 = r1 = 0, exit `b.w
0x8244074`; both sources returned 0 after the chain.
Demonstration: all 229 joint cases fail `memory writes
differ (['win_00000000'])` — the skipped callee's writes.
Fix: both sources keep the plain return when a0 == 0
(stock's `beq` to the plain pop) and end `return
ext_08244074(0, 0, a2, a3);` otherwise. Byte-check of
the target: r1 is live (saved to r5 and forwarded),
r0 is its mode argument; r2/r3 are written before use
there. Directed capture stores the live pair {r0, r1};
the capture itself is the callee's memory write, so
the writes leg is observed, not just registers.

## Record 7 — 0x082603a0: tail to 0x81fa474 + dropped stack argument restored (both sources) — FIXED

Conviction (K4 §2.7): exit tail `b.w 0x81fa474` (r0 =
0x31, r1 = pool 0x14208150) dropped, and the 0x8309920
call's stack-passed argument 0x0825F9B1 (pool word,
stored at [sp] @0x082603be) also dropped.
Demonstration: all 233 joint cases fail `r0 differs`.
Fix: `ext_08309920` is declared with five parameters
(the in-tree 0x0833b188 precedent) and called with
0x0825F9B1 as the fifth, AAPCS stack argument, in both
sources; both sources end `return ext_081fa474(0x31,
0x14208150, 0, 0x1423B3D8);` (r2/r3 dead at the target,
per record 3's byte-check; r3 carries stock's last r3
value, the cell address). The stack argument is
modelled-call-invisible to every gate; its proof is
the compiled form: both blobs store the argument at
[sp] immediately before `bl 0x8309920`, exactly as
stock does (`blob-082603a0-full.txt`).

## Record 8 — 0x082867b0: tail to 0x8286768 restored (both sources) — FIXED

Conviction (K4 §2.8): main exit sets r0 = r4 (= a0),
frame teardown, `b.w 0x8286768`; both sources returned
the 0x8281eba path's a0. Demonstration: 43 joint cases,
all `r0 differs` — small because the callee returns its
argument on its common path.
Fix: both sources end `return ext_08286768(a0, 0, c2,
c3);` (mid2/mid3 in Rust). Byte-check of the target:
it reads r0 only (its [r0+8] chain and log branches
set r1–r3 themselves). Directed: the capture stub
replaces the callee, so the cases where the callee's
own work is observable are sidestepped by construction
— arrival registers are captured on the field=0 and
field=0x500 paths, FAIL pre-fix → PASS post-fix; the
callee's own work is additionally covered by the 43
joint cases, all passing in the re-gate.

## Record 9 — 0x082954dc: tail to 0x82832ec restored (both sources) — PULLED

Conviction (K4 §2.9): after the closing log call stock
restores its frame and exits `b.w 0x82832ec` (the
cluster lock-state reader); both sources returned the
log call's result. Demonstration: the 9 comparable
joint cases all fail `r0 differs`.
Fix: the C twin ends `return ext_082832ec(r0, r1, r2,
r3);` with the log call's register state; the Rust
port binds the log result and ends `ext_082832ec(
logged, LOG_ID, 1, code)`. Byte-check of the target:
it reads no entry register at all (it loads its global
and returns it, or tails to 0x81fc658), so the carried
values are stock-state, not load-bearing. Directed:
the capture stub proves arrival with a constant marker
and emulates the target's return (slot = marker +
global word), FAIL pre-fix → PASS post-fix.
**This fix supersedes the record's prior standings**:
the Task NE handover-cluster keep (NE-T3: 104
comparable, 0 failures, fw-opt route) and the NX
cluster leg both rest on runners that modelled this
callee; neither exercised the exit under tail-exec
(K4 §2.9). The old keep is not evidence for or against
the fix.
**Missing leg — exact-hold comparable count.**
Post-fix: gate 0 failures, fn_diff IDENTICAL joint 0
in both geometries — but only 3 adjudicable gate cases
form (blocks 3/4, tier coverage-partial), because the
stock side's tail execution depends on the cluster
global the formed corpora do not initialise (K4
§2.9), so comparable 3 < baseline 104 and exact-hold
cannot be reached by any source. Disposition: PULLED,
fix transcribed in 3bb20fcc9, sources reverted to
pre-fix standing.

## Record 10 — 0x081d4440: a0=5 tail to 0x81dd85c restored (both sources) — FIXED

Conviction (K4 §2.10, reclassified from testability):
on the a0 == 5 path with both guards set and the first
call's result v == 0, stock calls 0x830a300 and exits
`b.w 0x81dd85c` with r0 = that call's result; both
sources returned the 0x830a300 call. The a0∈{3,4} tail
to 0x81d40b0 was already carried and is untouched.
Demonstration: the single joint case
`joint@081d4470:arg0=0x5,glob0x14209b0a=0x1,
glob0x14209e74=0x1,ret0x81d341c=0x0`, candidate
nonreturn for both legs.
Fix: both sources bind the 0x830a300 result and end
`return ext_081dd85c(t, 0x06007B29, v, hw);`. Byte-check
of the target: it reads no entry register (it loads
its own log arguments), so all four are stock-state
carries. Directed: the same case formed with a
call_model steering the first callee's return to 0 —
pre-fix both legs fault nonreturn (the riding 0x830a300
sibcall executing the real body, K4 §4.4's form),
post-fix PASS 1/1.

## Record 11 — 0x0836173c: walk-loop counter provenance fixed (both sources) — FIXED

Conviction (K4 §3): stock carries r3 = byte & 0x11
into the walk loop (`ands r3, r3, #0x11` @0x08361748),
which is 0 exactly on the only reaching path; both
sources initialised the counter from the full tag byte
(C `uint32_t i = b;`, Rust `let mut index = tag;`).
Demonstration: the 4 formed joint cases (b-arg0-0,
b-gradptr-a0-20, b-gradptr-a2-1, b-gradptr-a2-4), all
`r0 differs`.
Fix: C `uint32_t i = b & 0x11u;`, Rust `let mut index
= tag & 0x11;` — the mask form, not a literal 0, so the
provenance matches stock's. Gate legs passed pre-fix
(the gate corpus never builds the walk structure);
the proof legs are fn_diff joint 4 → 0 and the
directed formed-walk case (tag=0x40, count=2, second
node's flag even: stock returns 0, pre-fix twins
returned 1 without visiting a node), FAIL pre-fix →
PASS post-fix in both legs.

## Landing

- Transcription commit 3bb20fcc9 (on `oz-expansion`):
  all eleven records' fixes, C twins first + Rust
  mirrors, including the ten C twins restored at
  in-tree paths.
- FIXED records' sources stand at that state (8
  records): `decomp/src/app/081d/app_fn_081d6a90.c`,
  `decomp/src/app/0822/app_fn_0822ba44.c`,
  `decomp/src/app/0825/app_fn_08255fd8.c`,
  `decomp/src/app/0825/app_fn_0825d288.c`,
  `decomp/src/app/0826/app_fn_082603a0.c`,
  `decomp/src/app/0828/app_fn_082867b0.c`,
  `decomp/src/app/081d/app_fn_081d4440.c`,
  `decomp/src/app/0836/app_fn_0836173c.c` and their
  Rust mirrors.
- PULLED records (0x08202eb8, 0x08204fc4, 0x082954dc):
  sources reverted to pre-fix standing in the commit
  following this phase's fix commit; the fixes survive
  in 3bb20fcc9, in the per-record notes above, and in
  `p1l5a/directed.py`'s case sets. (P1-L4 precedent.)
- Evidence: `decomp/cwork/oz/p1l5a/`. Ledger untouched.
  Nothing published, nothing flashed.

Skipped: no re-audit of the other 49 P1-K4 records
(out of scope; P1-K4 cleared them, and P1-L5B owns the
five remaining findings). The three PULLED records
await a gate that can form comparable cases past their
tail chains (formed-state / RAM-code model), not a
different fix — all three fixes are directed-proven
and fn_diff-clean as transcribed.

Token-savers: rtk 35 calls, ctx 0 calls
