# ASM-AUDIT-P1K3 — static triple-source audit, OZ Phase 1-J3 Block-4 shard 3 (60 records)

Date: 2027-01-01. Auditor: OZ Phase 1-K3 worker (asm + blob leg). AUDIT ONLY — nothing fixed.

## Population

The 60 records gated in Phase 1-J3 (`decomp/cwork/oz/p1j3/ext-assignment-shard3.json`,
verdicts in RESULTS-OZ-P1J3.md: 48 gate-PASS, 12 gate-FAIL), audited at the
committed state of branch `oz-expansion` @ 95601c747 (the state P1-J3 gated).
Worktree note: no tracked deletions or modifications were present at audit
start (only untracked scratch directories, incl. sibling phases' work);
nothing needed restoring and nothing tracked was touched.

## Method

Replicates ASM-AUDIT-P1K.md / ASM-AUDIT-P1K2.md exactly, including the
compiled-blob sibcall leg for both blobs:

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). All 60 spans
  swept to exactly their census size. Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  C twin and Rust port as cited per record in the P1-J3 fn_diff artefacts
  (`p1j3/fndiff-*.json` `record.c_src` / `record.rs_src`). 0x081de474 has
  no C twin: its ledger standing form is the Rust port itself
  (C-semantic via Rust, Task IV6), so it carries a Rust verdict only.
