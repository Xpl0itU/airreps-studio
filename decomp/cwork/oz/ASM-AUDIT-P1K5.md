# ASM-AUDIT-P1K5 — static triple-source audit, OZ Phase 1-J5 Block-4 shard 5 (60 records)

Date: 2027-01-01. Auditor: OZ Phase 1-K5 worker (asm + blob leg). AUDIT ONLY — nothing fixed.

## Population

The 60 records gated in Phase 1-J5 (`decomp/cwork/oz/p1j5/ext-assignment-shard5.json`,
verdicts in RESULTS-OZ-P1J5.md: 49 gate-PASS, 11 gate-FAIL), audited at the
committed state of branch `oz-expansion` @ e1474b3d7 (the state P1-J5 gated).
Worktree note: no tracked deletions or modifications were present at audit
start (only untracked scratch directories, incl. sibling phases' work);
nothing needed restoring and nothing tracked was touched.

## Method

Replicates ASM-AUDIT-P1K.md / ASM-AUDIT-P1K2.md / ASM-AUDIT-P1K3.md /
ASM-AUDIT-P1K4.md exactly, including the compiled-blob sibcall leg for
both blobs:

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). All 60 spans
  swept to exactly their census size. Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  C twin and Rust port as cited per record in the P1-J5 fn_diff artefacts
  (`p1j5/fndiff-*.json` `record.c_src` / `record.rs_src`). Every record
  in this shard has both a C twin and a Rust port.
