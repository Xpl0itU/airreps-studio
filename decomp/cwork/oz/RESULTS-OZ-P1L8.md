# RESULTS-OZ-P1L8 — Task OZ Phase 1-L8: fix Block-4 shard 7's three defect records convicted by ASM-AUDIT-P1K7

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l8/` (verify.py +
verify-<tag>.json + gate/fndiff logs for both geometries,
blob_check.py + blob-prefix.txt + blob-after.txt,
directed.py + directed-prefix-*.log +
directed-postfix-*.log, dis_targets.py/.txt).
Ledger and census untouched. Corpus c untestable in
every run (no harvest supplied), as in P1-J7. Out of
scope and untouched: shard-6 records (P1-L7, in flight
concurrently — its working-tree files were left exactly
as found), 0x08339684 (CLEAN in K7), the 29 ungated
remainders.

## Verdict: 3 FIXED-and-provable of 3

| addr | cave (P1-J7) | pre-fix (P1-J7 / K7) | post-fix relocated gate | post-fix fn_diff (relocated + in-place) | directed leg | blob re-check | disposition |
|---|---|---|---|---|---|---|---|
| 0x081ec070 | 0x83786b4 | gate 1/30, 1 failure, blocks 6/7; fn_diff IDENTICAL, joint 77 | **30/30, 0 failures, blocks 7/7, C-semantic — exact_hold True** | IDENTICAL, 83 comparable, 0 divergent, **joint 0** (both geometries) | not needed — the 77 joint cases were the repro; all pass in the re-gate | both blobs: `bl 0x81ebc0c` on every path, no tail `b.w` to it; `blx r3` retained | **FIXED** (both sources) |
| 0x0833e464 | 0x8378764 | gate 27/36, 1 failure, blocks 3/5; fn_diff IDENTICAL, joint 39 | **36/36, 0 failures, blocks 5/5, C-semantic — exact_hold True** | IDENTICAL, 104 comparable, 0 divergent, **joint 0** (both geometries) | capture at 0x833ec54: FAIL 0/2 → **PASS 2/2** both legs | both blobs exit `b.w 0x833ec54` = stock's own tail form | **FIXED** (both sources) |
| 0x0828f1a8 | 0x8378b08 | gate exact-hold 4/4 (tail-invisible); fn_diff UNTESTABLE (no C twin) | **4/4, 0 failures, blocks 6/6, C-semantic — exact_hold True** | **IDENTICAL, 134 comparable, 0 divergent, joint 0** (both geometries; leg satisfiable for the first time, against the new counterpart) | capture at 0x828380c: FAIL 0/2 → **PASS 2/2** both legs (mandatory leg, K7 §4.1) | both blobs exit `b.w 0x828380c` = stock's own tail form | **FIXED** (Rust port + new C counterpart) |

Each fix below is a deliberate divergence from the
prior behaviour toward stock, on a demonstrated-bug
case: the demonstration is ASM-AUDIT-P1K7's minimized
signature for the record (cited per record),
reproduced pre-fix in this phase by the directed/blob
legs where applicable. The two C twins that lived
only in the untracked lz cache are restored at the
in-tree paths fn_diff prefers
(`src/app/<bank>/app_fn_<addr>.c`), byte-identical to
the cache text except the fix hunks (verified by diff
against the cache for both records). No
chain-REFUSED idioms were used.

## Record 1 — 0x081ec070: compiled sibcall removed (both sources) — FIXED

Conviction (K7 §2): sources CLEAN; both compiled blobs
sibcalled 0x81ebc0c on the record==0 path only
(`pop.w {…, lr}` + `b.w 0x81ebc0c`) where stock BLs
and returns the result, so the real 0x81ebc0c body
(`push.w {r4, r5, r6, r7, r8, lr}`; `sub sp, #0x30` —
re-verified from the bytes in this phase,
`p1l8/dis_targets.txt`) ran with the entry SP. Joint
77: 64 nonreturn + 13 `r0 differs`, both legs.

Fix (P1-H form, both sources): the record==0 call
binds its result and takes a volatile post-call frame
reload so the frame stays live across the call — C
twin over a local anchor written before the call
(`uint32_t _frame[1]; _frame[0] = a0;` …
`(void)*(volatile uint32_t *)(_frame + 0);`), Rust
port over a local anchor read through its scoped
volatile helper (`read_u32((&anchor as *const u32) as
u32)`). Post-fix blobs (`p1l8/blob-after.txt`): C
86 B, null path `str r5, [sp, #4]` / `bl 0x81ebc0c`
@0x081ec0ba / reload / pop-pc; Rust 98 B, same shape
(`bl 0x81ebc0c` @0x081ec0a4). No tail `b.w` to
0x81ebc0c on any path in either blob; the other
paths' forms are unchanged (fp==0 path BL, handler
path `blx r3`, counter block intact).

