# RESULTS-OZ-P1L2 — Task OZ Phase 1-L2: fix 0x081f8d70 (multi-tail dispatch defect, Phase 1-K asm finding)

Date: 2027-01-01. Worktree `oz-wt`, branch `oz-expansion`.
Evidence: `decomp/cwork/oz/p1l2/` (disx.py + handlers-dis.txt,
directed_081f8d70.py + directed-{prefix,postfix,
postfix-standing}.log, blob_check.py + blob-after.txt,
verify.py + verify-081f8d70.json, gate/fndiff logs for both
geometries). Ledger untouched.

## Verdict: FIXED-with-named-residue

| addr | cave (P1-J) | pre-fix (P1-J) | post-fix relocated gate | post-fix in-place gate | fn_diff (both geometries) | directed leg | disposition |
|---|---|---|---|---|---|---|---|
| 0x081f8d70 | 0x8368b38 | 87/94 comparable, 1 failure (joint@081f8dc6 r0 differs, the 0x220 tail block), blocks 9/16, fn_diff IDENTICAL but joint_fail(a+b)=1 | 93/94 comparable, **0 failures**, blocks 15/16, verdict coverage-partial | 93/94 comparable, **0 failures**, blocks 15/16, coverage-partial | IDENTICAL, 229 comparable (a 93/94, b 136/136), 0 divergent, **joint_fail(a+b)=0** | pre 1/8 → post 8/8, both legs | FIXED-with-named-residue (formed-state coverage, below) |

Corpus c untestable in every run (no harvest supplied), as
in Phase 1-J/1-L.

**Named residue (the missing leg is formed-state coverage,
not behaviour):** exact-hold stays out of reach because the
formed gate covers 15/16 blocks and corpus a forms 93 of
its 94 cases — 1 joint case is non-comparable and 1 block
uncovered, the pre-existing formed-state side P1-J already
reported (formed blocks collapsed 16/16 → 9/16 pre-fix on
the same side). Every comparable case passes: 0 failures,
0 divergent, joint_fail 0 in both geometries, and the
directed leg observes all 7 key paths individually (below).
No divergence is hidden by the residue: the uncovered
formed-state case is a coverage gap, and each of the 7
handler paths it could belong to is proven by the directed
leg under identical pokes for stock and both candidates.

## Dispatch semantics (diagnosed from the stock bytes)

Stock (`asm-audit-p1k-scratch/dis_081f8d70.txt`, span 184 B)
logs via `bl 0x08309260` @0x081f8d84, then compares the
halfword at [a0+4] against 0x200, 0x201, 0x20E, 0x20F,
0x220, 0x240, 0x250. Any other value returns 0
(`pop {r4, r5, pc}` @0x081f8db2). On each accepted key it
tears the frame down (`add sp, #0xc; pop.w {r4, r5, lr}`)
and exits by unconditional tail branch to a distinct
handler entry below the record, with (r0, r1) = (a0, a2):

| key | tail branch | handler |
|---|---|---|
| 0x200 | @0x081f8dde | 0x081f8a94 |
| 0x201 | @0x081f8dec | 0x081f8afe |
| 0x20e | @0x081f8dfa | 0x081f8bba |
| 0x20f | @0x081f8e08 | 0x081f8bfa |
| 0x220 | @0x081f8dd0 | 0x081f8c54 |
| 0x240 | @0x081f8e16 | 0x081f8c94 |
| 0x250 | @0x081f8e24 | 0x081f8cc4 |

Handlers hand-verified from the bytes
(`p1l2/handlers-dis.txt`): all 7 are full function entries
(`push {..., lr}`), take the record in r0 and the payload
pointer in r1, call 0x081f4214 with (0x5b, <their key>, …,
payload) to obtain the key's sub-record, process the
record's entry list ([record+6] count), and return their
own result — which, via the tail branch, is the
dispatcher's result. r2/r3 are dead at handler entry:
every handler overwrites both before any use (each begins
by moving r1 into r3 or a saved register and setting its
own r2). The handlers are NOT separate census records —
they lie in the unconverted gap between census record
0x081f8a20 (ends 0x081f8a90) and this record — so the
faithful source form is `ext_` calls to the stock entries,
per every previous tail fix.

