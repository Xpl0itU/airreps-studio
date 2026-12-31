# RESULTS-OZ-P1C — Task OZ Phase 1-C: fix three tail-class defects (OC pattern)

Date: 2026-12-31. Worktree `oz-wt`, branch `oz-expansion`.
Method: OC pattern exactly — C twin fixed first, Rust port
mirrored, no silent divergence, minimized reproduction per
record (pre-fix fails, post-fix passes). Re-gate per record:
in-place + relocated gate at its `oz-worklist-ranked.csv`
pack_fragment cave + fn_diff corpora a,b,c via the p1ab
tooling (`p1c/run_gates.py`, adapted from `p1ab/run_gates.py`;
production daemon, no pin — `AE2RUN_BIN` unset throughout).
Acceptance: exact-hold AND fn_diff IDENTICAL AND
joint_fail(a+b) == 0. Corpus c untestable in every row (no
harvest supplied, same as P1AB). Ledger untouched.
Per-record accounts: `p1c/account-<tag>.json`, logs
`p1c/gate-<tag>.log`, `p1c/fndiff-<tag>.json`.

## Outcome: 3 FIXED-and-provable, 0 pulled

| Record | Root cause (from asm) | Repro (pre → post) | Relocated gate (base) | fn_diff a / b comparable, divergent, joint_fail | Asm re-audit | Disposition |
|---|---|---|---|---|---|---|
| 0x0825ef5c | Changed-path exit is a tail branch, sources returned | Directed leg: changed cases FAIL both legs → PASS 4/4 | 113 (113), 0 failures, blocks 4/4, C-semantic — exact hold | 113/0/0, 130/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |
| 0x081d7460 | Sole exit is a tail branch, sources returned | Gate 0 comparable / 35 failures → 35 / 0 | 35 (35), 0 failures, blocks 1/1, C-semantic — exact hold | 35/0/0, 62/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |
| 0x081f7560 | Callee reads the record from the caller's stack top; twins built it in a private frame array and passed no stack arguments | Gate 1 comparable / 34 failures → 35 / 0 | 35 (35), 0 failures, blocks 1/1, C-semantic — exact hold | 35/0/0, 62/0/0, IDENTICAL, joint 0 | CLEAN | FIXED |

---

## 1. 0x0825ef5c — tail branch on the changed path (asm FINDING, gate PASS)

**Root cause (asm, ASM-AUDIT-P1 record 8, checklist (a)).**
Stock has two exits: `pop {r4, pc}` at 0x0825ef82 when the
cached pointer at 0x1423B3A0 is 0 or its +12 byte already
equals a0; on the changed path (store at 0x0825ef78
executed) the exit is `pop.w {r4, lr}` at 0x0825ef7a plus
`b.w 0x0825c368` at 0x0825ef7e. Both sources returned the
0x08309260 result on every path. The standard corpora
cannot convict this (P1AB gate: 113/113 PASS): on every
path they form, the tail target is observationally a plain
return of that result.

**Fix.** C twin (restored at the standing path
`src/app/0825/app_fn_0825ef5c.c`; the named IJ4 twin at
`src/app/0825/update_cached_byte_if_changed__0825ef5c.c`
carries the identical fix): on the changed path, after the
store, `return ext_0825c368(res, 0u, b, p)` — r0 = the
0x08309260 result, r2 = the old cached byte, r3 = the
cached record pointer, exactly the stock tail-entry state;
r1 is dead (the target's first use of r1 is the overwrite
`ldr r1, [r3]` at 0x0825c36e, r3 itself loaded from its own
pool word 0x1423B2E8 at 0x0825c390), so 0 is passed. Rust
mirror in `src/rust/update_cached_byte_if_changed__0825ef5c.rs`:
same tail call with (res, 0, old, record) on the changed
path only.