- Checklist per record: (a) every exit — return vs tail branch/call +
  target; (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried; (e) direct callee set.
- Blob leg: each C twin and each Rust port compiled through fn_diff's own
  compile path (`compile_candidates`, gcc13@-Os for C) and the compiled
  blob's exit form recorded — specifically whether a blob exits by a tail
  branch to a callee with SP restored early (the compiled-sibcall class,
  invisible at source level). The K2 last-branch classifier alone is not
  sufficient evidence: every candidate was hand-verified, and a second
  sweep searched every blob for the `pop {…, lr}` + `b.w` pattern on any
  path (this found three sibcalls the last-branch classifier had masked
  behind literal-pool bytes: 0x081cae68 C, 0x082883bc C, and the mid-blob
  sibcalls of 0x08220810 / 0x0825c210 / 0x083639ac). Literal-pool bytes
  after a blob's final return are not code and were excluded by hand
  wherever a candidate branch fell in that region.
- Joint-fail leg: for the 7 P1-J3 FAILs with joint_ab > 0 the fn_diff
  corpora a+b were re-run through the P1-J3 relocation setup
  (`joint_detail.py`) to name every joint-fail case with its detail
  string. All seven records' P1-J3 tallies reproduced exactly
  (4 / 97 / 94 / 212 / 14 / 13 / 2).
- Git leg: `git log` on this branch (`main..HEAD`) and full history for
  the four baseline-regression records' sources, their callees' sources,
  and `decomp/ledger.json` (§7).
- Extraction: `asm-audit-p1k3-scratch/audit_p1k2.py` (sweep + checklist,
  adapted from the P1-K2 script), `blob_p1k2.py` (C + Rust blob compile +
  exit form), `compare2.py` (numeric-normalised callee/pool comparison),
  `joint_detail.py`; per-record listings `dis_*.txt` / `blob_*.txt` /
  `rblob_*.txt`, machine checklist `checklist.json`, blob exits
  `blob.json`. Every FINDING below was hand-verified against the raw
  disassembly before being written down.

## Headline result

- Source level: 56 of 59 C twins and 57 of 60 Rust ports CLEAN. Callee
  sets and literal-pool constants match the asm in every record except
  the three FINDING records of §2–§3 and the named non-findings of §5
  (TBB/TBH table words, a span-truncated dispatcher, one constant the
  comparison regex missed but the source carries verbatim).
- Three source-level FINDINGs, each against BOTH sources of its record:
  0x081ce548 and 0x081cef04 drop the stock tail call at the exit
  (checklist (a), §2); 0x0824511c substitutes a private static frame for
  the caller-stack bytes stock reads (checklist (d)-provenance, §3).
- Blob leg: 10 records carry a compiled-sibcall exit in at least one
  blob. Three are defects that explain gate FAILs (§4): 0x083639ac in
  BOTH blobs, 0x081cae68 and 0x082883bc in the C blob only. The other
  seven records' sibcalls either reproduce stock's own tail form
  (0x081cbf6c, 0x081de474, 0x08299468, 0x0821e90c) or sit on gate-PASS /
  non-divergent records (0x08220810, 0x0825c210, 0x0824511c Rust —
  §5 notes).
- Dispatch tables: one TBB (0x081cea64, 4 byte entries, CLEAN in both
  sources) and one TBH (0x082115cc, 28 halfword entries, inside a census
  span that truncates the record, §5 note 3). One register-indirect call
  (0x081cd3e4 `blx r3`, a cbz-guarded table callback, CLEAN in both).
  No other table or register-indirect branch/call exists in any span.
- All 12 P1-J3 gate FAILs are addressed by the asm leg (§6): 6 are
  genuine defects (3 source-level shared, 1 compiled-sibcall shared,
  2 C-blob-only sibcalls), 2 are formed-state/stock-side artefacts with
  no asm-visible defect (0x0827eeb0, 0x083616c0 — the P1-K2 artefact
  shape, confirmed), and 4 are coverage/testability collapses with no
  failures and no divergence anywhere (0x081de474, 0x0825c210,
  0x0821e90c, 0x08299468), of which only 0x0825c210 carries two
  candidate nonreturn-fault cases the asm leg does not explain (§6).
- The four "baseline no longer reproduces" records are a DEFECT class,
  not a baseline-staleness class: no source or ledger change on this
  branch touches them (§7); three carry source-level defects that were
  present when their baselines were recorded, and the fourth
  (0x083639ac) is the compiled-sibcall class in both blobs. The
  baselines were measured under the pre-repair runner (tail arrivals
  abstracted, caller-stack bytes unmodelled); the runner repairs since
  (Task OS tail-exec, formed-state/RAM modelling) are what surfaced
  them.

## §2 — FINDING (a): 0x081ce548 and 0x081cef04 (C and Rust) — stock tail call dropped at the exit

### 0x081ce548 — span 124 B

Stock exit is a tail call, not a return: after the register-file writes
to 0xA00D0000 / 0xA2060000 (all reproduced verbatim by both sources,
slot by slot), stock runs `pop.w {r3, lr}` @0x081ce5b8, sets
r1 = 0x64, r0 = 0xFF, and exits `b.w 0x8309b20` @0x081ce5c0 — a tail
call to the log veneer with those arguments.
**FINDING — C:** item (a). The twin performs every write, sets
r1 = 0x64 and r0 = 0xFF, and then simply `return r0;`. No
`ext_08309b20` exists in the source; the tail call is rendered as a
plain return and the callee never executes.
**FINDING — Rust:** item (a), same evidence. The port ends with the
literal `0x000000FF` as its return value; no call to 0x08309b20.
Neither compiled blob sibcalls (both exit BL + return), so the defect
is purely source-level — the original NX tail class in the C twin,
inherited identically by the port.
Gate signature fits exactly: the one comparable corpus-a case
(all-zero) fails `r7 differs` for both legs — under tail-exec the
stock veneer executes and clobbers r7, the candidates never call it;
the corpus-b joint cases fail `r0 differs` (the veneer's result
replaces 0xFF as the return value).

### 0x081cef04 — span 36 B

Stock: `bl 0x082665c0` (r0 = a2, r1 = 0, r2 = 0x10), then the argument
set r0 = a0, r1 = a1, r2 = a2, r3 = word[0x142094D0] (pool
@0x081cef28), `pop.w {r4, r5, r6, lr}` @0x081cef20, and exit
`b.w 0x81ceea4` @0x081cef24 — a tail call into the shared tail block
inside the neighbouring record 0x081cee80's span.
**FINDING — C:** item (a). The twin reproduces the call, loads
r3 = 0x142094D0 and dereferences it, restores its frame — and returns
r0 (= a0). No `ext_081ceea4` exists; the tail call is dropped.
**FINDING — Rust:** item (a), same evidence. The port even performs
the pool dereference (`let _ = read_word(0x142094D0);`) and then
returns `a0` — the tail call's argument setup with the call itself
missing.
Neither blob sibcalls. Gate signature fits: every comparable case in
both corpora fails `r0 differs` for both legs (94 joint cases) — the
stock return value is the tail callee's result, the candidates return
a0. P1-J3's standing-route diagnostic at the stock entry reproduces
the identical failure, as the asm leg predicts for a source defect.

## §3 — FINDING (d): 0x0824511c (C and Rust) — caller-stack bytes read from a private static frame

Span 106 B. Stock pushes {r0, r1, r4, lr} and reads three caller
stack-passed bytes at [sp, #0x10] / [sp, #0x14] / [sp, #0x18]
(@0x0824511e, @0x0824514c, @0x08245158 — i.e. the caller's own stack
slots above the saved registers), clamps them (≤3 / ≤0x1F / ≤7),
packs them with the four register arguments into two bytes stored at
[sp] / [sp, #4], and makes two true BL calls to 0x08247060
(tags 0x53 / 0x54, r1 = sp / sp+4, r2 = 1, r3 = second packed byte),
exiting `pop {r4, pc}`. The packing arithmetic matches both sources
exactly, field by field.
**FINDING — C:** the twin reads the three bytes from a
function-local `static volatile uint8_t _frame[2048]` at offsets
1024 / 1028 / 1032 — beyond its own zeroing loop, so they are
permanently zero — instead of from the caller's stack. The two
packed bytes therefore always pack zero stack fields, whatever the
caller passed. The data-flow provenance of checklist (d) is wrong:
the values stock loads through sp-relative addresses are sourced
from a private BSS frame.
**FINDING — Rust:** same evidence. The port keeps a
`static mut FRAME: [u32; 512]` and reads STACK_OFF_1024/1028/1032
from it (its own header documents the retention as deliberate,
inherited from the C twin's shape).
Compiled forms: the C blob exits BL + return (no sibcall); the Rust
blob sibcalls the final `return ext_08247060(...)` — an additional
compiled-form divergence, but not the joint-fail cause, since the C
leg fails identically without it. Gate signature fits the frame
defect: every comparable case in both corpora (97 joint cases) fails
`r0 differs` for both legs — the formed cases poke the caller's
stack bytes, stock packs the poked values, both candidates pack
zeros, and the callee's result follows the packed byte.

## §4 — Blob leg: compiled-sibcall defects (source level CLEAN)

### 0x083639ac — sibcall in BOTH blobs (final call)

Source level this record is CLEAN in both sources — hand-verified in
full: all 10 callees, all 7 pool constants, every BFI field merge
against the 0xB0010000 register block (offsets 0x55C / 0x56C / 0x570 /
0x584 / 0x908 and the struct field loads at +0x518…+0x550), the
0x3C-byte stack struct built at sp+0…sp+0x34 (frame+936…+988 in the
twin), and the final call's arguments (r0 = r7 = 1, r1 = pool
0x060D287A, r2 = 0xC). Stock's final call is a true BL + return:
`bl 0x8366168` @0x08363acc, then `add sp, #0x3c; pop.w {…, pc}`.
Both compiled blobs exit that call by sibling call: C blob
`add.w sp, sp, #0x800` @0x08363b40, `pop.w {r4, r5, r6, r7, r8, sb,
sl, lr}` @0x08363b44, `b.w 0x8366168` @0x08363b48 (bytes
`02f00ebb`); Rust blob `add sp, #0x30; pop.w {r8, sb, sl};
pop.w {r4, r5, r6, r7, lr}` @rblob 0x08363b26–2c, `b.w 0x8366168`
@0x08363b30. Every path through the record converges on this final
call, so the form produces the observed signature exactly: all 212
joint cases (80/80 corpus a, 132/132 corpus b) fail `r0 differs`
for both legs. Verdict: the Phase 1-H / P1-K2 §3 compiled-sibcall
class, in both twins' compiled forms; no source-level asm
disagreement. This record is therefore a defect, not a
formed-state artefact — the one member of the baseline-regression
four whose defect lives only in the compiled form.

### 0x081cae68 — sibcall in the C blob only (aggravated: post-call write moved before the branch)

Source level CLEAN in both sources — the soft-FP call sequence
(0x081ca468; pair save r6/r7; 0x081ca518 with r3 = pool 0x3DF00000;
0x081caa9c; 0x081ca424; 0x081ca518 with r3 = pool 0x41F00000;
0x081ca1a8 with r2/r3 = previous result pair, r0/r1 = saved pair;
0x081caa9c; r1 = r4) matches the asm slot by slot, and stock exits
BL + return (`bl 0x81caa9c` @0x081cae98, `mov r1, r4`, `pop {r4, r6,
r7, pc}`).
The compiled C blob exits the last call by sibling call, and moves
the post-call write across it: `mov r3, r4; mov r2, r5; mov r1, r4`
@blob 0x081caec0–c4 (r5 is the blob's own frame slot), `addw sp, sp,
#0x804` @0x081caec6, `pop.w {r4, r5, r6, r7, lr}` @0x081caeca,
`b.w 0x81caa9c` @0x081caece (bytes `fff7e5bd`). The callee therefore
executes with r1 = r4, where stock calls it with the r1 left by
0x081ca1a8 and only afterwards sets r1 = r4. The Rust blob exits
BL + return. Gate signature fits exactly: fn_diff DIVERGENT with
every divergent case c_status fail / r_status pass, `r0 differs`
(a 34/35, b 61/62), joint_ab 0, and the Rust leg passes the gate in
full at the cave. Verdict: compiled-sibcall class, C blob only;
confirming P1-J3's C-twin-only classification and naming the
mechanism. (The branch the K2-style classifier reported for this
blob, `b #0x81cae78` @0x081caed4, is literal-pool data after the
real exit.)

### 0x082883bc — sibcall in the C blob only

Source level CLEAN in both sources: the cbnz-guarded log call
(0x081fc7fc, r1 = pool 0x060E1E7A + 0x58, r3 = 0xAB), the 0x18-byte
stack struct (byte 0x18, byte a1, halfword a3, word a2), and the
final call 0x08279960 (r0 = a0, r1 = sp, r2 = 0, r3 = 0x18) all match
the asm; stock exits BL + return (`bl 0x8279960` @0x082883ea,
`add sp, #0xc; pop {r4, r5, r6, r7, pc}`).
The C twin's source ends `return ext_08279960(...)`, and its
compiled blob exits by sibling call: `pop.w {r4, r5, r6, r7, r8,
lr}` @blob 0x08288404, `b.w 0x8279960` @0x08288408 (bytes
`f1f7aaba`) — SP fully restored before the branch. The Rust blob
exits BL + return. Gate signature fits: fn_diff DIVERGENT, every
divergent case c_status fail / r_status pass, `r0 differs`
(a 35/35, b 62/62), joint_ab 0. Verdict: compiled-sibcall class,
C blob only — same confirmation as 0x081cae68. (The classifier's
reported branch `b #0x82883d2` @0x0828840e is pool data.)

## §5 — Notes (CLEAN, flagged as required)

### Note 1. 0x081cbf6c — span 30 B — CLEAN both; full checklist verdict + placement bearing

The boot convict, gate-PASS here at its extended cave
(0x836e9f8; 35/35, fn_diff IDENTICAL, joint 0). Stock makes three
calls to 0x081cbf28 with (r0, r1) = (0, 1), (1, 1), (2, 1): the first
two are true BL calls, the third is a stock tail call —
`pop.w {r3, lr}` @0x081cbf7e, `movs r1, #1; movs r0, #2`,
`b.w 0x81cbf28` @0x081cbf86. Both sources reproduce all three calls
with the same argument pairs and the same exit structure. Both
compiled blobs reproduce stock's tail form exactly: C blob
`addw sp, sp, #0x804; pop.w {r4, r5, lr}` @0x081cbfa8–ac,
`b.w 0x81cbf28` @0x081cbfb0; Rust blob likewise `b.w 0x81cbf28`
@0x081cbfb8. Checklist verdict: (a) exits match, incl. the tail
form in both blobs; (b) no table; (c) no register-indirect;
(d) no literal pool in span; (e) callee set {0x081cbf28} in both
sources. CLEAN in both sources, blob form stock-identical.
Placement bearing: the record's standing placement refusal is an
in-span boot-region geometry refusal (its 30 B span sits in the
boot region, where in-span placement is refused on geometry). That
refusal has NO bearing on an extended-cave placement: nothing in
the record's semantics, exit form, or compiled form depends on its
boot-region address — its only exit target is the absolute address
0x081cbf28, reached identically from the cave, and the extended-cave
gate already passes in full. The asm leg finds no semantic or
form reason to extend the in-span refusal to the cave.

### Note 2. 0x081cea64 — span 48 B — CLEAN both (real TBB, table word is data)

`tbb [pc, r0]` @0x081cea6c (bytes `dfe800f0`), table at 0x081cea70,
4 byte entries `02 06 09 0c` — the word 0x0C090602 the sweep reads
at the table address is the table itself, data not code (the
compare leg's `miss_pool 0x0c090602` for both sources is this
table, not a dropped constant — the same shape as P1-K2 §2's table
word). Targets (base 0x081cea70 + 2×entry): case 0 → 0x081cea74,
1 → 0x081cea7c, 2 → 0x081cea82, 3 → 0x081cea88; each arm stores
byte a1 at pool base 0xA2020310 + case index and converges on
`movs r0, #0; bx lr`; out-of-range (a0 > 3) returns −1. Both
sources render the dispatch as a 4-case switch with the same four
stores and both exits. CLEAN in both.

### Note 3. 0x082115cc — span 160 B — CLEAN both (TBH dispatcher, census span truncates the record)

`tbh [pc, r5, lsl #1]` @0x08211600, table at 0x08211604, 28
halfword entries for switch values 0–0x1B (the first table word
0x00740023 is table data; the sweep desynchronises over the table,
as expected). The census span (160 B) truncates this record: the
gate's own size for it is 3,488 B and the dispatch arms live far
above the span end, calling the ~60 callees both sources carry as
`ext_` references (the compare leg's extra-call list is exactly
those out-of-span arms, present in both sources identically).
Within the span, every direct callee and pool constant matches both
sources (the one `miss_pool` pair, 0x740023 / 0x8310D8C, is the
TBH table word and the out-of-span table base at 0x0821181C, both
carried by the sources as table references). Gate-PASS 116/116,
fn_diff IDENTICAL. CLEAN in both, with the span truncation named.

### Note 4. 0x081cd3e4 — span 90 B — CLEAN both (register-indirect callback)

The shard's only register-indirect call: `blx r3` @0x081cd434,
where r3 = word[entry+4] loaded @0x081cd42e from a table entry
addressed r7 + (index << 4), cbz-guarded @0x081cd430, with
r0 = word[entry+8]. Both sources render it as a cast function-pointer
call through the same loaded pointer with the same guard. CLEAN in
both.

### Note 5. Sibcall-shaped blob exits on non-defect records

Hand-verified real sibcall exits (SP restored, `pop {…, lr}`,
`b.w` to a callee) that are NOT findings, each named so the closing
accounting can see the full population:

- 0x081cbf6c, both blobs → 0x81cbf28: reproduces stock's own tail
  form (note 1).
- 0x081de474, Rust blob → 0x8309e10: stock itself tail-calls this
  veneer on one path (`pop.w {r4, lr}` @0x081de52a, `b.w 0x8309e10`
  @0x081de52e); the blob mirrors it. Gate-PASS fn_diff leg does not
  exist for this record (§6).
- 0x08299468, both blobs → 0x8309c10: stock itself tail-calls this
  log veneer on its second path (`pop.w {r3, lr}` @0x0829958e,
  `b.w 0x8309c10` @0x08299596, args r0 = 0x75, r1 = 0x81 set after
  the pop — the blobs set the same args in the same order). Form
  matches stock.
- 0x0821e90c, both blobs → 0x821ec58: stock itself tail-calls this
  target (`pop.w {r4, lr}` @0x0821e958, `b.w 0x821ec58`
  @0x0821e960). Form matches stock.
- 0x08220810, both blobs → 0x821ec48: mid-blob sibcall on an
  early-return path (C blob @0x08220854, Rust blob @0x08220956);
  the source path is `return ext_0821ec48(...)` where stock calls
  by BL. Gate-PASS record, fn_diff IDENTICAL, no divergent case
  anywhere — a sibcall-shaped exit carried into a placed candidate
  without an observed failure, as in P1-K2 §4 note 1.
- 0x0825c210, both blobs → 0x8309260: sibcall to the log veneer on
  one path (C blob @0x0825c230, Rust blob @0x0825c37a); stock calls
  the veneer by BL. The record's FAIL is a blocks/coverage drop
  plus two candidate nonreturn-fault cases (§6), neither tied by
  any byte evidence to this path.
- 0x0824511c, Rust blob → 0x8247060: the `return ext_…` form of
  §3's record; noted there, not the joint-fail cause.

### Note 6. 0x081ceca8 — pool constant carried (comparison artefact)

The compare leg flags Rust `miss_pool 0xe000edf0` (the DHCSR
address, pool @0x081cecd0). The port carries it verbatim
(`let base = 0xE000EDF0u32;`); the regex missed the `u32` suffix
form. CLEAN in both.

## §6 — The 12 P1-J3 gate FAILs: asm-leg explanation

Joint-fail cases below are from the re-run of fn_diff corpora a+b
through the P1-J3 relocation setup (`joint_detail.py`); all seven
re-run records' P1-J3 tallies reproduced exactly.

| Record | P1-J3 class | Asm-explained? | Mechanism |
|---|---|---|---|
| 0x081ce548 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2): stock's exit tail call to the log veneer 0x8309b20 (r0 = 0xFF, r1 = 0x64) is rendered as a plain return; the veneer never executes. Joint cases: corpus a `all-zero: r7 differs`, corpus b `b-arg1-1` / `b-arg2-8` / `b-gradptr-a2-1: r0 differs`, both legs |
| 0x081cef04 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2): stock's exit tail call to 0x81ceea4 (r3 = word[0x142094D0]) is rendered as a plain return of a0. All 94 joint cases fail `r0 differs`, both legs, both corpora |
| 0x0824511c | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§3): the three caller stack-passed bytes stock reads at [sp+0x10/+0x14/+0x18] are read from a private static frame (always zero) in both twins. All 97 joint cases fail `r0 differs`, both legs |
| 0x083639ac | C defect | YES — reclassified as compiled-form defect | Source level CLEAN in both; BOTH compiled blobs sibcall the final call 0x8366168 where stock uses BL + return (§4). All paths converge on that call; all 212 joint cases fail `r0 differs`, both legs |
| 0x081cae68 | C defect | YES — confirmed, C blob only | Compiled-sibcall in the C blob only (§4), aggravated by the post-call `r1 = r4` write moved before the branch so the callee sees the wrong r1. Rust blob BL + return and passes in full. fn_diff divergent cases all c-fail / r-pass, `r0 differs` |
| 0x082883bc | C defect | YES — confirmed, C blob only | Compiled-sibcall in the C blob only (§4): the source-final `return ext_08279960(...)` compiles to `pop {…, lr}; b.w 0x8279960` where stock uses BL + return. Rust blob BL + return. fn_diff divergent cases all c-fail / r-pass, `r0 differs` |
| 0x0827eeb0 | C defect | YES — as formed-state artefact, not a defect | No asm-visible shared defect: every call, argument chain (incl. the r3 leftovers both sources track), pool constant and the final `w mod 0xF4240` return verified identical in both sources. All 14 joint cases are corpus-b pointer-graduation cases — `b-gradptr-a{0..3}-*` ×12, `b-stackgrad-ptr`, `b-stackgrad-self` — every one `r0 differs` for both legs: they place argument pointers inside the RAM window, where the harness's callee/stack modelling, not the record's semantics, produces the result (the record's return is a pure function of a word the 0x08281a9a calls write through the graduated pointer). Gate corpus passes in full (103/103, exact_hold True). The P1-J3 "C defect" class does not survive the asm leg — the P1-K2 artefact shape, confirmed as K2 found it |
| 0x083616c0 | C defect | YES — as formed-state artefact, not a defect | No asm-visible shared defect: the whole span hand-verified against both sources, including the register-leftover argument discipline (a2 and the byte at [a0+0x145] into 0x0835e814; sp+0x20 / sp+0x18 / 0x4E2 into the second 0x0835ea44; leftover r1/r2/r3 into 0x0834bc10; the [sp] stack byte into 0x0834c2fc), both early exits, and the final flag store. All 13 joint cases are the same corpus-b family — `b-gradptr-a{0..3}-*` ×11, `b-stackgrad-ptr`, `b-stackgrad-self`, all `r0 differs` both legs. Gate corpus passes in full (29/29, exact_hold True). Artefact, confirmed as in P1-K2 |
| 0x0825c210 | testability | PARTIAL — class stands, 2 cases unexplained | Sources CLEAN vs asm; gate legs pass 103/103 comparable with 0 failures. The 2 joint cases are candidate-side nonreturn faults, one per corpus (`a: arg0=0x0: nonreturn fault: Invalid instruction (UC_ERR_INSN_INVALID)`, `b: b-arg0-0: nonreturn fault: Unhandled CPU exception`), both legs identical — a candidate-execution fault on the arg0 = 0 path, not a value divergence; no byte in the span or either blob accounts for it (both blobs' one sibcall path, §5 note 5, is not tied to these cases by any evidence). Blocks drop 5/6 at the cave is the same coverage class as P1-J3 recorded |
| 0x081de474 | testability | NOT EXPLAINABLE — no fn_diff evidence exists | The fn_diff leg produced no report in P1-J3 (terminated at ~26 min), so there are no divergent or joint cases to explain. Asm leg: Rust-only standing form, CLEAN vs asm (5 callees, 5 pools, stock tail form mirrored by the Rust blob, §5 note 5). The gate leg's comparable collapse (26/103, 0 failures, blocks 4/5) has no asm-visible cause; the record's 916 s gate time and non-completing fn_diff leg remain a testability property, as P1-J3 classified |
| 0x0821e90c | testability | YES — as coverage collapse, no defect | 0 failures, 0 divergent, joint_ab 0: nothing diverges anywhere. Sources CLEAN; stock's exit tail form is mirrored by both blobs (§5 note 5). The FAIL is formed comparable collapsing at the cave (53 of baseline 103) with no failure observed — a coverage property, not a semantic one |
| 0x08299468 | testability | YES — as coverage collapse, no defect | Same shape: 0 failures, 0 divergent, joint_ab 0; comparable collapses to 4 of baseline 35 at the cave while blocks hold 9/9. Sources CLEAN; stock's exit tail form mirrored by both blobs (§5 note 5). No asm-visible defect |

## §7 — Git leg: the four baseline-regression records

Question: did these records' sources, or their shared helpers /
callees, change on this branch since their ledger baselines were
recorded? Answer: **no** — and the baselines' own commits are the
last commits that touched the Rust ports.

- Branch commits (`main..HEAD` on `oz-expansion`) touching any of
  the eight source files of 0x081ce548 / 0x081cef04 / 0x0824511c /
  0x083639ac: **none**. Branch commits touching `decomp/ledger.json`:
  **none**.
- Last change per source (full history): C twins — 0x081cef04 in
  Task GE (2026-12-23, 5a6ad9bdb), 0x081ce548 in Task GT
  (2026-12-25, 9de57b256), 0x083639ac in Task GJ (2026-12-25,
  894035532); all predate their baselines. Rust ports — 0x081ce548
  and 0x081cef04 in the Task NV-D commits of 2026-12-29 (057771355 /
  e7e04f3e4), 0x0824511c in Task IV4 (2026-12-28, 73b866361),
  0x083639ac in Task NC2-C chunk 5 (2026-12-29, bc796db4d) — in each
  case the very task whose ledger entry records the baseline
  (NV-D 2026-12-29, IV4 2026-12-28, NC2-C 2026-12-29). Nothing has
  touched any of the eight files since.
- 0x0824511c's C twin has no git history at all: it lives in the
  untracked `decomp/cwork/lz/csrc/` tree. Its content is the Task
  IJ2 rewrite of 2026-12-27 per its own header, predating the IV4
  baseline.
- Callees / shared helpers: the branch's source-changing commits
  (P1-G / P1-L / P1-L2 / P1-L3 / P2-A / P2-B fix commits) touch other
  records' files. One adjacency was checked specifically:
  0x081cef04's tail target 0x81ceea4 lies inside 0x081cee80's census
  span, and 0x081cee80's sources WERE changed on this branch
  (4a4ad74bb, 573c15b28, fc556c114). That cannot affect 0x081cef04's
  gate: the gate executes the stock bytes at 0x81ceea4, not
  0x081cee80's candidate sources. No other callee source of the four
  records was touched on this branch.

Verdict on the class: **defect class, not baseline-staleness by
source change.** The defects (§2, §3, §4) were present in the
sources when the baselines were recorded. What changed between the
baseline runs and P1-J3 is the runner, not the sources: the
baselines predate the Task OS tail-exec repair and the
formed-state / caller-stack modelling under which stock tail calls
execute and caller stack bytes are actually modelled. Under the old
runner the dropped tail calls were abstracted away and the static
frame's zero stack bytes matched the unmodelled stock side; under
the repaired runner all four records fail exactly where the asm
leg says they should.

## §8 — Per-record verdicts

Exit form is the stock exit; callees/pools are distinct counts
checked against both sources (all matched except as noted in
§2–§5). Blob exit is the compiled blob's exit form (fn_diff compile
path), C and Rust columns separately; "sibcall" entries are the
hand-verified exits of §4–§5.

| # | Record | Span B | Exit form (stock) | Callees | Pools | C | Rust | Blob exit (C) | Blob exit (Rust) |
|---|--------|-------:|-------------------|--------:|------:|---|------|---------------|---------------|
| 1 | 0x081ce548 | 124 | — + tail b.w 0x8309b20 | 3 | 2 | FINDING (a) | FINDING (a) | BL + return | BL + return |
| 2 | 0x081cae68 | 56 | pop {r4, r6, r7, pc} | 5 | 2 | CLEAN | CLEAN | **sibcall** `b.w 0x81caa9c` | BL + return |
| 3 | 0x081cc4e8 | 64 | pop {r4, r5, r6, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 4 | 0x0824511c | 106 | pop {r4, pc} | 1 | 0 | FINDING (d-frame) | FINDING (d-frame) | BL + return | **sibcall** `b.w 0x8247060` |
| 5 | 0x082f7d78 | 54 | pop {r4, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 6 | 0x081ca9c8 | 32 | pop {r0, pc} | 1 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 7 | 0x081cd8ac | 54 | pop {r3, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 8 | 0x081fb3b6 | 50 | pop {r4, r5, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 9 | 0x081ce50c | 50 | ldr pc, [sp], #4 | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 10 | 0x081cbf6c | 30 | — + tail b.w 0x81cbf28 | 1 | 0 | CLEAN | CLEAN | **sibcall** `b.w 0x81cbf28` | **sibcall** `b.w 0x81cbf28` |
| 11 | 0x08306348 | 56 | bx lr | 1 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 12 | 0x0827b290 | 56 | pop {r4, r5, r6, r7, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 13 | 0x082883bc | 54 | pop {r4, r5, r6, r7, pc} | 2 | 1 | CLEAN | CLEAN | **sibcall** `b.w 0x8279960` | BL + return |
| 14 | 0x082434b8 | 46 | pop {r4, r5, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 15 | 0x081cef04 | 36 | — + tail b.w 0x81ceea4 | 1 | 1 | FINDING (a) | FINDING (a) | BL + return | BL + return |
| 16 | 0x081ceca8 | 38 | bx lr | 0 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 17 | 0x081ce4a0 | 26 | bx lr | 0 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 18 | 0x081cea64 | 48 | bx lr×2 | 0 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 19 | 0x081cd0ec | 170 | pop.w {r4, r5, r6, r7, r8, sb, sl, pc} | 5 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 20 | 0x08360c94 | 244 | pop {r4, r5, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 21 | 0x0821c274 | 100 | pop {r4, r5, pc} | 5 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 22 | 0x081ce868 | 52 | bx lr×3 | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 23 | 0x082f7fec | 152 | pop {r4, r5, pc} | 5 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 24 | 0x081cc1a4 | 38 | bx lr | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 25 | 0x081cccfc | 22 | bx lr | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 26 | 0x0833cfc4 | 92 | pop.w {r3, r4, r5, r6, r7, r8, sb, sl, fp, pc} | 1 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 27 | 0x081fb48a | 338 | pop.w {r4, r5, r6, r7, r8, sb, sl, pc} | 8 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 28 | 0x081d1138 | 56 | pop {r4, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 29 | 0x081cd3e4 | 90 | pop {r4, r5, r6, r7, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 30 | 0x08220810 | 202 | pop.w {r4, r5, r6, r7, r8, sb, pc} | 9 | 9 | CLEAN | CLEAN | **sibcall** `b.w 0x821ec48` | **sibcall** `b.w 0x821ec48` |
| 31 | 0x081fc234 | 50 | pop {r3, r4, r5, r6, r7, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 32 | 0x083610fc | 220 | pop.w {r4, r5, r6, r7, r8, pc} | 5 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 33 | 0x082006a4 | 422 | pop.w {r4, r5, r6, r7, r8, pc} | 22 | 16 | CLEAN | CLEAN | BL + return | BL + return |
| 34 | 0x082115cc | 160 | pop.w {r4, r5, r6, r7, r8, pc} | 5 | 8 | CLEAN | CLEAN | BL + return | BL + return |
| 35 | 0x0820c358 | 110 | pop {r4, r5, r6, pc} | 4 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 36 | 0x0825c210 | 272 | pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc} | 9 | 2 | CLEAN | CLEAN | **sibcall** `b.w 0x8309260` | **sibcall** `b.w 0x8309260` |
| 37 | 0x082c3820 | 60 | pop {r4, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 38 | 0x0828e428 | 46 | ldr pc, [sp], #4 | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 39 | 0x08258c5c | 48 | ldr pc, [sp], #4 | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 40 | 0x0827eeb0 | 112 | pop {r4, r5, pc} | 3 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 41 | 0x081d8d58 | 108 | pop.w {r4, r5, r6, r7, r8, pc} | 1 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 42 | 0x082cd3b8 | 264 | pop.w {r4, r5, r6, r7, r8, pc} | 7 | 8 | CLEAN | CLEAN | BL + return | BL + return |
| 43 | 0x081dd85c | 156 | pop {r3, r4, r5, pc} | 13 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 44 | 0x081de474 | 194 | pop {r4, pc} + tail b.w 0x8309e10 | 5 | 5 | — (no C twin) | CLEAN | — | **sibcall** `b.w 0x8309e10` (stock form) |
| 45 | 0x083639ac | 298 | pop.w {r4, r5, r6, r7, r8, sb, pc} | 10 | 7 | CLEAN | CLEAN | **sibcall** `b.w 0x8366168` | **sibcall** `b.w 0x8366168` |
| 46 | 0x081eb1b8 | 108 | pop.w {r3, r4, r5, r6, r7, r8, sb, pc} | 2 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 47 | 0x08236f38 | 146 | pop {r4, r5, r6, r7, pc} | 5 | 8 | CLEAN | CLEAN | BL + return | BL + return |
| 48 | 0x082e5cb0 | 268 | pop.w {r4, r5, r6, r7, r8, sb, sl, pc} | 6 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 49 | 0x082045e0 | 88 | pop {r4, pc} | 2 | 10 | CLEAN | CLEAN | BL + return | BL + return |
| 50 | 0x081eaea8 | 62 | pop {r4, r5, r6, pc} | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 51 | 0x082201ac | 168 | pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc} | 4 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 52 | 0x08209fbc | 176 | pop {r3, r4, r5, r6, r7, pc} | 9 | 12 | CLEAN | CLEAN | BL + return | BL + return |
| 53 | 0x083616c0 | 124 | pop {r4, r5, pc} | 4 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 54 | 0x082925a4 | 348 | pop {r4, r5, r6, r7, pc} | 5 | 14 | CLEAN | CLEAN | BL + return | BL + return |
| 55 | 0x082dd6a0 | 288 | pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc} | 2 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 56 | 0x08262d04 | 136 | pop.w {r4, r5, r6, r7, r8, sb, pc} | 4 | 6 | CLEAN | CLEAN | BL + return | BL + return |
| 57 | 0x08299468 | 306 | — + tail b.w 0x8309c10 | 4 | 0 | CLEAN | CLEAN | **sibcall** `b.w 0x8309c10` | **sibcall** `b.w 0x8309c10` |
| 58 | 0x082114b8 | 72 | pop.w {r3, r4, r5, r6, r7, r8, sb, pc} | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 59 | 0x081efe60 | 66 | pop {r4, r5, pc} | 3 | 7 | CLEAN | CLEAN | BL + return | BL + return |
| 60 | 0x0821e90c | 88 | — + tail b.w 0x821ec58 | 10 | 4 | CLEAN | CLEAN | **sibcall** `b.w 0x821ec58` | **sibcall** `b.w 0x821ec58` |

Counts: source verdicts — C: 56 CLEAN, 3 FINDING (0x081ce548,
0x081cef04, 0x0824511c) of 59 C twins (0x081de474 has no C twin);
Rust: 57 CLEAN, 3 FINDING (same three records) of 60. Blob leg:
10 records carry a sibcall exit in at least one blob — 3 defect
records (0x083639ac both blobs; 0x081cae68, 0x082883bc C blob
only), 7 non-defect records named in §5 note 5 (0x081cbf6c,
0x081de474, 0x08299468, 0x0821e90c reproduce stock's own tail form;
0x08220810, 0x0825c210 sit on non-divergent records; 0x0824511c's
Rust sibcall rides on §3's record). The remaining 50 records' blobs
exit BL + return in both sources. Two dispatch tables exist in the
shard (0x081cea64 TBB, 0x082115cc TBH), both CLEAN in both sources;
one register-indirect call exists (0x081cd3e4), CLEAN in both.
Every direct callee and every literal-pool constant matched in
both sources in all 60 records, except as noted in §2, §3 and §5.

Scratch (extraction scripts, checklist JSON, blob-exit JSON,
per-record stock and C/Rust blob listings, joint-detail log):
`decomp/cwork/oz/asm-audit-p1k3-scratch/` (uncommitted working files).

## Verdict summary

| Population | Records | C | Rust |
|------------|--------:|---|------|
| P1-J3 gate-PASS | 48 | CLEAN ×48 | CLEAN ×48 (blob-sibcall notes on 0x081cbf6c, 0x08220810 — §5) |
| P1-J3 gate-FAIL | 12 | FINDING ×3 (0x081ce548, 0x081cef04, 0x0824511c); blob-sibcall defect ×3 (0x083639ac, 0x081cae68, 0x082883bc — first also Rust); CLEAN ×6 (0x0827eeb0, 0x083616c0 artefacts; 0x081de474, 0x0825c210, 0x0821e90c, 0x08299468 coverage/testability) | FINDING ×3 (same records); blob-sibcall defect ×1 (0x083639ac); CLEAN ×8 |

Records clean in both sources at source level: 57 of 60
(0x081de474 counted on its Rust verdict only). Findings by source:
C 3, Rust 3 (the same three records, §2–§3), plus compiled-form
defects invisible at source level: 0x083639ac in both blobs,
0x081cae68 and 0x082883bc in the C blob only (§4). All 12 gate
FAILs addressed (§6): 6 genuine defects, 2 formed-state artefacts
reclassified out of "C defect", 4 coverage/testability collapses
with no divergence (0x0825c210's two candidate nonreturn-fault
cases named as the one residue the asm leg does not explain).
The four baseline-regression records are a defect class, not
baseline staleness (§7).