Re-gate: relocated gate 30/30 comparable, 0 failures,
blocks 7/7, exact_hold True; fn_diff IDENTICAL, 83
comparable, joint 0, relocated and in-place; in-place
gate 30/30, 0 failures, blocks 7/7.

## Record 2 — 0x0833e464: dropped tail to 0x833ec54 restored (both sources) — FIXED

Conviction (K7 §3): stock's byte[a0+0x46]==0 exit
restores its frame and tail-calls 0x833ec54
(`mov r0, r4` @0x0833e484, `pop.w {r4, lr}`,
`b.w 0x833ec54`); both sources rendered a dead byte
load + plain return of the 0x833e424 result. All 39
joint cases fail `r0 differs`, both legs.

Tail-entry registers, re-derived from the stock bytes
in this phase: r0 = a0; r1/r2 are left by the
preceding 0x833e424 call — on the a0==0 path the
values that call received (0x06016527, 0x71D), on the
a0!=0 path (a1, a2); r3 = the tested byte itself
(`ldrb.w r3, [r4, #0x46]` @0x0833e47e), i.e. 0 on the
tail path. Byte-check of the target
(`p1l8/dis_targets.txt`): 0x833ec54 reads r0 only —
`mov r4, r0`, `cmp r0, #0`, header loads at
[r0−0xC] / [r0−0x10]; r1/r2 are saved in its push but
never read before being written, r3 is loaded before
use. So r1/r2/r3 are dead at the target; the carried
values are stock-state-exact, not load-bearing.

Fix: C first, then the Rust mirror — both sources
keep the byte load as the exit test and end
`return ext_0833ec54(a0, t1, t2, b)` on the zero
path, with (t1, t2) the path pair above and b the
byte. Post-fix blobs (C 88 B, Rust 96 B) exit
`b.w 0x833ec54` — stock's own tail form, not the
sibcall class (stock itself exits exactly this way
after the same frame restore).

Directed leg (`p1l8/directed.py`, capture stub over
0x833ec54 storing the arrival r0..r3; cases all-zero
and a0=0/a3=0x12345678): pre-fix FAIL 0/2 in both
legs (capture never written), post-fix PASS 2/2 in
both legs — the arrival registers match stock's
tail-entry registers exactly, including the dead
carries.

Re-gate: relocated gate 36/36, 0 failures, blocks
5/5, exact_hold True; fn_diff IDENTICAL, 104
comparable, joint 0, relocated and in-place;
in-place gate 36/36, 0 failures, blocks 5/5.

## Record 3 — 0x0828f1a8: tail restored in the Rust port + asm-faithful C counterpart built — FIXED

Conviction (K7 §4): the port's loop exit rendered
`return AVDTP_GLOBAL;`, dropping stock's tail call
to the veneer 0x828380c @0x0828f1c8 (r0 = pool
0x14241904, r1 = 0, r2 = 0x10) — the veneer chain
0x828380c → 0x81fc7d0 → 0x82665c0 (memset) never ran
(chain re-verified from the bytes in this phase).
And no fn_diff-reachable C twin existed (§4.2): the
ledger source is the port itself, and the one C
candidate, the fv sim render, drops the same tail.

(i) Rust fix: the loop exit is restored as
call-and-return `ext_0828380c(AVDTP_GLOBAL, 0, 0x10,
tail_r3)`. The fourth argument tracks stock's r3
provenance exactly: stock loads r3 = the head word
before the opening log call (@0x0828f1ae) and the
report calls replace it with their code (0x66C
@0x0828f1d8 / 0x66E @0x0828f1e8) on later iterations;
`tail_r3` is initialised to head0 and updated after
each report call. (The memset at the chain's end
reads r0/r1/r2 only — its first instruction writes
r3 from r1 — so r3 is dead there; it is carried
stock-state-exact regardless, and the directed leg
below compares it at the veneer entry.)

(ii) C counterpart: new file
`src/app/0828/app_fn_0828f1a8.c`, the standing
in-tree path fn_diff prefers, written directly
against the stock asm per K7's checklist — (a) the
span's only exit is the loop-head tail to 0x828380c,
restored as `return ext_0828380c(G, 0, 0x10,
tail_r3);`, every other path loops; (b) no TBB/TBH;
(c) no register-indirect transfer; (d) pool words
0x14241904, 0x06035299, 0x0830F7D5, 0x0832DEE7 all
carried; (e) callees 0x81fc310, 0x8281eba,
0x828298c, 0x828380c. The unlink callee's r2/r3 are
not reset by stock between the log call and the
unlink call and are carried at the render-modelled
values (1, head0), as in the sim render and the
port.

Counterpart differences vs the sim candidate
(`cwork/fv/cand/sim/fn_0828f1a8__0828f1a8.c`), each
with its asm citation — the counterpart's authority
is the stock asm, not the candidate:

1. **Loop exit (the defect)**: the candidate's
   L0828f1be block restores the frame registers and
   ends `return r0;` with r0 = 0x14241904, dropping
   the tail. Stock @0x0828f1be–0x0828f1c8: `mov r1,
   r0` (r0 = 0, the null head), `pop.w {r4, r5, r6,
   lr}`, `ldr r0, [pc]` (pool 0x14241904), `movs r2,
   #0x10`, `b.w 0x828380c`. The counterpart restores
   the call with exactly those registers plus r3 as
   in (i) above (stock's r3 at that point is the
   @0x0828f1ae head-word load, or the last report
   code); the candidate carries no r3 value for the
   exit at all.
2. **Callee set**: the candidate declares only the
   three BL callees; the counterpart also declares
   `ext_0828380c` (asm @0x0828f1c8).
3. **Scaffolding**: the candidate's register-machine
   frame (the 2048-byte `_frame` array and its
   zero-fill loop, flag variables, r7–r12/lr_
   bookkeeping, goto labels) is dropped per the
   standing readability form — it has no behavioural
   content: stock's push/pop @0x0828f1a8/@0x0828f1c0
   saves r4/r5/r6 only, of which r5 is the unlink
   result temporary (kept as the `unlinked` local;
   asm @0x0828f1d2 `mov r5, r0`, consumed by the
   head-slot store @0x0828f1f4) and r4/r6 are the
   folded constants 0x14241904 / 0x0832DEE7.
4. Everything else is behaviour-identical to the
   candidate, verified against the asm line by line:
   opening log call (0x0830F7D5, 0x06035299, 1,
   head0) @0x0828f1aa–0x0828f1b6; loop-head re-read
   @0x0828f1ba; unlink (head, 0, render-modelled 1,
   head0) @0x0828f1cc–0x0828f1ce; nonzero report
   (6, unlinked, 0x0832DEE7, 0x66C)
   @0x0828f1d6–0x0828f1e0; zero report (6, re-read
   head, 0x0832DEE7, 0x66E) @0x0828f1e6–0x0828f1f0
   and the head-slot store of the unlink result
   @0x0828f1f4.

Directed leg (mandatory for this record, K7 §4.1 —
the gate's 4 comparable cases do not convict the
dropped tail): capture stub over 0x828380c storing
the arrival r0..r3; cases all-zero and
distinct-junk entry args, both with head==0 at the
loop head. Pre-fix FAIL 0/2 (Rust leg; no C leg
existed), post-fix PASS 2/2 in both legs — arrival
(0x14241904, 0, 0x10, 0) matches stock exactly.

Re-gate: relocated gate 4/4, 0 failures, blocks 6/6,
exact_hold True (unchanged, as K7 predicted — the
gate is tail-blind here); fn_diff against the new
counterpart IDENTICAL, 134 comparable, 0 divergent,
joint 0, relocated and in-place; in-place gate 4/4,
0 failures, blocks 6/6. Post-fix blobs (C 128 B,
Rust 142 B) exit `b.w 0x828380c` — stock's own tail
form. The IDENTICAL leg that was unsatisfiable
across programmes is now satisfied by an independent
asm-faithful twin, and the exit path is additionally
carried by the directed leg. The record is placed on
this evidence; no leg was lowered.

## Landing

- Concurrency note: while this phase ran, P1-L7
  landed its two commits on top of 98267d77e; its
  second commit (3adc0ae29, the PULLED-reverts commit)
  swept all six of this phase's fixed sources into
  itself (its stat names them). The committed content
  is byte-identical to this phase's working tree
  (verified: `git diff HEAD` empty for all six, and
  the 0x0828f1a8 diff in that commit is exactly the
  tail restoration). This phase's own commit adds the
  RESULTS + `p1l8/` evidence on top; no source was
  re-committed or altered.
- Fixed sources (committed on `oz-expansion`):
  `decomp/src/app/081e/app_fn_081ec070.c` (restored
  in-tree), `decomp/src/rust/fn_081ec070.rs`,
  `decomp/src/app/0833/app_fn_0833e464.c` (restored
  in-tree), `decomp/src/rust/fn_0833e464.rs`,
  `decomp/src/app/0828/app_fn_0828f1a8.c` (new
  counterpart), `decomp/src/rust/fn_0828f1a8.rs`.
- Evidence: `decomp/cwork/oz/p1l8/`. Ledger untouched.
  Nothing published, nothing flashed.

Skipped: no directed leg for 0x081ec070 (its 77
joint cases were the repro and pass in full in the
re-gate — P1-L5B record 2 precedent; the blob
re-check is the form proof); no re-audit of the
other eight P1-K7 records (CLEAN in K7, out of
scope).

Token-savers: rtk 11 calls, ctx 0 calls