**Directed repro (the leg the task required).**
`p1c/directed_0825ef5c.py` (OE construction): a capture
stub poked over the tail target entry 0x0825C368 stores
the tail-arrival registers r0, r2, r3 to RAM slot
0x04006000 and returns via `bx lr`; cases seed the cached
pointer with a RAM record at 0x04006100 whose +12 byte
differs from a0 (changed), equals a0 (unchanged sanity),
or the pointer is 0 (sanity). Pre-fix
(`p1c/directed-0825ef5c-prefix.log`): both changed cases
FAIL in both legs ("memory writes differ" — the capture
slot is never written), sanity cases PASS — C 2/4, RS 2/4.
Post-fix (`p1c/directed-0825ef5c-postfix.log`): 4/4 PASS
in both legs.

**Re-gate.** Relocated at cave 0x08327930, NY rs=json
c=o2: comparable 113 = baseline 113, failures 0, blocks
4/4, verdict C-semantic (exact hold). fn_diff IDENTICAL,
a 113 comparable / 0 divergent / joint_fail 0, b 130 / 0 /
0, comparable_total 243, joint_fail(a+b) 0.

**Asm re-audit (same checklist as ASM-AUDIT-P1).** (a)
Exits now match both stock exits, tail-entry registers as
above. (b) No TBB/TBH. (c) No register-indirect. (d) Pool
0x060BAB37 / 0x08339008 / 0x1423B3A0 unchanged and matched.
(e) Callee set {0x08309260 (unchanged args), 0x0825C368
(changed path only)} = stock. **Verdict: CLEAN (C and
Rust).**

## 2. 0x081d7460 — sole exit is a tail branch (asm FINDING + gate FAIL)

**Root cause (asm, ASM-AUDIT-P1 record 9, checklist (a)).**
No return exists in the 54 B span: the sole exit is
`pop.w {r3, lr}` at 0x081d748e plus `b.w 0x081d9c3c` at
0x081d7492, entered with r0 = the 0x081D9BAC(5,0,0,1)
result. The tail block at 0x081D9C3C stores 0 to [r0+8]
and [r0+0x18] and branches to 0x081D9C20, which zeroes
[r0+4], [r0+0xC], [r0+0x10], [r0+0x19], [r0+0x1C] and
[r0+0x20] (strd/str/strb of 0) and
tail-branches to 0x081D9428 with r0 = 1, r1 = 0,
r2 = pool word at 0x081D9C38 = 0x04259108, r3 = 0; that
call's result is the function's result. Both sources
ended `return ext_081d9bac(5, 0, 0, 1)`, dropping every
one of those writes and returning the wrong r0. P1AB
repro: 0 comparable / 35 failures in-place and relocated,
first case all-zero "r0 differs".

**Fix.** C twin restored at `src/app/081d/app_fn_081d7460.c`:
the four constant-argument calls unchanged, then
`return ext_081d9c3c(ext_081d9bac(5u, 0u, 0u, 1u), 0u, 0u, 0u)`.
r1..r3 at the tail entry are dead — the block sets r2
itself and the continuation sets r1, r2, r3 before every
read (byte-verified in the disassembly above) — so 0 is
passed for them. Rust mirror in `src/rust/fn_081d7460.rs`:
same final tail call.

**Re-gate.** Relocated at cave 0x08327d92, NY rs=json
c=o2: comparable 35 = baseline 35, failures 0, blocks
1/1, verdict C-semantic (exact hold; pre-fix 0/35).
fn_diff IDENTICAL, a 35 / 0 / 0, b 62 / 0 / 0,
comparable_total 97, joint_fail(a+b) 0.

**Asm re-audit.** (a) Sole exit is now the tail call with
r0 = the 0x081D9BAC result, matching stock; the block and
continuation execute from the stock image in both legs,
so their writes and the final 0x081D9428 result are
stock's own. (b) None. (c) None. (d) No pool; movw
constants 0x2503 / 0x0501 / 0x16 / 5 unchanged. (e) Callee
order and arguments unchanged, plus the tail target
0x081D9C3C. **Verdict: CLEAN (C and Rust).**

## 3. 0x081f7560 — the record is the callee's stack-argument block (gate FAIL, asm exit CLEAN)