- Checklist per record: (a) every exit — return vs tail branch/call +
  target; (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried (incl. data-flow provenance
  of loaded/computed values); (e) direct callee set.
- Blob leg: each C twin and each Rust port compiled through fn_diff's own
  compile path (`compile_candidates`, gcc13@-Os for C) and the compiled
  blob's exit form recorded — specifically whether a blob exits by a tail
  branch to a callee with SP restored early (the compiled-sibcall class,
  invisible at source level). Every candidate from the last-branch
  classifier and from the any-path sweep (`sibscan.py`: any
  `pop {…, lr}` / SP-restore + `b.w` to a stock callee, on any path) was
  hand-verified; local in-blob branches and literal-pool bytes after a
  blob's final return are not sibcalls and were excluded by hand
  (false positives so excluded: 0x081e9ff8 C, both candidates — no
  SP-restore precedes them and the targets are in-blob / pool bytes).
- Joint-fail leg: for the 9 P1-J5 FAILs with joint_ab > 0, the fn_diff
  corpora a+b were re-run through the P1-J5 relocation setup
  (`joint_detail.py`) to name every joint-fail case with its detail
  string. All 9 records' P1-J5 tallies reproduced exactly
  (199 / 230 / 1 / 14 / 7 / 97 / 48 / 97 / 1).
- Git leg: `git log` on this branch (`main..HEAD`) and full history for
  the FAIL records' sources, byte-comparison against the Task PH fix
  commit for 0x0828f5bc, and `decomp/ledger.json` (§7).
- Extraction: `asm-audit-p1k5-scratch/audit_p1k2.py` (sweep + checklist,
  adapted from the P1-K4 script), `blob_p1k2.py` (C + Rust blob compile +
  exit form), `compare2.py` (numeric-normalised callee/pool comparison),
  `sibscan.py` (any-path sibcall sweep), `joint_detail.py`; per-record
  listings `dis_*.txt` / `blob_*.txt` / `rblob_*.txt`, machine checklist
  `checklist.json`, blob exits `blob.json`. Every FINDING below was
  hand-verified against the raw disassembly before being written down.
  One extraction-script defect was caught and corrected by hand: the
  sweep's conditional-tail classifier keys on `"." in mnemonic`, which
  also matches `b.w`; every branch it filed as a conditional tail in
  this shard is, on hand inspection of the bytes, an unconditional
  `b.w` following a `pop {…, lr}` — a plain tail exit. §8's exit forms
  are the hand-verified ones.

Runner-model fact used throughout (RESULTS-OZ-P1H, proven from the
bytes): the runner abstracts a call exit (BL/BLX) identically for stock
and candidate (modelled return), while a NON-call exit (a tail branch)
is NOT abstracted — the target body executes from the stock image with
SP at the value the branching code left. Two defect shapes follow:
a candidate that DROPS a stock tail call never executes a body stock
executes; a candidate whose compiled form SIBCALLS a call stock makes
by BL executes the real callee with SP restored to the record's entry
value, so any stack-passed argument the callee reads lands on
caller-leftover stack. Both shapes were invisible under the pre-repair
runner, which abstracted tail arrivals.

## Headline result

- Source level: 52 of 60 C twins and 51 of 60 Rust ports CLEAN. Callee
  sets and literal-pool constants match the asm in every record except
  the FINDING records of §2–§4 and the named non-findings of §5
  (three log-tag constants carried inside computed address expressions,
  four dropped stack-passed arguments at modelled calls).
- Eight source-level FINDING records, each against BOTH sources of its
  record, all of one shape — a stock tail exit dropped at the exit
  (checklist (a)): 0x082d0d90, 0x0835e2b0, 0x082d5f30, 0x082de568,
  0x08249c34, 0x081d4768, 0x08238dbc (§2.1–§2.7), plus 0x0821fd24,
  a gate-PASS record whose only exit is a tail call to the follow-on
  handler dispatch and whose drop is invisible on every gated case
  (§2.8). A ninth source-level finding is Rust-only and secondary:
  0x0828f5bc's port carries the wrong arg3 provenance on one path
  (§4) — the same record Task PH already fixed on the main line.
- Blob leg: 3 records carry a hand-verified compiled-sibcall exit that
  is a defect: 0x082609b8 in BOTH blobs (its record is source-CLEAN;
  the sibcall is the whole defect, §3) and 0x0828f5bc in the Rust blob
  only (§4), plus 0x081d4768 in both blobs riding on a record already
  convicted at source level (§4.3). Three further sibcall exits sit on
  gate-PASS / testability records and reproduce stock's own tail form
  (0x082096c0, 0x082d1e44, 0x08363000 — §5 note 2).
- Dispatch tables: none. No TBB and no TBH exists in any of the 60
  spans. Register-indirect transfers: five call sites in three
  records (0x0821fd24 `blx r6`; 0x08237ea0 `blx r2`, `blx r6`;
  0x08249c34 `blx r3` ×2), all CLEAN in both sources (§5 note 1).
  No register-indirect tail transfer exists in this shard.
- All 11 P1-J5 gate FAILs are addressed by the asm leg (§6): 7 are
  genuine shared source-level tail-drop defects (§2.1–§2.7), 1 is a
  compiled-sibcall defect in both blobs with source-CLEAN twins
  (0x082609b8, §3), 1 is a defect already fixed and proven on the
  main line whose fixed form is absent from this branch
  (0x0828f5bc, §4 — incorporation owed, NOT a new conviction), and
  2 are testability collapses with no asm-visible defect
  (0x082096c0, 0x082d1e44 — both confirmed as classified; the K4
  reclassification shape does not recur: each record's only tail
  exit is carried by both sources with matching arguments, §6).
  No FAIL in this shard is a formed-state artefact of the
  P1-K2/K3 shape.
- The nine "baseline no longer reproduces" records of RESULTS-OZ-P1J5
  split three ways, derived independently per record (§7): seven are
  the source-level tail-drop DEFECT class (0x082d0d90, 0x0835e2b0,
  0x082d5f30, 0x082de568, 0x08249c34, 0x081d4768, 0x08238dbc), one is
  the compiled-sibcall class (0x082609b8), and one is neither — it is
  the already-fixed-elsewhere record (0x0828f5bc). For the eight
  defect-class records: no source or ledger change on this branch
  touches them, the defects were present when their baselines were
  recorded, and every baseline is an fw-opt-route standing measured
  under the pre-repair tail-blind runner. Same answer as P1-K3 §7 /
  P1-K4 §7 for their sets, derived independently for shard 5.
  Formed-state artefact: none of the nine. Baseline staleness by
  source change: none of the nine.

## §2 — FINDING (a): stock tail exits dropped at the exit (C and Rust)

Common shape: stock restores its frame (`pop.w {…, lr}` or the
`pop {…, lr}` form), sets the tail callee's argument registers, and
exits `b.w <target>`. Both sources of each record render the path as
a plain return — in most cases returning the tail call's first
argument or the preceding call's result — and no `ext_<target>`
exists in either source's code. Under tail-exec the stock callee
body executes and its result (and writes) replace the returned
value; the candidates never call it. This is the original NX tail
class in the C twins, inherited identically by the ports.

### §2.1 0x082d0d90 — span 138 B — every exit tail-calls 0x82d0830

Stock's only exit serves all paths. The selector byte at a0 picks a
handler call (0x82cc082 / 0x83090a0 with offsets +0x324/+0x334,
+0x19C, +0x190, or the 0x8267dd4 log call — all reproduced verbatim
by both sources, including the counter stamp at pool 0x14242FCC);
every path then converges on `mov r0, r5` @0x082d0dd0 (r5 = a0),
`pop.w {r4, r5, r6, lr}` @0x082d0dd2 and exit `b.w 0x82d0830`
@0x082d0dd6, with r1 = a2 on the selector-0/1 paths and
r1 = pool 0x083306B4 on the log path, r2 = the counter, r3 = the
selector byte. 0x82d0830 is the neighbouring dispatch callee: it
branches on bytes at a0−8 / a0 and reads the length pair at a0−0x10.
**FINDING — C:** item (a). The twin ends each path with
`return a0;`. No `ext_082d0830` exists.
**FINDING — Rust:** item (a), same evidence; the port returns
`object`.
Gate signature fits exactly: every comparable case in both corpora
(199 joint) fails `r0 differs` for both legs — the stock return is
the tail callee's result, the candidates return a0. Gate comparable
collapses to 0/87 because the stock side tail-executes the callee
on every case.

### §2.2 0x0835e2b0 — span 50 B — sole exit tail-calls 0x834bbe0 with the register-block word

Stock is a chain of nine BL initialisation calls (all nine
reproduced verbatim, in order, by both sources), then
`ldr r3, [pc]` (pool 0x0402445C) @0x0835e2d6, `ldr r0, [r3, #0x10]`
@0x0835e2d8, `pop.w {r3, lr}` @0x0835e2da and exit
`b.w 0x834bbe0` @0x0835e2de. 0x834bbe0 is a ring-buffer push: it
reads the index byte at its pool base, stores the saved word at
table[idx*8] and r0 at table[idx*8]+4, and advances the index mod 8
(body verified from the bytes @0x0834bbe0–0x0834bc00).
**FINDING — C:** item (a). The twin ends
`return *(volatile uint32_t *)(0x0402445C + 16);` — it returns the
tail call's first argument as if it were the result and never
performs the push. No `ext_0834bbe0` exists.
**FINDING — Rust:** item (a), same evidence in
`init_chain__0835e2b0.rs`.
Gate signature fits exactly: all 97 joint cases fail
`memory writes differ (['win_14000000'])` for both legs — the tail
callee's table writes at 0x14xxxxxx happen in the stock runs; the
candidates never call it, so the writes never happen.

### §2.3 0x082d5f30 — span 88 B — main exit tail-calls 0x82d5efc

Stock: the pointer-chain clear through pool 0x0402445C (with the
0x8309150 call on the mismatch path), the MMIO halfword test at
0xB0010000+0x608 against 0x6004 (the beq path loops back through
0x8309970; the taken path runs 0x8309320 / 0x8308f30), the closing
call `bl 0x83091d0` @0x082d5f72 (all reproduced by both sources),
then `mov r0, r4` @0x082d5f70-order, `pop.w {r4, lr}` @0x082d5f78
and exit `b.w 0x82d5efc` @0x082d5f7c. 0x82d5efc is the sibling
finaliser: it merges two flag bits into byte [chain+8] and clears
two words at its pool base (body verified @0x082d5efc–0x082d5f2a).
**FINDING — C:** item (a). The twin ends `ext_083091d0(base, c1,
c2, hw); return base;`. No `ext_082d5efc` exists.
**FINDING — Rust:** item (a), same evidence.
Gate signature fits: 97 joint cases — 84 fail
`memory writes differ (['win_04000000'])` (the finaliser's pool-base
clears, in the 0x04xxxxxx window) and 13 fail `r0 differs`, both
legs throughout.

### §2.4 0x082de568 — span 114 B — sole exit tail-calls the log veneer 0x8309200

Stock: the 0x8308bd0 call (r0 = 9) and a long field-copy sequence
into the register blocks at pools 0x04297720 / 0x04297350 /
0x04025B98 (every load, store, bic mask and offset reproduced by
both sources — hand-verified), then `mov r0, r6` @0x082de5d0
(r6 = a0), `pop.w {r3, r4, r5, r6, r7, lr}` @0x082de5d2 and exit
`b.w 0x8309200` @0x082de5d6 — a tail call to the log veneer with
r0 = a0 and r1/r2/r3 left by the copy sequence.
**FINDING — C:** item (a). The twin ends `return a0;` after the
last store. No `ext_08309200` exists — the record's only log call
is absent from the twin entirely.
**FINDING — Rust:** item (a), same evidence; the port ends with
`rec`.
Gate signature fits with a named reason for its small size: the
tail target is a veneer, so on most cases the stock side's
tail execution through the real log body is non-comparable
(gate comparable 0/28, corpus b comparable 0/62); the single
comparable joint case (`arg1=0x3@300k`) fails `r0 differs` for
both legs — the log body's result replaces a0 in the stock runs.

### §2.5 0x08249c34 — span 96 B — change-path exit tail-calls 0x81e640c

Stock exits two ways. When the stored byte at pool 0x1423AE0E
equals the current byte, a plain return (`add sp, #0xc; pop
{r4, r5, pc}` @0x08249c90–92) of the log call's result — both
sources carry this path. On the change path, after the two
table-driven `blx r3` indirect calls and the `bl 0x825380c` call
(all reproduced, §5 note 1), stock stores the new byte, sets
r2 = 1, r0 = 0xF2EA, r1 = pool 0x1423AE0E (the pointer, loaded
@0x08249c7c), `pop.w {r4, r5, lr}` @0x08249c88 and exits
`b.w 0x81e640c` @0x08249c8c. 0x81e640c is a registration routine:
it builds a descriptor with 0x83062e0 and registers it through
0x81e7454 (body verified @0x081e640c–0x081e6430).
**FINDING — C:** item (a). The twin ends `return 0xF2EAu;` — it
returns the tail call's first argument and never performs the
registration. No `ext_081e640c` exists.
**FINDING — Rust:** item (a), same evidence.
Gate signature fits: all 14 joint cases fail `r0 differs` for
both legs; the named gate case is the steering case that sets
the stored byte (`steer-gscalar0x1423ae0e=1`), i.e. exactly a
change-path case. Secondary source note, item (d): stock also
passes a fifth, stack argument to the entry log call
(`str r3, [sp]` @0x08249c3c, the stored byte); both sources'
4-argument render drops it (§5 note 3).

### §2.6 0x081d4768 — span 88 B — out-of-range exit tail-calls the log veneer 0x8309e10

Stock exits two ways. In range ((a0 − 0x9C4) & 0xFFFF ≤ 0x79E):
the 0x81d4730 / 0x81d4bb8 / 0x81d1588 chain and the closing log
call `bl 0x8309260` @0x081d47b8, then `pop {r4, r5, pc}` — both
sources carry this path exactly. Out of range: r3 = a0,
r1 = pool 0x06007F36, r0 = pool 0x08339318, r2 = 1,
`pop.w {r4, r5, lr}` @0x081d4784 and exit `b.w 0x8309e10`
@0x081d4788 — a tail call to the second log veneer.
**FINDING — C:** item (a), the out-of-range exit only. The twin
renders it as `if (d > 0x79Eu) return 0x08339318u;` — it returns
the tail call's first argument as if it were the result. No
`ext_08309e10` exists.
**FINDING — Rust:** item (a), same evidence.
Gate signature fits: comparable collapses (gate 1/104; fn_diff
2/103 + 7/130) because nearly every corpus case sits outside the
in-range window [0x9C4, 0x1162] and the stock side tail-executes
the log body there; the 7 comparable joint cases all fail for
both legs (2× `memory writes differ (['win_00000000'])`,
3× `r0 differs`, 2× `r4 differs` — the log body's writes and
register footprint, which the candidates never produce).
Secondary source note, item (d): stock passes a fifth, stack
argument to the in-range log call (`str r5, [sp]` @0x081d47b2,
r5 = the 0x81d4bb8 result); both sources drop it (§5 note 3).
Both compiled blobs additionally sibcall that in-range log call
(§4.3) — a riding form, not the joint-fail cause: every joint
case is an out-of-range case, where the convicted exit is the
dropped 0x8309e10 tail.

### §2.7 0x08238dbc — span 206 B — linked-record exit tail-calls 0x81d7880

Stock: a long field-by-field record initialisation from the
source struct at a0 into the record at a1 (every store, the
0x3E8 multiply / udiv byte at +0xD3, and the conditional
0x81d7a14 call when word[a0+0x24] == 0 — all reproduced by both
sources), then, when word[a0+0x24] != 0: r1 = r4 + 0x10
(r4 = a1), r0 = word[a0+0x24] (loaded @0x08238e78),
`pop.w {r3, r4, r5, lr}` @0x08238e80 and exit `b.w 0x81d7880`
@0x08238e84. 0x81d7880 is a record copy/convert routine over the
a1+0x10 destination (body verified @0x081d7880 onwards). When
word[a0+0x24] == 0 the record returns by `pop {r3, r4, r5, pc}`
@0x08238e88 — both sources carry that path.
**FINDING — C:** item (a), the linked-record exit only. The twin
ends `return *(volatile uint32_t *)(a0 + 36);` — it returns the
tail call's first argument. No `ext_081d7880` exists.
**FINDING — Rust:** item (a), same evidence in
`init_record_from__08238dbc.rs`.
Gate signature fits: all 48 joint cases fail `r0 differs` for
both legs — the stock return is the copy routine's result, the
candidates return the link word itself.

### §2.8 0x0821fd24 — span 68 B — gate-PASS, latent: sole exit tail-calls 0x821fc88

Stock's only exit serves both loop-exit paths (the mode byte at
pool 0x14234754+0x3C masked with 6: nonzero → the +0x3C byte is
set to 4 and control falls to the exit; zero → the handler-table
walk with its `blx r6` indirect calls, §5 note 1, until the
counter reaches 0xA): `pop.w {r4, r5, r6, lr}` @0x0821fd60 and
exit `b.w 0x821fc88` @0x0821fd64, with the argument registers left
by the walk. 0x821fc88 is the follow-on handler dispatch: it
makes its own log call on the same 0x14234754 structure, then
dispatches through 0x821f998 / 0x821f9dc on the structure's state
bytes (body verified @0x0821fc88–0x0821fcb4).
**FINDING — C:** item (a). The twin reproduces the log call, the
mask, the state store and the table walk, and returns the
log/indirect result on both exit paths. No `ext_0821fc88`
exists; the follow-on dispatch is never performed.
**FINDING — Rust:** item (a), same evidence in
`call_table_handlers__0821fd24.rs`.
Why the gate passes (49-PASS side, named so the fix round does
not mistake this for a gate contradiction): gate 99/99,
fn_diff IDENTICAL, joint_ab 0 — on every gated case the tail
callee's execution leaves the compared state (return register
and compared windows) identical to the candidates' return of
the walk result. The callee's distinguishing work is its
dispatch calls into the 0x821f998 / 0x821f9dc chain, whose
effects the gated corpora do not reach a compared difference
on. On real hardware that dispatch runs on every call of this
record; in the candidates it never runs. Genuine defect,
gate-invisible on this shard's corpora — the same standing as
P1-K4 §2.11 (0x082de898), with a dispatch callee in place of the
zero-fill memset.

