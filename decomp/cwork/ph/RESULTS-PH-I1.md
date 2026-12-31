# RESULTS-PH-I1 — fix of record 0x0828f5bc (Rust port only defect)

Task PH item 1 worker shard report to the PH coordinator,
2027-01-01. Emulator/harness work only; nothing flashed, no
package bytes modified. Worktree `~/workspace/airreps/ph-wt`,
branch `ph-followups` off origin/main `37fc7270e`. Raw gate
outputs in `~/workspace/airreps/ph-scratch/fndiff/`
(`0828f5bc-baseline.json`, `0828f5bc-after-arg3fix.json`,
`0828f5bc.json`, `control-0834615c.json`), diagnosis dumps in
`~/workspace/airreps/ph-scratch/diag*.txt`, `dis.txt`,
`diag_allone.py`.

## 1. Baseline (standing tree, before any change)

Daemon: production ae2run, OS-adopted OJ Blood pin via
`AE2RUN_BIN=/home/hatch/workspace/airreps/os-wt/decomp/tools/ae2run/target-blood/release/ae2run`,
md5 verified this run: `3244bc5e4d067de62ddc5fd1552c4347`.
No fallback used.

Control: `fn_diff_test.py 0x0834615c --corpora a` →
IDENTICAL [a:35] (35 comparable / 0 divergent / 0 joint_fail),
exact match to PC's recorded control.

Record 0x0828f5bc (size 116), corpora a,b on the standing tree:
**DIVERGENT — corpus a 95 comparable / 17 divergent /
0 joint_fail; corpus b 142 comparable / 0 / 0; 237 comparable
total.** Exact match to RESULTS-PC-P4 §5. The 17 divergent
rows: one behavioural case (corpus-a `all-one`, C pass,
R `fail — r0 differs`) and 16 rows with R status `absent`
(2 joint + 14 steer-scalar; corpus asymmetry, mechanism in §4).

## 2. Diagnosis (triple source: stock asm / C twin / Rust port)

Stock disassembly (from the C twin header and the firmware
image; they agree everywhere — no C-side finding):

- 0x0828f5bc push {r0,r1,r2,r4,r5,r6,r7,lr}; bl 0x0828d860;
  a0==0 → return 0; bl 0x081fc310 (log); byte [a2+41] != 1 →
  return 0; ((a1-0x60) ^ a2) & 0xFFFF != 0 → bl 0x081fc7fc
  (r2=0x060E2768, r3=0x579, r1=r2+0x57);
  ldrh r5,[a2+140]; if r5==0: `mov.w r3,#0x102; strh r3,[a2+140]`
  (0x0828f60c); if r5!=0: r5=1 (0x0828f62c);
  0x0828f614: r1=first, r0=a2, **bl 0x0828f5a4** (r2/r3 as
  left); cmp r0,#0 bne exit; cmp r5,#0 bne exit;
  strb 1,[a2+142]; exit.

Two divergences in the Rust port, both at the 0x0828f5a4 call:

**(a) Gate-observable (the `all-one` failure): the port's
had-nonzero path emitted the initialiser call as an exit
tail branch.** The pre-fix compiled candidate (164 B,
disassembled from the driver's own compile) ends the
already-nonzero path with pop + `b.w #0x828f5a4`, while
stock and the C twin use `bl`. The runner's rule
(ae2_probe.py chook, Task OS repair): a NON-call arrival
(tail branch) EXECUTES the target body from the image; only
call arrivals are abstracted (registers unchanged, r0 =
input r0). So on that path the candidate ran the real
0x0828f5a4 body — which writes +45/+42/+36/+41 of the
struct and tail-calls 0x0828f420 — instead of receiving
the abstraction's return (its input r0 = a2). Ground-truth
Python-runner dump of the exact corpus-a `all-one` case
(formed regs r0..r3 = 0x30003800/0x30003c00/0x30002100/
0x30004400, byte41=1, halfword140=1, so the fc7fc branch
and the nonzero-halfword path are both taken):
stock exit r0=0x30002100, C exit r0=0x30002100,
pre-fix R exit r0=0x03fffff1 (real f5a4/f420 cascade).
That is the `r0 differs` case. Corpus b (142/142 clean
pre-fix) never separates the two behaviours: its cases are
all-zero-based, and on the paths they draw the executed
body's return coincides with the abstraction's.

**(b) Latent, asm-proven, gate-unobservable under the call
abstraction: arg3 on the zero-halfword path.** Stock's
`mov.w r3,#0x102` at 0x0828f60c is the value register for
the store, so the initialiser is called with r3=0x102 on
that path. The C twin models this (r3 variable assignment
at L0828f60c). The port left arg3 at its previous value
(a1, or 0x579 after the report branch). Under the call
abstraction only r0 of the call is observable, so no gate
case separates this; it is fixed anyway on the asm
evidence, in the same diff.

Fix shape (why the re-read): a first restructure
(single post-call conditional write) did NOT remove the
tail branch — LLVM split the call again and tail-branched
the already-nonzero copy, because the write condition was
decidable from pre-call values. The landed form re-reads
the +140 halfword unconditionally after the call; the
volatile re-read cannot be hoisted above the call, so no
path can tail-branch. The re-read is unobservable: the
initialiser does not write +140 (its real body writes
+36/+41/+42/+45), the value equals `existing`, and only
writes are compared. Post-fix compiled candidate: both
0x0828f5a4 sites are `bl` (0x0828f62e, 0x0828f64a), no
`b.w` to the callee; ground-truth all-one dump then reads
R r0=0x30002100 = stock (r1 differs, outside CMP_REGS
[0,4..11]).

## 3. The diff (decomp/src/rust/fn_0828f5bc.rs only)

```diff
     let existing = read_halfword_wide(a2 + 140);
     let had_halfword = if existing != 0 {
         1
     } else {
         write_halfword_wide(a2 + 140, 0x102);
+        // Stock loads 0x102 into r3 to store it (0x0828f60c),
+        // so the initialiser's last argument is 0x102 on
+        // this path, not the value r3 held before.
+        arg3 = 0x102;
         0
     };
     let init = unsafe { ext_0828f5a4(a2, first, arg2, arg3) };
-    if init != 0 {
-        return init;
-    }
-    if had_halfword != 0 {
-        return init;
-    }
-    write_byte_wide(a2 + 142, 1);
+    // Stock calls the initialiser with bl and tests the
+    // result afterwards (0x0828f618-0x0828f622); the call
+    // must stay a call — if it is emitted as an exit tail
+    // branch the runner executes the callee body instead
+    // of the call abstraction, which is a different
+    // behaviour. The unconditional re-read of the +140
+    // halfword below keeps the call out of tail position
+    // on every path (the compiler otherwise splits the
+    // call and tail-branches the already-nonzero path);
+    // the re-read is unobservable — the initialiser does
+    // not write +140, so it yields the value already in
+    // `existing`, and only writes are compared.
+    let after = read_halfword_wide(a2 + 140);
+    if init == 0 && had_halfword == 0 && after == 0x102 {
+        write_byte_wide(a2 + 142, 1);
+    }
     init
 }
```

Semantics check vs stock: byte at +142 written iff
init==0 AND the +140 halfword was zero on entry (then it
was set to 0x102, so `after == 0x102` restates
had_halfword==0; kept as the post-call value test that
pins the call in place). Return value is `init` on every
path, as stock. No new helpers (read_halfword_wide was
already imported), no new dependencies, no new unsafe
(the ext_ call keeps its existing unsafe block; the
re-read goes through the shared JD volatile helper).
Idiom standard v2 / IX table: no refused idiom used
(no copy_from_slice/fill/sort_unstable/dynamic indexing/
zero-init array/unwrap/get_unchecked).

Fixed file sha256:
`4179c43db16cce47df02ffb117f1fc1db5b71e2834ce72d7b9cf76d8216a6670`

## 4. Gate tallies, before / after (production daemon)

| Run | Corpus a (comp/div/jf) | Corpus b (comp/div/jf) | Verdict |
|---|---:|---:|---|
| Standing tree (baseline) | 95/17/0 | 142/0/0 | DIVERGENT |
| arg3=0x102 fix only | 95/17/0 | 142/0/0 | DIVERGENT (all-one still fails — tail branch untouched) |
| Full fix | 95/0/0 | 142/0/0 | **IDENTICAL** (237 comparable, rc=0) |

The 16 `absent` rows are gone in the clean run, and the
mechanism is in the runner source: corpus-a steering is
coverage-driven and only runs when the leg has no failure
(gi_formed.adjudicate_sized: steering block is gated on
`fail_detail is None`). With the R leg failing all-one,
its steered/joint cases were never generated, so the
merged tally counted the C leg's steered cases as
divergent-by-absence (fn_diff_test.case_outcome: pass vs
absent → divergent). With all-one fixed, the R leg
generates and passes the same steered set: 95 merged
cases, 0 divergent. Literal landing rule met — headline
IDENTICAL, 0 divergent, 0 joint_fail across a+b — so no
residue proof is needed.

## 5. Landing

- One commit on origin/main: `193fe2378` (FF push
  37fc7270e..193fe2378, first attempt, no rejection).
- File byte-verified BY CONTENT after push: sha256 of
  `git show origin/main:decomp/src/rust/fn_0828f5bc.rs`
  = `4179c43db16cce47df02ffb117f1fc1db5b71e2834ce72d7b9cf76d8216a6670`,
  identical to the gated worktree file.

## 6. Landing record

Commit: `193fe2378` on origin/main — "Task PH I1: fix
fn_0828f5bc Rust port — keep 0828f5a4 a bl call (no exit
tail branch), arg3=0x102 on zero-halfword path". Single
file changed: decomp/src/rust/fn_0828f5bc.rs.

Skipped / risks: corpus (c) not run (standing adjudication
is a+b, as in PC). The packaged-bytes entry corruption at
this record's entry (RESULTS-PC-P4 §5) is item 2's shard,
untouched here. The (b) arg3 fix is proven from stock asm
+ C twin only; no gate case can observe it under the call
abstraction — stated plainly rather than claimed as gated.

Token-savers: rtk 24 calls, ctx 0 calls