**Root cause (triple-source, from the stock
disassembly).** The exit form was never the defect
(ASM-AUDIT-P1 record 3: CLEAN). Stock builds a 7-word
record at its own sp (`sub sp, #0x20` at 0x081f7562;
stores at [sp+0x00..0x18]: a3, stack-arg bytes/half from
[sp+0x28..0x38], constant 2 at [sp+0x10]) and calls
0x081F7474 with `bl` at 0x081f758a — so the record IS the
callee's stack-argument block. The callee reads it back
from its own stack slots after `push.w {r4..sb, lr}` +
`sub sp, #0x1c`: byte at [sp+0x4C] = record +0x14, byte
at [sp+0x3C] = record +4, byte at [sp+0x48] = record
+0x10 (the constant 2), byte at [sp+0x50] = record +0x18,
half at [sp+0x44] = record +0xC, byte at [sp+0x40] =
record +8, half at [sp+0x38] = record +0. First
divergence on the all-zero case: at 0x081f74b6 the callee
branches on the record +0x10 byte (`cbnz r4, 0x81f7524`)
— stock sees 2, the twins' callee sees whatever lies at
the candidate's unrelated stack top (0 on all-zero),
because both twins built the record in a private frame
array (`_frame` / the Rust frame buffer) and called the
callee with register arguments only. Under the old
abstracted-callee runner this was invisible; the
production runner executes the callee, so its return
diverges: P1AB repro 1 comparable / 34 failures in-place
and relocated, first case all-zero "r0 differs",
fn_diff joint_fail a 34/35, b 61/62 (C leg failing the
same cases — a shared C-twin defect the Rust port
mirrors).

**Fix.** C twin restored at `src/app/081f/app_fn_081f7560.c`:
the _frame record build is kept verbatim, then the seven
record words are passed to the callee as its stack
arguments (AAPCS slots 5..11) in stock order —
`ext_081f7474(a0, a1, a2, 1u, w984, w988, w992, w996,
w1000, w1004, w1008)` read back from the frame words just
stored (a3; byte from +1024; byte from +1028; half from
+1032; constant 2; byte from +1036; byte from +1040).
Rust mirror in `src/rust/pack_frame_record__081f7560.rs`:
the field values are held in locals as they are stored
and passed in the same slots. No chain-REFUSED idiom is
used in either source.

**Re-gate.** Relocated at cave 0x08366d54, NY rs=o3
c=o2: comparable 35 = baseline 35, failures 0, blocks
1/1, verdict C-semantic (exact hold; pre-fix 1/34).
fn_diff IDENTICAL, a 35 / 0 / 0, b 62 / 0 / 0,
comparable_total 97, joint_fail(a+b) 0.

**Asm re-audit.** (a) Exit unchanged and CLEAN: return of
the callee's result, `pop {r4, pc}` at 0x081f7590. (b)
None. (c) None. (d) No pool; the stack-passed source
offsets and widths match stock store-for-store (record
+0 a3 word, +4 byte, +8 byte, +0xC half, +0x10 constant
2, +0x14 byte, +0x18 byte). (e) Callee 0x081F7474 now
receives exactly the register arguments (a0, a1, a2, 1)
and the stack-argument block stock leaves for it.
**Verdict: CLEAN (C and Rust).**

---

## Landing

Sources changed (committed on `oz-expansion`):
- `decomp/src/app/0825/app_fn_0825ef5c.c` (C twin restored
  with fix) and `decomp/src/app/0825/update_cached_byte_if_changed__0825ef5c.c`
  (named IJ4 twin, identical fix).
- `decomp/src/app/081d/app_fn_081d7460.c` (C twin restored
  with fix).
- `decomp/src/app/081f/app_fn_081f7560.c` (C twin restored
  with fix).
- Rust mirrors: `decomp/src/rust/update_cached_byte_if_changed__0825ef5c.rs`,
  `decomp/src/rust/fn_081d7460.rs`,
  `decomp/src/rust/pack_frame_record__081f7560.rs`.
- Evidence: `decomp/cwork/oz/p1c/` (runner, accounts, gate
  and fn_diff logs, directed leg + pre/post logs,
  disassembly helper).

`decomp/ledger.json` untouched — standings integration is
a separate payload step. Nothing pulled: all three fixes
are proven by the full acceptance above.