## §3 — Blob leg: 0x082609b8 — compiled-sibcall defect in BOTH blobs (source level CLEAN)

Source level CLEAN in both sources — hand-verified in full: the
entry log call (r0 = 0x08339008, r1 = 0x060BD4A9, r2 = 2,
r3 = the flag byte at pool 0x1423B45B), the flag test/set/clear
structure on a0 and the flag, both 0x81d6b70 calls with their
register arguments (2, 0/1, 2, flag), the −1 result on the
no-change paths, and the final log call's registers
(0x08339008, 0x060BD507, 3, flag3). Stock makes that final call
by BL: `bl 0x8309260` @0x082609e8, then `add sp, #0xc; pop
{r4, r5, pc}` @0x082609ec–ee.
Both compiled blobs exit it by sibling call: C blob
`pop.w {r4, r5, r6, lr}` then `b.w 0x8309260` @blob 0x082609f4;
Rust blob `ldr r8, [sp], #4; pop.w {r4, r5, r6, r7, lr}` then
`b.w 0x8309260` @rblob 0x08260a1c. 0x8309260 is a veneer
(`push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0}; bx ip`), so
the candidate executes the real log body behind it with SP
restored to the record's entry value. That body demonstrably
consumes the caller's stack frame: stock passes BOTH log calls
stack arguments — `str r0, [sp]` @0x082609bc (a0, before the
first call) and `strd r5, r0, [sp]` @0x082609dc (a0 and the
0x81d6b70/−1 result, before the final call) — and with the frame
torn down those reads land on caller-leftover stack.
Gate signature fits exactly: 230 joint cases, of which 223 are
candidate nonreturn faults for BOTH legs (Invalid instruction
×142, Unhandled CPU exception ×70, unmapped write ×5, did-not-
return ×5, unmapped read ×1), 3 are `r0 differs`, 3 are
`r4 differs` and 1 is a memory-writes case — the real log body
running on formed inputs from a torn-down frame. Gate
comparable collapses to 1/103 for the same reason (the gate
adjudicates the Rust leg; nearly every case faults or goes
non-comparable).
The one fn_diff DIVERGENT case (the special question): corpus b
case `b-arg2-21` (a2 = 21), c_status pass / r_status nonreturn
(fault: Unhandled CPU exception). It also reproduces at the
stock entry (P1-J5 diagnostic: identical DIVERGENT, joint_ab
230, with cave = stock entry). Mechanism: it is not a third
defect and not a C-vs-Rust source difference — the two sources
are identical in behaviour and both blobs sibcall. On this one
formed case the two blobs' tail executions of the log body
land differently: the C blob's execution returns with compared
state matching stock's modelled return (a pass), while the
Rust blob's execution — same body, different frame leftovers
and register state at the branch — raises the CPU exception.
Which side faults on a given case is a property of the torn-
down frame's contents, not of either source; on the other 229
joint cases both sides fail stock together. Secondary source
note, item (d): the two stack-passed log arguments above are
dropped by both sources (§5 note 3) — not the runner-visible
cause (a BL is modelled), but part of why the real body, once
executed by the sibcall, reads garbage: even the frame it
should have read was never written by the candidates.

