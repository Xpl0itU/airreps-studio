# RESULTS-OZ-P1L5B — Task OZ Phase 1-L5B: fix Block-4 shard 4's four compiled-sibcall defects + the PASS-side dropped memset tail, convicted by ASM-AUDIT-P1K4

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l5b/` (verify.py +
verify-<tag>.json + gate/fndiff logs for both geometries,
blob_check.py + blob-after.txt, directed.py +
directed-prefix.log + directed-postfix.log).
Ledger and census untouched. Corpus c untestable in every
run (no harvest supplied), as in P1-J4. P1-L5A's eleven
source-level records, 0x08353534 and the p1j5/ shard-5
files untouched.

## Verdict: 5 FIXED-and-provable of 5

| addr | cave (P1-J4) | pre-fix (P1-J4 / K4) | post-fix relocated gate | post-fix fn_diff (relocated + in-place) | directed leg | blob re-check | disposition |
|---|---|---|---|---|---|---|---|
| 0x081dc1c0 | 0x8372aa0 | gate 1/103, 4 failures, blocks 1/1; fn_diff IDENTICAL, joint 230 | **103/103, 0 failures, blocks 1/1, C-semantic — exact_hold True** | IDENTICAL, 233 comparable, 0 divergent, **joint 0** (both geometries) | cap5: FAIL 0/2 → **PASS 2/2** both legs | both blobs: `bl 0x8309260`, no tail `b.w` to it | **FIXED** (both sources) |
| 0x0826c8e8 | 0x8372ee8 | gate 4/97, 3 failures, blocks 4/6; fn_diff IDENTICAL, joint 210 | **97/97, 0 failures, blocks 6/6, C-semantic — exact_hold True** | IDENTICAL, 232 comparable, 0 divergent, **joint 0** (both geometries) | not needed — the 210 joint cases were the repro; all pass in the re-gate (P1-L4 records 4–6 precedent) | both blobs: `bl 0x82832ec` (shared site), no tail `b.w` to it | **FIXED** (both sources) |
| 0x082d09dc | 0x8372638 | gate 0/103, 103 failures, blocks 0/7; fn_diff IDENTICAL, joint 233 | **103/103, 0 failures, blocks 7/7, C-semantic — exact_hold True** | IDENTICAL, 233 comparable, 0 divergent, **joint 0** (both geometries) | cap5: FAIL 0/2 → **PASS 2/2** both legs | both blobs: `bl 0x81fd344`, no tail `b.w` to it | **FIXED** (both sources, incl. stack argument) |
| 0x082075e8 | 0x8373244 | gate exact-hold (Rust leg); fn_diff DIVERGENT, 208 divergent cases all c-fail/r-pass, joint 0 | **79/79, 0 failures, blocks 5/5, C-semantic — exact_hold True** | **IDENTICAL, 208 comparable, 0 divergent, joint 0** (both geometries; at-entry leg valid — K4: defect address-independent, identical DIVERGENT tallies at entry and cave) | the fn_diff divergent cases were the repro; all pass | C blob: `bl 0x8206ed8`, no sibcall; Rust blob unchanged form | **FIXED** (C twin only; Rust source byte-untouched, proven by git diff) |
| 0x082de898 | 0x8373098 | gate PASS 28/28, fn_diff IDENTICAL, joint 0 — defect gate-invisible (K4 §2.11) | **28/28, 0 failures, blocks 1/1, C-semantic — exact_hold True** | IDENTICAL, 89 comparable, 0 divergent, **joint 0** (both geometries) | fill-capture: FAIL 0/2 → **PASS 2/2** both legs (see record note) | both blobs exit `b.w 0x82665c0` = stock's own tail form | **FIXED** (both sources) |

Each fix below is a deliberate divergence from the twins'
prior behaviour toward stock, on a demonstrated-bug case:
the demonstration is ASM-AUDIT-P1K4's minimized joint
signature for the record (cited per record), reproduced
pre-fix in this phase by the directed/blob legs where
applicable. The four C twins lived only in the untracked
lz cache; each is restored at the in-tree path fn_diff
prefers (`src/app/<bank>/app_fn_<addr>.c`), byte-identical
to the cache text except the header-adjacent declaration
change and the fix hunk (verified by diff against the
cache for all five records).

## Record 1 — 0x081dc1c0: compiled sibcall removed + stack argument restored (both sources) — FIXED

Conviction (K4 §4.1): sources CLEAN; both compiled blobs
sibcalled the final log call to the veneer 0x8309260
(`pop {…, lr}` + `b.w 0x8309260`) where stock is
`bl 0x8309260` + epilogue, so the real log body ran with
the entry SP. 230 joint cases: 223 candidate nonreturn
faults for both legs, 3 `r0 differs`. Secondary (K4 §5
note 3): stock stores the packed q16 at [sp]
(`str r1, [sp]` @0x081dc208) as the call's fifth,
stack-passed argument; both sources dropped it
(re-derived from the stock span in this phase: r1 at
that store is the sxth of (sel + (m >> 2)), the twins'
q16 local).

Fix: both sources declare the callee with five
arguments and pass q16 as the fifth; the final call
takes the P1-H form — C twin binds the result and takes
a volatile post-call frame reload
(`(void)*(volatile uint32_t *)(_frame + 0)` over a local
anchor written before the call); Rust port binds the
result and takes a volatile post-call reload
(`read_byte(G + 2)`, the shared JD helper). Post-fix
blobs (fn_diff compile path, `p1l5b/blob-after.txt`):
C 140 B, `bl 0x8309260` @0x081dc232; Rust 130 B,
`bl 0x8309260` @0x081dc234; no tail `b.w` to the veneer
in either.

Directed leg (`p1l5b/directed.py`, cap5 form): a stub
over 0x8309260 captures the arrival r0..r3 and the word
at the arrival [sp]. Pre-fix FAIL 0/2 in both legs (the
sibcalling candidates tail-arrive and write the capture
with a caller-leftover [sp] word; the stock side's BL
arrival is modelled, so the capture slot stays unwritten
on the stock side and the write sets differ). Post-fix
PASS 2/2 in both legs. The leg's discriminating power is
the arrival form; the argument-level proof for the BL
form is the blob re-check plus fn_diff joint 230 → 0.

Re-gate: relocated gate 103/103 comparable, 0 failures,
blocks 1/1, exact_hold True; fn_diff IDENTICAL, 233
comparable, joint 0, relocated and in-place.

## Record 2 — 0x0826c8e8: compiled sibcall removed (both sources) — FIXED

Conviction (K4 §4.2): sources CLEAN — K4 verified the
final-call leftover arguments value-for-value; both
compiled blobs sibcalled the final call 0x82832ec on
both paths (log path and main path) where stock is
`bl 0x82832ec` + epilogue. 210 joint cases: 200
candidate nonreturn faults for both legs, 9 `r0 differs`.

Fix (P1-H form, both sources, both paths): each
`return ext_082832ec(…)` site binds the result and
takes a volatile post-call reload — C twin over a local
anchor on the log path and over the local `abuf` block
on the main path; Rust port `read_word(0x1424142C)`
(the mode word the record already reads) after each
call. Post-fix blobs: C 176 B and Rust 170 B each reach
0x82832ec only through a shared `bl 0x82832ec` site
(C @0x0826c930, Rust @0x0826c982; the branches into that
site are internal branches to the BL, not tail calls);
no `b.w` to 0x82832ec in either blob.

Re-gate: relocated gate 97/97, 0 failures, blocks 6/6,
exact_hold True; fn_diff IDENTICAL, 232 comparable,
joint 0, relocated and in-place.

## Record 3 — 0x082d09dc: compiled sibcall removed + stack argument restored (both sources) — FIXED

Conviction (K4 §4.3): both compiled blobs sibcalled
the final call 0x81fd344 where stock is BL + return,
and the callee demonstrably reads its stack-passed
argument from the caller's [sp] (it loads its pointer
argument from [sp+0x18] of its own entry frame);
both sources also dropped that argument — stock stores
`str r5, [sp]` @0x082d0a30 with r5 = a1 immediately
before the call (re-derived from the stock span in
this phase). All 233 joint cases fail `r0 differs`
for both legs.

Fix: both sources declare the callee with five
arguments and pass a1 as the fifth (the P1-C/P1-L4
AAPCS stack-argument pattern), and the final call
takes the P1-H form — C twin binds the result with a
volatile post-call reload over a local anchor; Rust
port binds the result with a volatile post-call
reload (`read_byte(slot)`). Post-fix blobs: C 168 B,
`bl 0x81fd344` @0x082d0a64; Rust 178 B,
`bl 0x81fd344` @0x082d0a7e; no tail `b.w` to it.

Directed leg (cap5 form, stub over 0x81fd344 capturing
r0..r3 + the arrival [sp] word; cases all-zero and
a0=3 / a1=0xAABBCCDD): pre-fix FAIL 0/2 in both legs,
post-fix PASS 2/2 in both legs — same arrival-form
discrimination as record 1.

Re-gate: relocated gate 103/103, 0 failures, blocks
7/7, exact_hold True; fn_diff IDENTICAL, 233
comparable, joint 0, relocated and in-place.

## Record 4 — 0x082075e8: compiled sibcall removed (C twin only) — FIXED

Conviction (K4 §4.4): source level CLEAN in both; the
compiled C blob only sibcalled the final call
0x8206ed8 (`pop {…, lr}` + `b.w 0x8206ed8`) where stock
is BL + return; the Rust blob is BL + return and passed
in full. fn_diff DIVERGENT with all 208 divergent
cases c-fail/nonreturn / r-pass. K4 established the
defect is address-independent (identical DIVERGENT
tallies at the stock entry), so the at-entry fn_diff
is a valid proof leg here.

Fix (P1-H form, C twin only): the final call binds
its result and takes a volatile post-call frame
reload over a local anchor. Post-fix C blob: 124 B,
`bl 0x8206ed8` @0x0820764c, no sibcall. The Rust
source `src/rust/process_table_entry__082075e8.rs`
is byte-untouched — proven by git diff: it appears
in no commit of this phase.

Re-gate: relocated gate 79/79, 0 failures, blocks
5/5, exact_hold True; fn_diff IDENTICAL (pre-fix
DIVERGENT), 208 comparable, joint 0, relocated and
in-place.

## Record 5 — 0x082de898: dropped memset tail restored (both sources) — FIXED

Conviction (K4 §2.11): gate-PASS 28/28, but stock's
final exit tail-calls the memset at 0x82665c0 with
r0 = 0x142453B4, r1 = 0, r2 = 0x50 (frame teardown,
`b.w 0x82665c0` @0x082de9ce; r3 at the tail is
cnt + 1, left by the preceding log call
0x8309200 — the value both sources already compute
for that call's fourth argument), filling the
0x50-byte live global at 0x142453B4 with 0 and
returning it. Both sources ended `return 0x142453B4`
with no fill performed. Gate-invisible because the
fill byte is 0 over the harness's zeroed windows; on
hardware that buffer is a live global.

Fix: C first, then the Rust mirror — both sources
declare `ext_082665c0` and end
`return ext_082665c0(0x142453B4, 0, 0x50, cnt + 1)`
with the exact tail-entry registers. The restoration
is the P1-C call-and-return source form, whose
compiled exit reproduces stock's own tail form:
post-fix blobs (C 432 B, Rust 440 B) exit
`b.w 0x82665c0` — the only `b.w` to a callee in any
of this phase's ten blobs, and it is stock's form,
not the sibcall class (the callee reads no stack
argument and stock itself exits exactly this way).
No slice fill anywhere: the fill is the callee's.
An earlier form of this fix in this phase bound the
result with a P1-H reload, forcing a true BL; the
directed leg convicted that form (the runner
abstracts the candidate's BL while stock tail-executes
the callee, so the fill was unobservable on the
candidate side — FAIL 0/2 both legs), and it was
replaced by the call-and-return form above.

Directed leg (`p1l5b/directed.py`, fill form,
mandatory for this record): a stub over 0x82665c0
captures the arrival r0..r3, then performs the memset
itself (splat byte r1 over r2 bytes at r0, return the
original r0); the target window at 0x142453B4 is
seeded with nonzero bytes (0xA5 / 0x5A cases), so the
fill of 0 is observable in the post-run window
contents, which the pair runner's memory comparison
covers together with the capture slot. Pre-fix FAIL
0/2 in both legs (capture never written, window left
seeded); post-fix PASS 2/2 in both legs (capture
matches stock's tail-entry registers and the window
is zeroed identically).

Re-gate: relocated gate 28/28, 0 failures, blocks
1/1, exact_hold True; fn_diff IDENTICAL, 89
comparable, joint 0, relocated and in-place.

## Landing

- Fixed sources (committed on `oz-expansion`):
  `decomp/src/app/081d/app_fn_081dc1c0.c` (restored
  in-tree), `decomp/src/rust/fn_081dc1c0.rs`,
  `decomp/src/app/0826/app_fn_0826c8e8.c` (restored),
  `decomp/src/rust/fn_0826c8e8.rs`,
  `decomp/src/app/082d/app_fn_082d09dc.c` (restored),
  `decomp/src/rust/fn_082d09dc.rs`,
  `decomp/src/app/0820/app_fn_082075e8.c` (restored,
  C twin only — the Rust port is byte-untouched),
  `decomp/src/app/082d/app_fn_082de898.c` (restored),
  `decomp/src/rust/fn_082de898.rs`.
- Evidence: `decomp/cwork/oz/p1l5b/`. Ledger untouched.
  Nothing published, nothing flashed.

Skipped: no directed leg for 0x0826c8e8 or 0x082075e8
(their fn_diff joint/divergent case sets were the
repro and pass in full in the re-gate — P1-L4 records
4–6 precedent); no re-audit of the other 55 P1-K4
records (out of scope; P1-L5A owns the eleven
source-level shard-4 defects).
