# RESULTS-OZ-P1L6 — Task OZ Phase 1-L6: fix Block-4 shard 5's nine genuine defects convicted by ASM-AUDIT-P1K5

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l6/` (verify.py +
verify-<tag>.json + gate/fndiff logs for both geometries,
blob_check.py + blob-after.txt, blob_full.py +
blob-full-stackargs.txt + blob-full-082de568.txt,
directed.py + directed-prefix.log +
directed-postfix.log, diag_capture.py diagnosis).
Ledger and census untouched. Corpus c untestable in
every run (no harvest supplied), as in P1-J5. Out of
scope and untouched: 0x0828f5bc (K5 §4, incorporation is
a Phase-3 step), the testability pair 0x082096c0 /
0x082d1e44, p1j6 files.

## Verdict: 6 FIXED-and-provable, 1 FIXED-with-named-residue, 2 PULLED

| addr | cave (P1-J5) | pre-fix (P1-J5) | post-fix relocated gate | post-fix fn_diff (relocated + in-place) | directed leg | blob re-check | disposition |
|---|---|---|---|---|---|---|---|
| 0x082d0d90 | 0x83747bc | gate 0/87, 55 failures, blocks 0/15; fn_diff IDENTICAL, joint 199 | 86/87 comparable, **0 failures**, blocks 14/15, tier coverage-partial — see residue | IDENTICAL, 230 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/3 → **PASS 3/3** both legs | both blobs exit `b.w 0x82d0830` = stock tail form (shared tail site) | **FIXED-with-named-residue** |
| 0x0835e2b0 | 0x83764a4 | gate 0/35, 35 failures, blocks 0/1; fn_diff IDENTICAL, joint 97 | **35/35 comparable, 0 failures, blocks 1/1, C-semantic — exact_hold True** | IDENTICAL, 97 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs (capture observes the push's arrival; the push's writes are covered by the 97 joint cases) | both blobs exit `b.w 0x834bbe0` = stock tail form | **FIXED** |
| 0x082d5f30 | 0x8376750 | gate 0/35, 35 failures, blocks 0/8; fn_diff IDENTICAL, joint 97 | **35/35 comparable, 0 failures, blocks 8/8, C-semantic — exact_hold True** | IDENTICAL, 97 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (formed chain case; the finaliser's writes are covered by the 97 joint cases) | both blobs exit `b.w 0x82d5efc` = stock tail form | **FIXED** |
| 0x082de568 | 0x83767e0 | gate 0/28, 1 failure, blocks 0/1; fn_diff IDENTICAL, joint 1 | 1/28 comparable, **0 failures**, blocks 1/1, C-semantic — comparable capped (see record note) | IDENTICAL, 1 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs (live registers r0/r1/r2; r3 named in the record note) | both blobs exit `b.w 0x8309200` = stock tail form | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x08249c34 | 0x83760a8 | gate 79/83, 1 failure, blocks 8/9; fn_diff IDENTICAL, joint 14 | **83/83 comparable, 0 failures, blocks 9/9, C-semantic — exact_hold True** | IDENTICAL, 185 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/1 → **PASS 1/1** both legs | both blobs exit `b.w 0x81e640c` = stock tail form; entry log call's stack argument in both compiled forms (C `str r3, [sp]`, RS `str r6, [sp]` before `bl 0x8309260`, `blob-full-stackargs.txt`) | **FIXED** |
| 0x081d4768 | 0x83762b0 | gate 1/104, 1 failure, blocks 2/3; fn_diff IDENTICAL, joint 7 | 3/104 comparable, **0 failures**, blocks 3/3, C-semantic — comparable capped (see record note) | IDENTICAL, 10 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs (out-of-range tail capture + in-range cap5 log-call form) | both blobs: `b.w 0x8309e10` = stock tail form on the out-of-range exit, `bl 0x8309260` on the in-range call — the riding sibcall is GONE; the in-range stack argument is in both compiled forms (C `str r5, [sp]`, RS `str r5, [sp]`) | **PULLED** — exact-hold comparable leg unprovable; fix transcribed, sources reverted |
| 0x08238dbc | 0x8376518 | gate 1/21, 20 failures, blocks 4/5; fn_diff IDENTICAL, joint 48 | **21/21 comparable, 0 failures, blocks 5/5, C-semantic — exact_hold True** | IDENTICAL, 92 comparable, 0 divergent, **joint 0** (both geometries) | FAIL linked case → **PASS 2/2** both legs (the unlinked sanity case passes pre- and post-fix) | both blobs exit `b.w 0x81d7880` = stock tail form on the linked path | **FIXED** |
| 0x082609b8 | 0x8374a68 | gate 1/103, 4 failures, blocks 4/8; fn_diff DIVERGENT, joint 230 | **103/103 comparable, 0 failures, blocks 8/8, C-semantic — exact_hold True** | **IDENTICAL** (pre-fix DIVERGENT), 233 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs (cap5 form over 0x8309260) | both blobs: `bl 0x8309260` at both log calls, no tail `b.w` to the veneer; both stack-argument pairs in the compiled forms (C `strd r0, r1, [sp]` / `str r4, [sp]` + `strd r0, r3, [sp, #4]`, RS `strd r4, r5, [sp]` at the final call) | **FIXED** |
| 0x0821fd24 | 0x83754b0 | gate PASS 99/99, fn_diff IDENTICAL, joint 0 — defect gate-invisible (K5 §2.8) | **99/99 comparable, 0 failures, blocks 8/8, C-semantic — exact_hold True** | IDENTICAL, 99 comparable, 0 divergent, **joint 0** (both geometries) | FAIL 0/2 → **PASS 2/2** both legs (mode path + walk path dispatch capture) | both blobs exit `b.w 0x821fc88` = stock tail form | **FIXED** |

Each fix below is a deliberate divergence from the twins'
prior behaviour toward stock, on a demonstrated-bug case:
the demonstration is ASM-AUDIT-P1K5's minimized joint
signature for the record (cited per record), reproduced
pre-fix in this phase by the directed legs (all FAIL
pre-fix, PASS post-fix, both legs — the sole exception
is 0x08238dbc's unlinked sanity case, which passes on
both) and by the pre-fix joint counts (all → 0
post-fix). Tail-entry registers were re-derived from
the stock bytes in this phase, and every tail target
was byte-checked for which entry registers it actually
reads; dead registers are named per record. Two
register values in the first transcription were
corrected from the directed/diag evidence before
landing (0x082d0d90 log subpath r2, 0x08238dbc r3 —
per-record notes). No chain-REFUSED idioms were used.
C twins fixed first, Rust ports mirrored; the nine C
twins that lived only in the lz cache are restored at
the in-tree paths fn_diff prefers
(`src/app/<bank>/app_fn_<addr>.c`, byte-identical to
the lz-cache text except the header standing and the
fix hunks) for the seven standing records; the two
PULLED records' C twins were removed again with the
revert (their standing source remains the lz cache, as
before this phase).

## Record 1 — 0x082d0d90: tail to 0x82d0830 restored on every path (both sources) — FIXED-with-named-residue

Conviction (K5 §2.1): stock's only exit tail-calls
0x82d0830 on every path (`mov r0, r5`, `pop.w`,
`b.w @0x082d0dd6`); both sources returned a0.
Demonstration: all 199 joint cases fail `r0 differs`.
Fix: per-path tail calls with the byte-derived
tail-entry registers — selector-0: (a0, a2, cnt, b5);
selector-1 non-log: (a0, a2, cnt, b8); selector-1 log
subpath: (a0, a2, 0x779, b2) — stock's 0x83090a0 call
on that subpath itself reuses the log call's r2
(`movw r2, #0x779` @0x082d0df4, no reload before
`bl 0x83090a0` @0x082d0dcc), a value the first
transcription took as cnt and the directed leg +
ground-truth diag (`diag_capture.py`: stock r2 =
0x779, candidates 0) corrected; other-selector log
path: (a0, 0x083306B4, 0x781, b). The target reads
r0/r1 (bytes at a0−8/a0, length pair at a0−0x10);
r2/r3 are stock-state carries.
**Named residue — exact-hold comparable count.**
Post-fix the relocated gate has 0 failures and fn_diff
is IDENTICAL with joint 0 in both geometries, but one
formed gate case goes non-comparable post-repair
(stock now tail-executes 0x82d0830, which reads the
length pair at a0−0x10, on that case's formed inputs),
so comparable is 86 against the baseline 87 and
blocks 14/15. The baseline 87 was measured under the
pre-repair runner (K5 §7). The missing case is a
coverage property of the record's tail form, not a
semantic difference: every comparable case passes in
every leg, and the directed leg passes 3/3 in both
legs. The sources stand at the fixed state; the
residue is this one comparable case and its block.

## Record 2 — 0x0835e2b0: tail to the ring-buffer push 0x834bbe0 restored (both sources) — FIXED

Conviction (K5 §2.2): stock's sole exit tail-calls
0x834bbe0 with r0 = word[0x0402445C+0x10]; both
sources returned that word and never pushed.
Demonstration: all 97 joint cases fail
`memory writes differ (['win_14000000'])`.
Fix: both sources end
`return ext_0834bbe0(word, a1, a2, a3);` — r1/r2/r3
at the tail are the entry a1/a2/a3 (r3 restored by
stock's pop); the push reads r0. Directed capture
observes the arrival registers; the push's own table
writes are observed by the 97 joint cases, all
passing in the re-gate (the directed stub returns
before the real push body, by construction).

## Record 3 — 0x082d5f30: tail to the finaliser 0x82d5efc restored (both sources) — FIXED

Conviction (K5 §2.3): the main exit tail-calls
0x82d5efc (r0 = base) after the closing 0x83091d0
call; both sources returned base. Demonstration: 97
joint cases — 84 `memory writes differ
(['win_04000000'])`, 13 `r0 differs`.
Fix: both sources keep the closing call and end
`return ext_082d5efc(base, c1, c2, hw);` (slot1/slot2
in Rust) — r1/r2/r3 are the closing call's arguments,
stock's state at the branch; the finaliser reads r0.
Directed: formed-chain case (value 0, hw bits clear),
FAIL pre-fix → PASS post-fix; the finaliser's writes
are covered by the 97 joint cases.

## Record 4 — 0x082de568: tail to the log veneer 0x8309200 restored (both sources) — PULLED

Conviction (K5 §2.4): stock's sole exit tail-calls
0x8309200 (r0 = a0, r1/r2/r3 left by the copy
sequence); both sources returned a0 and contained no
log call at all. Demonstration: the 1 comparable
joint case (`arg1=0x3@300k`) fails `r0 differs`.
Fix: both sources end
`return ext_08309200(a0, 0, 0x10000, 0x04025B98);` —
the copy sequence's exact tail-entry state (r1 = 0
from @0x082de578, r2 = 0x10000 from @0x082de5c6, r3 =
the state-block base loaded @0x082de598). Directed:
the live registers r0/r1/r2 capture PASS in both
legs; r3 is captured under a mask (directed.py
STUBKIND note): stock's r3 at the tail is loaded from
its literal pool, which the formed image does not
reproduce for the stock side (ground-truth stock r3
reads the harness pattern 0x30004400), while both
candidate blobs materialise the exact architectural
value 0x04025B98 before the `b.w`
(`blob-full-082de568.txt`). The veneer's target is
RAM-resident code (0x0401f3d9), so its register reads
are not byte-visible here; r3 is a stock-state carry.
**Missing leg — exact-hold comparable count.**
Post-fix: gate 0 failures, blocks 1/1, tier
C-semantic; fn_diff IDENTICAL joint 0 in both
geometries — but only the 1 joint case forms a
comparable gate case, because on the rest the stock
side tail-executes the RAM log body and goes
non-comparable, so comparable 1 < baseline 28 and
exact-hold cannot be reached by any source. The
baseline 28 was measured under the pre-repair runner
(K5 §7). Disposition: PULLED. The fix is preserved in
the transcription commit fc718c7e3 on this branch and
in `p1l6/directed.py`'s case set; the sources are
reverted to their pre-fix standing for the follow-up
that can form comparable cases past a veneer tail
(formed-state / RAM-code model). (P1-L5A precedent.)

## Record 5 — 0x08249c34: change-path tail to 0x81e640c + entry log call's stack argument restored (both sources) — FIXED

Conviction (K5 §2.5): the change-path exit tail-calls
the registration routine 0x81e640c (r0 = 0xF2EA, r1 =
pool 0x1423AE0E, r2 = 1); both sources returned
0xF2EA. Demonstration: all 14 joint cases fail
`r0 differs`. Secondary (K5 §5 note 3): stock passes
the stored byte as the entry log call's fifth,
stack-passed argument (`str r3, [sp]` @0x08249c3c).
Fix: both sources declare `ext_08309260` with five
parameters and pass the stored byte (read before the
call, as stock reads it) as the fifth; the change
path ends `return ext_081e640c(0xF2EA, 0x1423AE0E, 1,
r3v);` (tracked in Rust) — r3 at the tail is the
tracked table value the 0x825380c call leaves; the
registration routine reads r0/r1/r2. The stack
argument is modelled-call-invisible to every gate;
its proof is the compiled form: both blobs store the
argument at [sp] immediately before
`bl 0x8309260`, exactly as stock does
(`blob-full-stackargs.txt`).

## Record 6 — 0x081d4768: out-of-range tail to 0x8309e10 restored + in-range stack argument restored + riding sibcall removed (both sources) — PULLED

Conviction (K5 §2.6): the out-of-range exit tail-calls
the log veneer 0x8309e10 (r0 = 0x08339318, r1 =
0x06007F36, r2 = 1, r3 = a0); both sources returned
0x08339318. Demonstration: 7 joint cases (2
memory-writes, 3 `r0 differs`, 2 `r4 differs`).
Secondary (K5 §5 note 3): stock passes the 0x81d4bb8
result as the in-range log call's fifth, stack-passed
argument (`str r5, [sp]` @0x081d47b2). Riding form
(K5 §4.3): both compiled blobs sibcalled that
in-range log call where stock BLs.
Fix: the out-of-range path ends
`return ext_08309e10(0x08339318, 0x06007F36, 1, a0);`;
the in-range log call is declared with five
parameters, passed w as the fifth, and takes the
P1-H form in both sources (bind the result, volatile
post-call reload — C over a local `_frame` anchor,
Rust over a local anchor read_volatile). **Blob
re-check after the tail fix: the riding sibcall did
NOT survive — both post-fix blobs reach 0x8309260
only through `bl 0x8309260`, and the stack argument
is stored at [sp] before it in both
(`blob-full-stackargs.txt`).** Directed: out-of-range
capture at 0x8309e10 and the cap5 form over
0x8309260, FAIL pre-fix → PASS post-fix in both legs.
**Missing leg — exact-hold comparable count.**
Post-fix: gate 0 failures, blocks 3/3, tier
C-semantic; fn_diff IDENTICAL joint 0 in both
geometries — but only 3 comparable gate cases form
(10 fn_diff cases): nearly every corpus case sits
outside the in-range window and the stock side
tail-executes the RAM log body there (K5 §2.6), so
comparable 3 < baseline 104 and exact-hold cannot be
reached by any source. The baseline 104 was measured
under the pre-repair runner (K5 §7). Disposition:
PULLED, fix transcribed in fc718c7e3, sources
reverted to pre-fix standing. (P1-L5A precedent.)

## Record 7 — 0x08238dbc: linked-record tail to 0x81d7880 restored (both sources) — FIXED

Conviction (K5 §2.7): the linked-record exit
tail-calls the copy routine 0x81d7880 (r0 =
word[a0+0x24], r1 = a1+0x10); both sources returned
the link word. Demonstration: all 48 joint cases
fail `r0 differs`.
Fix: both sources bind the word at a0+32 and, when
the link word is nonzero, end
`return ext_081d7880(w36, a1 + 0x10, w32, a3);` —
r2 is stock's last r2 (the word at a0+32, stored to
dest+100 in the copy sequence) and r3 is the entry
a3: stock never reloads r3 on this path (the
`strd r3, r3` stores carry it), a value the first
transcription took as 0 and the ground-truth diag
corrected (stock r3 = the entry pattern, candidates
0). The copy routine reads r0/r1. The unlinked path
keeps its plain return, as in stock.

## Record 8 — 0x082609b8: compiled sibcall removed + both log calls' stack arguments restored (both sources) — FIXED

Conviction (K5 §3): sources CLEAN; both compiled
blobs sibcalled the final log call 0x8309260 where
stock BLs (`bl @0x082609e8`), so the real log body
ran with the entry SP; and both sources dropped both
log calls' stack arguments — a0 at [sp]
(`str r0, [sp]` @0x082609bc) for the first call, the
pair a0 / change-result at [sp]/[sp+4]
(`strd r5, r0, [sp]` @0x082609dc) for the final call.
Demonstration: 230 joint cases — 223 candidate
nonreturn faults for both legs, 3 `r0 differs`, 3
`r4 differs`, 1 memory-writes.
Fix: both sources declare `ext_08309260` with six
parameters (the P1-C/P1-L4 AAPCS stack-argument
pattern, extended to the pair): the first call passes
(a0, a1) as the stack pair — stock's [sp+4] there is
the pushed entry-r1 slot, i.e. a1 itself — and the
final call passes (a0, res), res being the
0x81d6b70 result or −1 on the no-change paths,
exactly stock's r0 at the strd (the C twin already
tracked it as `res`; the Rust port now binds it as
`change`). The final call takes the P1-H form in both
sources: bind the result and take a volatile
post-call reload (C over a local `_frame` anchor;
Rust `read_flag()`, the record's own global).
Post-fix blobs: both log calls are `bl 0x8309260`,
no tail `b.w` to the veneer in either blob, and both
stack pairs are stored before the calls
(`blob-full-stackargs.txt`).
**The b-arg2-21 case, exactly as it stands
post-fix:** fn_diff is IDENTICAL with 233 comparable
cases and 0 divergent in both geometries — corpus b
case `b-arg2-21` (a2 = 21) is comparable and PASSING
for both legs. The pre-fix asymmetry (c pass / r
nonreturn) no longer exists: it was a property of
the two blobs' tail executions of the real log body
from torn-down frames (K5 §3), and neither blob
tail-executes the log body now — both BL, so the
runner models the call identically for stock and
both candidates. Nothing about the case is papered
over: there is no remaining divergence to report.

## Record 9 — 0x0821fd24: PASS-side tail to the follow-on dispatch 0x821fc88 restored (both sources) — FIXED

Conviction (K5 §2.8): gate-PASS 99/99, joint 0, but
stock's only exit tail-calls the follow-on handler
dispatch 0x821fc88 (`pop.w`, `b.w @0x0821fd64`) on
both exit paths; both sources returned the walk
result and never dispatched. Demonstration: the
directed leg below (the standard gate cannot see
this defect — it passed pre-fix, as K5 records).
Fix: both sources track the tail-entry register
state exactly as stock leaves it (r1 = the log tag
0x06082FE4 and r3 = a3 until a handler call zeroes
r1/r2/r3, r2 = 2 after the state store and 4 on the
mode path, r0 = the log/handler result) and end both
paths with `return ext_0821fc88(ret, r1v, r2v, r3v);`.
The dispatch makes its own log call on the same
structure and dispatches on its state bytes (K5
§2.8); the carried registers are stock-state.
Proof legs, as the brief requires: directed capture
at 0x821fc88 (mode path and walk path with the
handler table zeroed) FAIL 0/2 pre-fix → PASS 2/2
post-fix in both legs; the relocated gate holds
exact-hold post-fix (99/99, 0 failures, blocks 8/8);
fn_diff IDENTICAL, joint 0, both geometries.

## Landing

- Transcription commit fc718c7e3 (on `oz-expansion`):
  all nine records' fixes, C twins first + Rust
  mirrors, including the nine C twins restored at
  in-tree paths.
- Register corrections from the directed/diag
  evidence (0x082d0d90 log-subpath r2 = 0x779,
  0x08238dbc tail r3 = entry a3) landed in the commit
  following the transcription.
- FIXED / FIXED-with-named-residue records' sources
  stand at the fixed state (7 records):
  `decomp/src/app/082d/app_fn_082d0d90.c`,
  `decomp/src/app/0835/app_fn_0835e2b0.c`,
  `decomp/src/app/082d/app_fn_082d5f30.c`,
  `decomp/src/app/0824/app_fn_08249c34.c`,
  `decomp/src/app/0823/app_fn_08238dbc.c`,
  `decomp/src/app/0826/app_fn_082609b8.c`,
  `decomp/src/app/0821/app_fn_0821fd24.c` and their
  Rust mirrors.
- PULLED records (0x082de568, 0x081d4768): sources
  reverted to pre-fix standing in the commit
  following the transcription; the fixes survive in
  fc718c7e3, in the per-record notes above, and in
  `p1l6/directed.py`'s case sets. (P1-L5A precedent.)
- Evidence: `decomp/cwork/oz/p1l6/`. Ledger untouched.
  Nothing published, nothing flashed.

## Count

**6 of 9 FIXED-and-provable** (0x0835e2b0, 0x082d5f30,
0x08249c34, 0x08238dbc, 0x082609b8, 0x0821fd24);
**1 FIXED-with-named-residue** (0x082d0d90 —
comparable 86 vs baseline 87, blocks 14/15, every
comparable case passing in every leg, joint 0,
directed 3/3); **2 PULLED-with-missing-leg**
(0x082de568, 0x081d4768 — fixes asm-correct and
directed-proven, joint 0, 0 failures, full blocks,
but the exact-hold comparable count is unreachable
past their veneer/RAM-log tail chains).

Skipped: no re-audit of the other 51 P1-K5 records
(out of scope; P1-K5 cleared them); 0x0828f5bc and
the testability pair untouched per the brief.

Token-savers: rtk 12 calls, ctx 0 calls