## §4 — 0x0828f5bc — defect already fixed on the main line; on-branch sources are the pre-fix form (NOT a new conviction)

### §4.1 The record and its on-branch defect

Span 116 B, no tail exit in stock: exits are `pop {r4, r5, r6,
r7, pc}` (the a0 == 0 / early-out path @0x0828f5ce–d0 and the
fall-through at the same block). Stock's structure — the
0x828d860 call, the 0x81fc310 log call with its stack-passed
pair (`strd r4, r3, [sp]` @0x0828f5da), the byte-at-+0x29 == 1
gate, the (a1 − 0x60) ^ a2 halfword test with its 0x81fc7fc log
call, and the closing initialiser call `bl 0x828f5a4`
@0x0828f618 whose result stock TESTS afterwards
(`cmp r0, #0` @0x0828f61c; the +0x8E byte is stored only when
the result is 0 AND the +0x8C halfword was 0) — is reproduced
by the on-branch C twin exactly (the C twin is the gen_band sim
candidate of record). The on-branch Rust port differs from
stock in two ways, both on the +0x8C-halfword paths:

1. Compiled form: the port's source returns the initialiser's
   result directly on the already-nonzero path (`if init != 0 {
   return init; }`), and the compiled Rust blob exits that call
   by sibling call — `pop.w {r4, r5, r6, r7, lr}` /
   `b.w 0x828f5a4` @rblob 0x0828f636 (sibscan, hand-verified;
   the C blob exits BL + return). Under the runner the tail
   branch executes the real 0x828f5a4 body with entry SP where
   stock's BL is modelled, and the result stock tests is
   replaced by whatever that execution leaves.
2. Source level, item (d) provenance (secondary): on the
   zero-halfword path the port passes the initialiser an arg3
   carried over from before the `mov.w r3, #0x102` @0x0828f60c;
   stock's r3 at the call IS 0x102 (that instruction loads the
   value the record then stores at +0x8C, and r3 is untouched
   between it and the call). The C twin models 0x102. The
   divergence is unobservable under the call abstraction.

Gate signature fits: gate comparable 78/95, 1 failure
(`case all-one: r0 differs`), blocks 4/12, joint_ab 1 — the one
joint case is the all-one case, and Task PH's own commit
message records the same case from its investigation in the
same words (corpus-a all-one: stock/C 0x30002100 vs port
0x03fffff1).

