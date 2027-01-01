# RESULTS-OZ-P1L4 — Task OZ Phase 1-L4: fix Block-4 shard 3's six genuine defects convicted by ASM-AUDIT-P1K3

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l4/` (verify.py +
verify-<tag>.json + gate/fndiff logs for both geometries,
blob_check.py + blob-before.txt + blob-after.txt,
directed.py + directed-prefix.log + directed-postfix.log).
Ledger and census untouched. Corpus c untestable in every
run (no harvest supplied), as in P1-J3.

## Verdict: 4 FIXED-and-provable, 2 PULLED

| addr | cave (P1-J3) | pre-fix (P1-J3) | post-fix relocated gate | post-fix fn_diff (relocated + in-place) | directed leg | blob re-check | disposition |
|---|---|---|---|---|---|---|---|
| 0x081ce548 | 0x836e5b8 | gate 0/35 comparable, 1 failure, blocks 0/1; fn_diff IDENTICAL, joint_fail(a+b)=4 | 1/35 comparable, **0 failures**, blocks 1/1, C-semantic — comparable capped (see record note) | IDENTICAL, 4 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs | both blobs exit `b.w 0x8309b20` = stock tail form | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x081cef04 | 0x836ebd4 | gate 0/35, 34 failures, blocks 0/1; fn_diff IDENTICAL, joint 94 | 34/35 comparable, **0 failures**, blocks 1/1, C-semantic — comparable capped by 1 (see record note) | IDENTICAL, 94 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs | both blobs exit `b.w 0x81ceea4` = stock tail form | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x0824511c | 0x836e784 | gate 0/35, 35 failures, blocks 0/1; fn_diff IDENTICAL, joint 97 | **35/35 comparable, 0 failures, blocks 1/1, C-semantic — exact_hold True** | IDENTICAL, 97 comparable, 0 divergent, **joint 0** (both geometries) | not needed — the standard corpora form the caller-stack cases (97 joint cases were the repro) | both blobs: `bl 0x8247060` ×2, no sibcall | **FIXED** |
| 0x083639ac | 0x8371160 | gate 0/83, 80 failures, blocks 0/3; fn_diff IDENTICAL, joint 212 | **83/83 comparable, 0 failures, blocks 3/3, C-semantic — exact_hold True** | IDENTICAL, 215 comparable, 0 divergent, **joint 0** (both geometries) | the 212 joint cases were the repro; all pass in the re-gate | both blobs: `bl 0x8366168`, no tail `b.w` to it | **FIXED** |
| 0x081cae68 | 0x836e678 | gate exact-hold (Rust leg); fn_diff DIVERGENT, C-fail/Rust-pass on 95 cases, joint 0 | **35/35 comparable, 0 failures, blocks 1/1, C-semantic — exact_hold True** | **IDENTICAL, 97 comparable, 0 divergent, joint 0** (both geometries) | the fn_diff divergent cases were the repro; all pass | C blob: final `bl 0x81caa9c`, no sibcall; Rust blob unchanged form | **FIXED** (C twin only) |
| 0x082883bc | 0x836eb08 | gate exact-hold (Rust leg); fn_diff DIVERGENT, C-fail/Rust-pass on 97 cases, joint 0 | **35/35 comparable, 0 failures, blocks 3/3, C-semantic — exact_hold True** | **IDENTICAL, 97 comparable, 0 divergent, joint 0** (both geometries) | the fn_diff divergent cases were the repro; all pass | C blob: `bl 0x8279960`, no sibcall; Rust blob unchanged form | **FIXED** (C twin only) |

Each fix below is a deliberate divergence from the twins'
prior behaviour toward stock, on a demonstrated-bug case:
the demonstration is ASM-AUDIT-P1K3's minimized joint
signature for the record (cited per record), reproduced
pre-fix in this phase by the directed/blob legs where
applicable.

## Record 1 — 0x081ce548: tail call restored (both sources) — PULLED

Conviction (K3 §2): stock exit is a tail call — after
`pop.w {r3, lr}` @0x081ce5b8 it sets r1 = 0x64, r0 = 0xFF
and exits `b.w 0x8309b20` (log veneer). Tail-entry
registers, read from the stock span in this phase:
r0 = 0xFF, r1 = 0x64, r2 = the last merged register
value (the (word[0xA2060000+0x20] & 0xFFFF) | 2 result),
r3 = the restored entry a3 (the prologue is
`push {r3, lr}`). Both sources set the arguments and
plain-returned 0xFF; no `ext_08309b20` existed.
Demonstration: corpus-a all-zero case fails `r7 differs`
(the veneer executes on stock and clobbers r7), corpus-b
cases fail `r0 differs`; joint_fail(a+b) = 4.

Fix: C twin ends `return ext_08309b20(r0, r1, r2, r3);`
with r3 reloaded from the frame slot holding entry a3
and r2 the C render's last merged value; Rust mirror
`ext_08309b20(0xFF, 0x64, merged, a3)`. Post-fix blobs
both exit `b.w 0x8309b20` — exactly stock's tail form
(`p1l4/blob-after.txt`).

Directed leg (`p1l4/directed.py`, P1-G capture-stub
form, stub over 0x08309B20): pre-fix FAIL 0/2 in both
legs (capture slot never written), post-fix PASS 2/2 in
both legs, including the a3 = 0x11223344 case proving
tail-entry r3 = entry a3.

**Missing leg — exact-hold comparable count.** Post-fix
the relocated gate has 0 failures, blocks 1/1, tier
C-semantic, and fn_diff is IDENTICAL with joint 0 in
both geometries — but the gate corpus forms only 1
adjudicable case for this record (fn_diff corpora form
4: a 1 + b 3, the same 4 that joint-failed pre-fix). On
the remaining cases the original itself does not
complete under the gate model — its tail chain leaves
flash through the log veneer — so no source can reach
comparable ≥ baseline 35 at this gate. The baseline 35
was measured under the pre-repair runner (K3 §7). This
is the P1-G §7 shape (0x081ce4d0) exactly. Disposition:
PULLED. The fix is preserved in the transcription
commit on this branch (see Landing) and in
`p1l4/directed.py`'s case set; the sources are reverted
to their pre-fix standing for the follow-up that can
form comparable cases past the veneer (formed-state /
RAM-code model).

## Record 2 — 0x081cef04: tail call restored (both sources) — PULLED

Conviction (K3 §2): stock runs `bl 0x082665c0`
(r0 = a2, r1 = 0, r2 = 0x10), sets r0 = a0, r1 = a1,
r2 = a2, r3 = word[0x142094D0] (pool @0x081cef28),
`pop.w {r4, r5, r6, lr}`, exit `b.w 0x81ceea4`. Both
sources did the full argument setup and plain-returned
a0. The tail argument is the pool constant dereferenced,
NOT entry a3 (the P1-G2 lesson — the C twin's r3 local
already held the dereference; the Rust port performed
`read_word(0x142094D0)` and discarded it).
Demonstration: all 94 joint cases fail `r0 differs`.

Fix: C twin ends `return ext_081ceea4(r0, r1, r2, r3);`;
Rust mirror binds `tail_r3 = read_word(0x142094D0)` and
ends `ext_081ceea4(a0, a1, a2, tail_r3)`. Post-fix blobs
both exit `b.w 0x81ceea4` — stock's tail form.

Directed leg (stub over 0x081CEEA4): pre-fix FAIL 0/2
both legs, post-fix PASS 2/2 both legs, including the
word = 0xDEADBEEF case with distinct entry registers,
proving tail-entry r3 = word[0x142094D0], not a3.

**Missing leg — exact-hold comparable count, by one
case.** Post-fix: gate 0 failures, blocks 1/1, tier
C-semantic; fn_diff IDENTICAL joint 0 in both
geometries, with every one of the 94 pre-fix joint
cases now passing. But the corpus forms only 34
adjudicable cases in corpus a (fn_diff a comparable
34/35 — one corpus-a case is non-comparable on stock
itself), so comparable 34 < baseline 35 at the gate and
exact-hold cannot be reached by any source. Same class
as record 1. Disposition: PULLED, fix transcribed
(Landing), sources reverted to pre-fix standing.

## Record 3 — 0x0824511c: caller-stack bytes are real stack arguments (both sources) — FIXED

Conviction (K3 §3): stock pushes {r0, r1, r4, lr} and
reads three caller stack-passed bytes at
[sp+0x10/+0x14/+0x18] — the AAPCS stack arguments in
slots 5..7 at the entry sp — clamps them (≤3 / ≤0x1F /
≤7) and packs them with the register arguments. Both
twins read them from a private static frame at offsets
1024/1028/1032 (permanently zero). Demonstration: all
97 joint cases fail `r0 differs` (the formed cases poke
the caller's stack bytes; the candidates packed zeros).

Fix (the P1-C 0x081f7560 pattern, applied to the input
side): the three stack words are real parameters in
slots 5..7 in both sources —
`fn_0824511c(a0, a1, a2, a3, st0, st1, st2)` /
`pack_fields_and_send__0824511c(field0..field3,
stack0, stack1, stack2)` — and the packed bytes are
taken from their low bytes, exactly as stock's ldrb
loads do. The C twin is restored at the in-tree path
fn_diff prefers, `src/app/0824/app_fn_0824511c.c`
(byte-identical to the lz-cache IJ2 text except the
header, the stack-byte reads, and the final-call form
below); the lz cache copy is untouched. The packed-byte
frame slots and the by-pointer callee arguments are
unchanged. Additional form fix, as briefed: the final
call in both sources now takes the P1-H form (bound
result + volatile post-call frame reload) — the Rust
blob sibcalled it pre-fix; post-fix both blobs call
0x08247060 with BL ×2 and contain no `b.w` to it.

Re-gate: relocated gate 35/35 comparable, 0 failures,
blocks 1/1, exact_hold True; fn_diff IDENTICAL, 97
comparable, joint 0, relocated and in-place. The
harness CAN form caller-stack cases (the 97 joint
cases), so no separate directed leg was needed — those
cases are the repro (pre-fix 97 joint-fail, post-fix 0).

## Record 4 — 0x083639ac: compiled sibcall removed (both blobs) — FIXED

Conviction (K3 §4): sources CLEAN; both compiled blobs
sibcalled the final `bl 0x8366168` (SP restored +
pop-lr + b.w) where stock is BL + return; all paths
converge there. Demonstration: all 212 joint cases fail
`r0 differs`.

Fix (P1-H form, both sources): C twin — the six
post-call frame reloads after `ext_08366168` are now
volatile, so the frame stays live across the call.
Rust port — the final call's result is bound and a
volatile post-call frame reload follows it
(`read_frame_word(bp, 0)`, the shared JD helper).
Post-fix blobs (fn_diff compile path,
`p1l4/blob-after.txt`): C blob 476 B, `bl 0x8366168`
@0x08363b40; Rust blob 392 B, `bl 0x8366168`
@0x08363b26; no tail `b.w` to 0x8366168 in either.

Re-gate: relocated gate 83/83 comparable, 0 failures,
blocks 3/3, exact_hold True; fn_diff IDENTICAL, 215
comparable, joint 0, relocated and in-place.

## Record 5 — 0x081cae68: compiled sibcall removed (C twin only) — FIXED

Conviction (K3 §4): C blob only — it sibcalled the
final 0x81caa9c and moved the post-call `r1 = r4` write
before the branch, so the callee executed with the
wrong r1. Rust blob BL + return, passes in full.
Demonstration: fn_diff divergent cases all c-fail /
r-pass, `r0 differs` (a 34/35, b 61/62).

Fix (P1-H form, C twin only): the three post-call frame
reloads after the final `ext_081caa9c` are now volatile.
Post-fix C blob: final call is `bl 0x81caa9c`
@0x081caecc, no sibcall. The Rust source is
byte-untouched (proven by git diff: no change to
`src/rust/fn_081cae68.rs` in this phase's commits).

Re-gate: relocated gate 35/35, 0 failures, blocks 1/1,
exact_hold True; fn_diff IDENTICAL, 97 comparable,
joint 0, relocated and in-place (pre-fix DIVERGENT).

## Record 6 — 0x082883bc: compiled sibcall removed (C twin only) — FIXED

Conviction (K3 §4): C blob only — the source-final
`return ext_08279960(...)` compiled to
pop {…, lr}; b.w 0x8279960 vs stock BL + return. Rust
blob clean. Demonstration: fn_diff divergent cases all
c-fail / r-pass, `r0 differs` (a 35/35, b 62/62).

Fix (P1-H form, C twin only): the twin is restored at
the in-tree path fn_diff prefers,
`src/app/0828/app_fn_082883bc.c`, byte-identical to the
lz-cache IJ2 text except the header and the final call,
which now binds the result and takes a volatile
post-call frame reload before returning it. Post-fix C
blob: `bl 0x8279960` @0x08288404, no sibcall. The Rust
source is byte-untouched (git diff: no change to
`src/rust/build_descriptor__082883bc.rs`).

Re-gate: relocated gate 35/35, 0 failures, blocks 3/3,
exact_hold True; fn_diff IDENTICAL, 97 comparable,
joint 0, relocated and in-place (pre-fix DIVERGENT).

## Landing

- FIXED records' sources (committed on `oz-expansion`):
  `decomp/src/app/0824/app_fn_0824511c.c` (restored),
  `decomp/src/rust/pack_fields_and_send__0824511c.rs`,
  `decomp/src/app/0836/app_fn_083639ac.c`,
  `decomp/src/rust/fn_083639ac.rs`,
  `decomp/src/app/081c/app_fn_081cae68.c`,
  `decomp/src/app/0828/app_fn_082883bc.c` (restored).
- PULLED records: the tail fixes for 0x081ce548 and
  0x081cef04 are committed as a transcription commit and
  then reverted in the following commit, so the tree
  stands at the pre-fix sources and the fix survives in
  git history, in §1/§2 above, and in
  `decomp/cwork/oz/p1l4/directed.py`. (P1-G §7/§8
  precedent.)
- Evidence: `decomp/cwork/oz/p1l4/`. Ledger untouched.
  Shard-4 (P1-J4) files untouched. Nothing published,
  nothing flashed.

Skipped: no re-audit of the other 54 P1-K3 records (out
of scope; P1-K3 cleared them). The two PULLED records
await a gate that can form comparable cases past their
tail chains (formed-state / RAM-code model), not a
different fix — both fixes are directed-proven and
fn_diff-clean as transcribed.