Both sources rendered every accepted key as `return a0`
(C twin) / `record` (Rust port): no handler was ever
reached. The record pointer is the handlers' first
argument, not the return value.

## The fix

- C twin: each accepted case now returns
  `ext_081fXXXX(a0, a2, 0u, 0u)` for its key's handler,
  with a comment naming the stock tail form and the dead
  r2/r3. Restored at the standing path fn_diff prefers,
  `src/app/081f/app_fn_081f8d70.c` (byte-identical to the
  fixed lz-cache text the gate previously resolved to;
  fn_diff's `recover_c_source` prefers the in-tree path,
  and the post-restore runs resolve there — see the
  `record:` line of directed-postfix-standing.log).
- Rust mirror: `src/rust/record_key_accept_check__081f8d70.rs`
  — the match arms call the same seven `ext_` handlers
  with (record, payload, 0, 0); header understanding
  corrected (dispatch, not return-the-record).

## Directed leg (per key, OE/P1-C construction)

`p1l2/directed_081f8d70.py`: a capture stub poked over
EACH handler entry stores the tail-arrival registers
r0, r1 to RAM slot 0x04006000 and returns via `bx lr`;
cases seed a RAM record at 0x04006100 with each accepted
key at +4 (payload pointer a2 = 0x04006200) plus one
rejected key 0x123 as sanity. Stock and both candidates
run under identical pokes/case ids.

- Pre-fix (`directed-prefix.log`): all 7 accepted cases
  FAIL in both legs ("memory writes differ" — the capture
  slot is never written); sanity PASS. C 1/8, RS 1/8.
- Post-fix (`directed-postfix.log`, re-confirmed against
  the standing C path in `directed-postfix-standing.log`):
  8/8 PASS in both legs.

## Asm re-audit: CLEAN

Compiled blobs post-fix (`p1l2/blob-after.txt`, fn_diff
compile path): both candidates exit on accepted keys by
tail `b.w` to exactly the seven stock handler entries
(C blob: 0x081f8dea→0x081f8c54, …dfa→0x081f8a94,
…e0a→0x081f8afe, …e1a→0x081f8bba, …e2a→0x081f8bfa,
…e3a→0x081f8c94, …e4a→0x081f8cc4; Rust blob: the same
seven targets) — stock's own exit form, per key. Checklist:
(a) exits match stock (return 0 on reject; per-key tail
branch on accept); (b) no TBB/TBH; (c) no register-indirect
transfer introduced; (d) pools/constants unchanged
(0x083393DC / 0x06026258, log call args identical);
(e) callee set = {0x08309260 log, 7 handlers} = stock.

## Re-verification (fresh runs, this phase; `p1l2/verify.py`)

P1-J recipe (NY rs=o3, c=o2), production Blood daemon,
cave 0x8368b38 from `p1j/ext-assignment-shard1.json`:

- Relocated gate: 93/94 comparable, 0 failures, blocks
  15/16 (pre-fix 87/94, 1 failure, 9/16).
- Relocated fn_diff: IDENTICAL, 229 comparable, 0
  divergent, joint_fail(a+b) = 0 (pre-fix joint 1).
- In-place gate: 93/94 comparable, 0 failures, blocks
  15/16.
- In-place fn_diff: IDENTICAL, 229 comparable, 0
  divergent, joint_fail(a+b) = 0.

Skipped: no re-audit of the other 59 P1-K records (out of
scope; P1-K cleared them). The 1-block / 1-case formed
residue is named, not chased — closing it needs a
formed-state leg for the handler paths, and the directed
leg already observes every one of those paths directly.