### §4.2 Git evidence: which form each twin is in here

- Task PH commit **193fe2378** ("Task PH I1: fix fn_0828f5bc
  Rust port — keep 0828f5a4 a bl call (no exit tail branch),
  arg3=0x102 on zero-halfword path") touches exactly one file,
  `decomp/src/rust/fn_0828f5bc.rs`, and contains exactly the
  two repairs for the two defects above: an unconditional
  volatile re-read of the +140 halfword after the call (keeps
  the call out of tail position on every path) and
  `arg3 = 0x102;` on the zero-halfword path.
- 193fe2378 IS an ancestor of `origin/main` (whose head is
  3406f6f79, "Task PH: RESULTS-PH final report — f5bc
  fixed+landed, …") and is NOT an ancestor of `oz-expansion`
  (branch base f17cbfc17). Note for the reader: the LOCAL
  `main` ref in this worktree (a0f239b24) is stale and does
  not contain the fix; the comparison below is against
  `origin/main` and the commit itself, not the local ref.
- Byte comparison: the on-branch Rust port (md5
  7941ec106552380ab4296ae83b0afd74) differs from the PH-fixed
  file (md5 763cb2f07130c73803982b345861825c, identical in
  `origin/main` and at 193fe2378) by exactly the PH diff —
  the missing `arg3 = 0x102;` block and the missing re-read /
  restructured tail return. The on-branch port is the PRE-FIX
  form, verbatim.
- The on-branch C twin (md5 b39f8c3466981a8f7dfe3410b8f05817)
  is byte-identical to `origin/main`'s C twin. PH touched no
  C file; the C twin is in its fixed (and only) form here.
- PH's gate for the fixed form: IDENTICAL, 237 comparable
  (per the task record and RESULTS-PH on the main line).

Verdict: the P1-J5 FAIL is the pre-fix Rust form being gated
on a branch that does not contain the fix. The defect is real
in these bytes, already convicted, already fixed and already
proven elsewhere; what is owed is INCORPORATION of 193fe2378's
file into oz-expansion, not a new conviction and not a new
fix. This record must not be counted in the fix round's
conviction population. Secondary note, item (d): the
0x81fc310 log call's stack-passed pair is dropped by both
sources here AND in the fixed form (PH did not touch it;
§5 note 3) — a standing note for a future round, not part of
the PH fix's scope.

### §4.3 Riding sibcall on a convicted record

0x081d4768: both compiled blobs sibcall the in-range final log
call 0x8309260 (C blob `pop.w {r4, r5, r6, lr}`, `b.w
0x8309260` @blob 0x081d47aa; Rust blob likewise @rblob
0x081d47d2), where stock uses BL + return. Noted, not the
joint-fail cause of its record: every one of the 7 joint cases
is an out-of-range case convicted on the dropped 0x8309e10
tail (§2.6), and fn_diff divergent is 0 for the record.

## §5 — Notes (CLEAN, flagged as required)

### Note 1. Register-indirect calls — 0x0821fd24 (`blx r6`), 0x08237ea0 (`blx r2`, `blx r6`), 0x08249c34 (`blx r3` ×2) — CLEAN both

0x0821fd24's `blx r6` @0x0821fd54 calls successive entries of
the handler table at pool 0x14234754+0x14 with r0 = 3, r1 = 0,
r2 = 0, r3 = 0; both sources render it as a function-pointer
call through the loaded entry with those arguments.
0x08237ea0 carries `blx r2` @0x08237ee8 and `blx r6`
@0x08237f38, targets loaded from its callback structure; both
sources render the same indirect calls (the Rust port through
a transmuted handler type). 0x08249c34's two `blx r3` calls
(@0x08249c60, @0x08249c72) take r3 = word[entry+4] from the
table at pool 0x1423AE10 indexed by the stored / current byte;
hand-verified argument provenance: at the first call r2 still
holds the stored byte (loaded @0x08249c4a for the compare) and
r1 the log tag 0x060A4902 — both sources pass exactly
(0/1, 0x060A4902, stored-byte, fp). These are the shard's only
register-indirect transfers; there is no register-indirect
tail transfer in the shard. CLEAN in both sources throughout.

### Note 2. Sibcall-shaped blob exits on non-defect records

Hand-verified real sibcall exits (SP restored, `pop {…, lr}`,
`b.w` to a callee) that are NOT findings, each named so the
closing accounting can see the full population — in each case
stock itself tail-calls the same target on the corresponding
path and the sources carry the call in return form with
matching arguments, so the compiled form matches stock's form:

- 0x082096c0, both blobs → 0x8309260: stock's nonzero-result
  exit is `pop.w {r4, lr}` @0x082096d8, `b.w 0x8309260`
  @0x082096e2 (r1 = pool 0x0606BA49, r2 = 1, r3 = the
  0x8274d3c result); both sources end
  `return ext_08309260(0x08338CA4, 0x0606BA49, 1, result)`.
- 0x082d1e44, both blobs → 0x8309de0: stock's closing exit is
  `pop.w {r3, r4, r5, r6, r7, lr}` @0x082d1ebe, `b.w 0x8309de0`
  @0x082d1ec2 (r0 = dst+0x1A, r1 = a0 + halfword[a0] +
  byte[vp+10], r2 = a2, r3 = a3); both sources end
  `return ext_08309de0(dst + 0x1A, h0 + a0 + byte[vp+10], a2,
  a3)` — argument for argument.
- 0x08363000, both blobs → 0x8342ba0: stock's closing exit is
  `pop.w {r4, r5, lr}` @0x083630dc, `b.w 0x8342ba0`
  @0x083630e0 (r0 = a0+0x150, r1 = a1+0x150, r2 = 6,
  r3 = −1); both sources end `return ext_08342ba0(a0 + 0x150,
  a1 + 0x150, 6, 0xFFFFFFFF)`.

### Note 3. Stack-passed arguments dropped at modelled calls (source notes, not gate causes)

Named here so the closing accounting can see the full
population; in each case the runner models the BL, so the drop
is invisible to every gate, and in each case the fix round for
the record's primary defect should restore the argument with
it: 0x082609b8 (a0 to the first log call; a0 + result pair to
the final log call, §3), 0x08249c34 (stored byte to the entry
log call, §2.5), 0x081d4768 (the 0x81d4bb8 result to the
in-range log call, §2.6), 0x0828f5bc (the a2 + byte pair to
the 0x81fc310 log call, §4.2 — present in the PH-fixed form
too, outside that fix's scope).

### Note 4. Log-tag constants carried inside computed expressions

The compare leg's three pool misses are all this shape, none
is a dropped constant: 0x08233944 (both sources,
`miss_pool 0x8314b42`) and 0x081d4768 (both sources,
`miss_pool 0x6007f36`) are log-tag words carried inside the
sources' computed log-address expressions and present in the
call arguments; 0x0826ef6c (Rust only, `miss_pool
0x20060000`) is a packed log-level/tag word the port builds
arithmetically. CLEAN in both sources.

## §6 — The 11 P1-J5 gate FAILs: asm-leg explanation

Joint-fail cases below are from the re-run of fn_diff corpora
a+b through the P1-J5 relocation setup (`joint_detail.py`);
all 9 re-run records' P1-J5 tallies reproduced exactly.

| Record | P1-J5 class | Asm-explained? | Mechanism |
|---|---|---|---|
| 0x082d0d90 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.1): stock's only exit tail-calls 0x82d0830 (r0 = a0, r1 = a2 or the log pool, r2 = counter, r3 = selector byte) on every path; both sources return a0. All 199 joint cases fail `r0 differs`, both legs |
| 0x082609b8 | C defect | YES — reclassified as compiled-form defect | Source level CLEAN in both; BOTH compiled blobs sibcall the final log call 0x8309260 (veneer to the real log body) where stock uses BL + return (§3). 230 joint cases: 223 candidate nonreturn faults both legs, 3 `r0 differs`, 3 `r4 differs`, 1 memory-writes. The single fn_diff divergent case is corpus b `b-arg2-21`: c pass / r nonreturn — the two blobs' tail executions of the same log body land differently on that formed case (§3). Secondary: both log calls' stack arguments dropped in both sources (note, §5 note 3) |
| 0x0828f5bc | C defect | YES — reclassified: already fixed elsewhere, incorporation owed | On-branch Rust port is the PRE-FIX form, byte-compared (§4.2): it sibcalls the initialiser 0x828f5a4 in its compiled form on the already-nonzero path where stock BLs and tests the result, and carries the wrong arg3 provenance on the zero-halfword path. Task PH commit 193fe2378 (on origin/main, NOT an ancestor of oz-expansion) fixes exactly these two defects in exactly this file and gates IDENTICAL 237 there; the on-branch C twin is byte-identical to origin/main's. Gate failure is the all-one case (1 joint, `r0 differs`), the case PH's commit message names. NOT a new conviction |
| 0x08249c34 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.5): the change-path exit tail call to 0x81e640c (r0 = 0xF2EA, r1 = pool 0x1423AE0E, r2 = 1) is rendered as `return 0xF2EA;`; the equal-byte return path is carried. All 14 joint cases fail `r0 differs`, both legs; the gate case is the steering case setting the stored byte. Secondary: entry log call's stack argument dropped (note, §5 note 3) |
| 0x081d4768 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.6): the out-of-range exit tail call to the log veneer 0x8309e10 (r0 = 0x08339318, r1 = 0x06007F36, r2 = 1, r3 = a0) is rendered as `return 0x08339318u;`; the in-range path is carried exactly. 7 joint cases (2 memory-writes, 3 `r0 differs`, 2 `r4 differs`), both legs; comparable collapses because nearly all cases take the tail path. Secondary: in-range log call's stack argument dropped (note); riding blob sibcall of that log call (§4.3) |
| 0x0835e2b0 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.2): stock's sole exit tail-calls the ring-buffer push 0x834bbe0 with r0 = word[0x0402445C+0x10]; both sources return that word and never push. All 97 joint cases fail `memory writes differ (['win_14000000'])`, both legs |
| 0x08238dbc | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.7): the linked-record exit tail call to the copy routine 0x81d7880 (r0 = word[a0+0x24], r1 = a1+0x10) is rendered as a return of the link word; the unlinked return path is carried. All 48 joint cases fail `r0 differs`, both legs |
| 0x082d5f30 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.3): the main-exit tail call to the finaliser 0x82d5efc (r0 = base) after the closing 0x83091d0 call is dropped. 97 joint cases: 84 `memory writes differ (['win_04000000'])`, 13 `r0 differs`, both legs |
| 0x082de568 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.4): stock's sole exit tail-calls the log veneer 0x8309200 (r0 = a0); both sources return a0 and contain no log call at all. Comparable collapses (gate 0/28) because the stock side tail-executes the log body; the 1 comparable joint case (`arg1=0x3@300k`) fails `r0 differs`, both legs |
| 0x082096c0 | testability | YES — class stands, no defect | Sources CLEAN vs asm (both callees, all 4 pool constants, and the tail exit carried in return form with matching arguments — §5 note 2); both blobs' sibcall of the log veneer reproduces stock's own tail form. 0 failures, 0 divergent, joint_ab 0. The single lost comparable and block at the cave (103/104, blocks 2/3) are the stock tail-exec path itself: at cave geometry one formed case's stock-side execution through the real log body goes non-comparable — a coverage property of a record whose exit is a veneer tail, not a semantic difference. P1-J5's testability class confirmed; the K4 reclassification shape (a second, dropped tail on the failing path) does not occur — this record has exactly one tail exit and both sources carry it |
| 0x082d1e44 | testability | YES — class stands, no defect | Sources CLEAN vs asm (both 0x8309de0 calls in body position and the closing tail carried in return form, arguments verified value for value — §5 note 2); both blobs' sibcall of 0x8309de0 reproduces stock's own tail form. 0 failures, 0 divergent, joint_ab 0, full blocks 3/3. Formed comparable collapses at the cave (6 of baseline 31) because the stock side tail-executes the 0x8309de0 copy body on formed pointers whose cave-geometry outcomes go non-comparable — a coverage property of the record's tail form, not a semantic one. P1-J5's testability class confirmed; no dropped tail exists on any path (the K4 0x081d4440 shape — one tail carried, one dropped — was checked for explicitly and is absent) |

## §7 — Git leg: the nine baseline-regression records, per record

Question: did these records' sources, or their shared helpers /
callees, change on this branch since their ledger baselines were
recorded — and were the baselines measured under the pre-repair
tail-blind runner? Answer for eight of the nine: **no source
change, baselines under the pre-repair runner** — the ninth
(0x0828f5bc) is answered separately in §4.2 (its fix exists, on
another line; nothing about its on-branch sources changed here
either).

- Branch commits (`main..HEAD` on `oz-expansion`, merge-base =
  local main a0f239b24; branch base f17cbfc17) touching any of
  the 18 source files of 0x082d0d90 / 0x082609b8 / 0x0828f5bc /
  0x08249c34 / 0x081d4768 / 0x0835e2b0 / 0x08238dbc / 0x082d5f30 /
  0x082de568: **none**. Branch commits touching
  `decomp/ledger.json`: **none**. (The same holds for the two
  testability records' and 0x0821fd24's Rust ports, checked the
  same way: none.)
- Last change per source (full history): the C twins of eight
  records live in the untracked `decomp/cwork/lz/csrc/` tree
  (Task IJ2/IJ3/IJ4 readability rewrites of 2026-12-27/28 per
  their own headers, predating every baseline); the ninth,
  0x0828f5bc's C twin, is the gen_band sim candidate of record
  (§4). Rust ports — in each case a baseline-era task of
  2026-12-28: 0x082d0d90 Task IV5 (df79475bb), 0x0835e2b0
  Task IV3 (32ef688b3), 0x082d5f30 Task JD (1bedd4ee0),
  0x082de568 Task IR6 (f2ce1d806), 0x08249c34 Task JD
  (1bedd4ee0), 0x081d4768 Task IR7 (2833f55fb), 0x08238dbc
  Task IV4 (73b866361), 0x082609b8 Task IV3 (c032b8b5a).
  Nothing has touched any of the 18 files since its baseline
  was recorded. (Same for the non-regression records checked:
  0x0821fd24 Task IV3, 98ff2bc2a; 0x082096c0 Task IV,
  666325ec2; 0x082d1e44 Task IV2, f2715ceba — all 2026-12-28,
  no branch commits.)
- Ledger baselines (the exact-hold references for this shard),
  all fw-opt-route standings (fw_opt_driver_rs.py) recorded
  2026-12-28/29: 0x082d0d90 Task IV5, 87 comparable / 0
  failures / blocks 15/15; 0x082609b8 Task IV3, 103/0/8/8;
  0x0828f5bc Task NC2-C (2026-12-29), 95/0/12/12; 0x081d4768
  Task IR7, 104/0/3/3; 0x0835e2b0 Task IV3, 35/0/1/1;
  0x08238dbc Task IV4, 21/0/5/5; 0x082de568 Task IR6,
  28/0/1/1; 0x08249c34 and 0x082d5f30 Task JD restatements of
  the same vintage. Every one predates the runner repairs
  (Task OS tail-exec, formed-state modelling).
- Callees / shared helpers: the gate and fn_diff legs execute
  the STOCK bytes for every callee; a callee's candidate source
  cannot affect these records' verdicts (the P1-K3 §7 argument,
  unchanged). The branch's source-changing commits (P1-G / P1-L
  series / P2 fix commits) touch other records' files —
  verified for the 18 files above.

Verdict on the class, per record: **shared source-level
tail-drop defect** for the seven (0x082d0d90, 0x0835e2b0,
0x082d5f30, 0x082de568, 0x08249c34, 0x081d4768, 0x08238dbc —
§2.1–§2.7); **compiled-sibcall** for 0x082609b8 (§3);
**already fixed elsewhere, incorporation owed** for
0x0828f5bc (§4); **formed-state artefact for none**;
**baseline staleness by source change for none**. The eight
defect-class records' defects were present in the sources
(and, for 0x082609b8, in the compiled forms those sources
produce under the standing recipes) when their baselines were
recorded. What changed between the baseline runs and P1-J5 is
the runner, not the sources: every baseline is an
fw-opt-route standing measured under the pre-repair runner,
which abstracted tail arrivals; under the repaired runner all
eight fail exactly where the asm leg says they should.

## §8 — Per-record verdicts

Exit form is the stock exit; callees/pools are distinct counts
checked against both sources (all matched except as noted in
§2, §4 and §5). Blob exit is the compiled blob's exit form
(fn_diff compile path), C and Rust columns separately;
"sibcall" entries are the hand-verified exits of §3–§5.

| # | Record | Span B | Exit form (stock) | Callees | Pools | C | Rust | Blob exit (C) | Blob exit (Rust) |
|---|--------|-------:|-------------------|--------:|------:|---|------|---------------|---------------|
| 1 | 0x0829fe1c | 64 | pop {r3, r4, r5, pc} | 4 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 2 | 0x082d0d90 | 138 | tail b.w #0x82d0830 | 5 | 5 | FINDING | FINDING | BL + return | BL + return |
| 3 | 0x082e8370 | 176 | pop {r3, r4, r5, r6, r7, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 4 | 0x0828dbe8 | 78 | pop {r4, r5, pc} | 5 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 5 | 0x0828dc48 | 84 | pop {r4, r5, pc} | 5 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 6 | 0x082609b8 | 70 | pop {r4, r5, pc} | 3 | 5 | CLEAN | CLEAN | sibcall `b.w 0x8309260` | sibcall `b.w 0x8309260` |
| 7 | 0x082e4570 | 322 | pop.w {r4, r5, r6, r7, r8, sb, pc} | 9 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 8 | 0x0828d6b4 | 82 | pop {r4, r5, r6, pc} | 5 | 6 | CLEAN | CLEAN | BL + return | BL + return |
| 9 | 0x08288e00 | 64 | pop {r4, r5, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 10 | 0x08245aa4 | 106 | pop {r4, r5, r6, pc} | 3 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 11 | 0x0827923c | 56 | pop {r3, r4, r5, pc} | 3 | 6 | CLEAN | CLEAN | BL + return | BL + return |
| 12 | 0x0835b994 | 118 | pop {r3, r4, r5, r6, r7, pc} | 6 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 13 | 0x0829ed10 | 88 | pop {r4, r5, r6, pc} | 5 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 14 | 0x0820e544 | 56 | pop {r3, r4, r5, pc} | 1 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 15 | 0x082fcedc | 70 | pop.w {r4, r5, r6, r7, r8, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 16 | 0x08245a30 | 106 | pop {r4, r5, r6, pc} | 3 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 17 | 0x0828e364 | 38 | pop {r4, pc} | 1 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 18 | 0x0828e3a0 | 38 | pop {r4, pc} | 1 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 19 | 0x0820e358 | 96 | pop {r4, r5, r6, pc} | 5 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 20 | 0x0828e460 | 86 | pop {r4, pc} | 3 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 21 | 0x0828f5bc | 116 | pop {r4, r5, r6, r7, pc} | 4 | 3 | CLEAN | FINDING (§4.1 secondary) | BL + return | sibcall `b.w 0x828f5a4` |
| 22 | 0x082096c0 | 40 | pop {r4, pc}; tail b.w #0x8309260 | 2 | 4 | CLEAN | CLEAN | sibcall `b.w 0x8309260` (stock form) | sibcall `b.w 0x8309260` (stock form) |
| 23 | 0x081d895c | 228 | pop {r4, r5, r6, pc} | 10 | 17 | CLEAN | CLEAN | BL + return | BL + return |
| 24 | 0x0821fd24 | 68 | tail b.w #0x821fc88 | 1 | 3 | FINDING | FINDING | BL + return | BL + return |
| 25 | 0x082b8adc | 216 | pop.w {r4, r5, r6, r7, r8, sb, sl, pc} | 8 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 26 | 0x082f7db4 | 104 | pop {r4, r5, r6, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 27 | 0x08355554 | 100 | pop {r3, r4, r5, r6, r7, pc} | 5 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 28 | 0x0820c2ec | 92 | pop {r4, r5, r6, r7, pc} | 4 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 29 | 0x082ce82c | 202 | pop {r4, r5, r6, pc} | 12 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 30 | 0x08237ea0 | 162 | pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc} | 5 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 31 | 0x0828f258 | 38 | pop {r4, pc} | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 32 | 0x08245b18 | 114 | pop {r3, r4, r5, r6, r7, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 33 | 0x083638dc | 202 | bx lr | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 34 | 0x082a5d48 | 96 | pop {r4, r5, r6, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 35 | 0x082ec2de | 124 | pop {r4, pc} | 1 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 36 | 0x08233944 | 110 | pop {r4, r5, r6, pc} | 6 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 37 | 0x08363000 | 228 | tail b.w #0x8342ba0 | 5 | 2 | CLEAN | CLEAN | sibcall `b.w 0x8342ba0` (stock form) | sibcall `b.w 0x8342ba0` (stock form) |
| 38 | 0x08212e28 | 54 | pop {r4, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 39 | 0x082d1e44 | 132 | pop {r3, r4, r5, r6, r7, pc}; tail b.w #0x8309de0 | 2 | 1 | CLEAN | CLEAN | sibcall `b.w 0x8309de0` (stock form) | sibcall `b.w 0x8309de0` (stock form) |
| 40 | 0x081e9ff8 | 66 | pop {r4, r5, r6, pc} | 3 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 41 | 0x082edcaa | 98 | pop {r3, r4, r5, r6, r7, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 42 | 0x08249c34 | 96 | pop {r4, r5, pc}; tail b.w #0x81e640c | 2 | 6 | FINDING | FINDING | BL + return | BL + return |
| 43 | 0x0826f5b0 | 40 | ldr pc, [sp], #4 | 1 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 44 | 0x082c7ce8 | 160 | pop {r4, r5, r6, pc} | 9 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 45 | 0x081d4768 | 88 | pop {r4, r5, pc}; tail b.w #0x8309e10 | 4 | 4 | FINDING | FINDING | sibcall `b.w 0x8309260` | sibcall `b.w 0x8309260` |
| 46 | 0x082e5e74 | 120 | pop {r4, r5, r6, r7, pc} | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 47 | 0x08288ee0 | 52 | pop {r4, r5, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 48 | 0x08283940 | 114 | pop {r4, r5, r6, pc} | 4 | 8 | CLEAN | CLEAN | BL + return | BL + return |
| 49 | 0x0835e2b0 | 50 | tail b.w #0x834bbe0 | 9 | 1 | FINDING | FINDING | BL + return | BL + return |
| 50 | 0x08238dbc | 206 | pop {r3, r4, r5, pc}; tail b.w #0x81d7880 | 1 | 1 | FINDING | FINDING | BL + return | BL + return |
| 51 | 0x082c84b0 | 68 | pop {r4, pc} | 4 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 52 | 0x082b109c | 86 | pop {r4, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 53 | 0x082a026c | 92 | pop {r3, r4, r5, r6, r7, pc} | 6 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 54 | 0x082d5f30 | 88 | tail b.w #0x82d5efc | 5 | 2 | FINDING | FINDING | BL + return | BL + return |
| 55 | 0x082de568 | 114 | tail b.w #0x8309200 | 1 | 3 | FINDING | FINDING | BL + return | BL + return |
| 56 | 0x0836382c | 170 | bx lr | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 57 | 0x081f9894 | 68 | pop {r4, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 58 | 0x0826ef6c | 144 | pop.w {r4, r5, r6, r7, r8, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 59 | 0x0828b590 | 96 | pop {r4, r5, r6, pc} | 5 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 60 | 0x08288f1c | 70 | pop {r3, r4, r5, pc} | 2 | 4 | CLEAN | CLEAN | BL + return | BL + return |

Counts: source verdicts — C: 52 CLEAN, 8 FINDING (0x082d0d90,
0x0835e2b0, 0x082d5f30, 0x082de568, 0x08249c34, 0x081d4768,
0x08238dbc, 0x0821fd24) of 60; Rust: 51 CLEAN, 9 FINDING (the
same eight records, plus 0x0828f5bc for the secondary arg3
provenance of §4.1 — its primary defect is compiled-form) of
60. Blob leg: 3 records carry a hand-verified sibcall exit
that is a defect — 0x082609b8 in both blobs (§3), 0x0828f5bc
in the Rust blob only (§4), 0x081d4768 in both blobs riding on
its §2.6 source conviction (§4.3) — and 3 records carry
sibcall exits that reproduce stock's own tail form and are
not defects (0x082096c0, 0x082d1e44, 0x08363000, both blobs —
§5 note 2). The remaining 54 records' blobs exit BL + return
in both sources on every path the sweep could verify. No
dispatch table exists in any of the 60 spans; five
register-indirect call sites exist in three records
(0x0821fd24 ×1, 0x08237ea0 ×2, 0x08249c34 ×2), all CLEAN in
both sources (§5 note 1); no register-indirect tail transfer
exists in the shard. Every
direct callee set and every literal-pool constant matched in
both sources except as noted in §2, §4 and §5 note 4.
