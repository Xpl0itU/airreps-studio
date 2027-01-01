# ASM-AUDIT-P1K6 — static triple-source audit, OZ Phase 1-J6 Block-4 shard 6 (60 records)

Date: 2027-01-01. Auditor: OZ Phase 1-K6 worker (asm + blob leg). AUDIT ONLY — nothing fixed.

## Population

The 60 records gated in Phase 1-J6 (`decomp/cwork/oz/p1j6/ext-assignment-shard6.json`,
verdicts in RESULTS-OZ-P1J6.md: 53 gate-PASS, 7 gate-FAIL), audited at the
committed state of branch `oz-expansion` @ 2d5d4ba29 (the state P1-J6 gated).
Worktree note: no tracked deletions or modifications were present at audit
start (only untracked scratch directories, incl. sibling phases' work);
nothing needed restoring and nothing tracked was touched. During the audit
the concurrent P1-J7 commit 19567c50e landed on this branch; its diff
against 2d5d4ba29 touches only `p1j7/` files and RESULTS-OZ-P1J7.md — no
shard-6 source, callee or ledger file — so every verdict below stands at
both commits.

## Method

Replicates ASM-AUDIT-P1K.md … ASM-AUDIT-P1K5.md exactly, including the
compiled-blob sibcall leg for both blobs:

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). All 60 spans
  swept to exactly their census size. Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  C twin and Rust port as cited per record in the P1-J6 fn_diff artefacts
  (`p1j6/fndiff-*.json` `record.c_src` / `record.rs_src`). Every record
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
  (false positives so excluded: 0x082263f0 C blob trailing pool word
  decoded as code; 0x08279960 / 0x082d4a34 / 0x082e6690 C-blob local
  loop branches filed by the last-branch classifier).
- Joint-fail leg: for the 5 P1-J6 FAILs with joint_ab > 0 or a
  DIVERGENT fn_diff (0x08266534, 0x082263f0, 0x082d4a34, 0x0829bda2,
  0x082d1942), the fn_diff corpora a+b were re-run through the P1-J6
  relocation setup (`joint_detail.py`) to name every joint-fail and
  divergent case with its detail string. All 5 records' P1-J6 tallies
  reproduced exactly (1 / 97 / 94 / 82, and 0x082d1942 joint 2 +
  divergent 61).
- Git leg: `git log` on this branch (`main..HEAD`) and full history for
  the FAIL records' sources, and `decomp/ledger.json` (§7).
- Extraction: `asm-audit-p1k6-scratch/audit_p1k2.py` (sweep + checklist,
  adapted from the P1-K5 script), `blob_p1k2.py` (C + Rust blob compile +
  exit form), `compare2.py` (numeric-normalised callee/pool comparison),
  `sibscan.py` (any-path sibcall sweep), `joint_detail.py`; per-record
  listings `dis_*.txt` / `blob_*.txt` / `rblob_*.txt`, machine checklist
  `checklist.json`, blob exits `blob.json`. Every FINDING below was
  hand-verified against the raw disassembly before being written down.
  The P1-K5 extraction defect does NOT recur in any verdict below: the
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
runner, which abstracted tail arrivals. Three of this shard's tail
targets (0x83091c0, 0x8309150, 0x8309e10) are veneers
(`push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0}; bx ip`) whose
target words are RAM addresses — 0x83091c0 → 0x04003453,
0x8309150 → 0x04004925, 0x8309e10 → 0x04003a6d — so a sibcall into one
executes a RAM-resident body, not a flash body.

## Headline result

- Source level: 54 of 60 C twins and 54 of 60 Rust ports CLEAN. Callee
  sets and literal-pool constants match the asm in every record except
  the FINDING records of §2 and the named non-findings of §5 (one
  underscore-form constant the compare regex missed, one TBB table the
  sweep misread as a pool word, one log-call argument-provenance note).
- Six source-level FINDING records, each against BOTH sources of its
  record, all of one shape — a stock tail exit dropped at the exit
  (checklist (a)): 0x082263f0, 0x082d4a34, 0x0829bda2 (§2.1–§2.3),
  0x08279960 (§2.4, reclassified from testability), 0x082d1942
  (§4, secondary — its primary defect is the Rust blob's sibcall),
  plus 0x0825fa00, a gate-PASS record whose closing exit tail-calls a
  dispatch routine and whose drop is invisible on every gated case
  (§2.5).
- Blob leg: 2 records carry a hand-verified compiled-sibcall exit that
  is a defect: 0x08266534 in BOTH blobs (its record is source-CLEAN;
  the sibcall is the whole defect, §3) and 0x082d1942 in the Rust blob
  only (§4). One further sibcall rides on a record already convicted
  at source level (0x082263f0, both blobs, §2.1). Four sibcall exits
  sit on gate-PASS / testability records and reproduce stock's own
  tail form (0x0835f558, 0x08365380, 0x082e6690 Rust — §5 note 2),
  and one path-limited sibcall on a gate-PASS record does not
  reproduce stock's form but has no stack argument to lose and no
  divergence on any gated case (0x081f46e4 Rust — §5 note 3).
- Dispatch tables: one. A TBB exists in exactly one of the 60 spans
  (0x081cc254, §5 note 1); no TBH exists in any span.
  Register-indirect transfers: none — no `blx`/`bx` register transfer
  exists in any of the 60 spans.
- All 7 P1-J6 gate FAILs are addressed by the asm leg (§6): 3 are
  genuine shared source-level tail-drop defects (§2.1–§2.3), 1 is a
  compiled-sibcall defect in both blobs with source-CLEAN twins
  (0x08266534, §3 — reclassified from P1-J6's "C defect"), 1 is a
  genuine shared tail-drop defect that P1-J6 classed as testability
  (0x08279960, §2.4 — reclassified; the testability overlay is real
  but is not the verdict), 1 is a testability collapse with no
  asm-visible defect (0x082e6690 — confirmed as classified; its only
  tail exit is carried by both sources with matching arguments), and
  1 is the shard's port defect, mechanism named exactly (§4). No FAIL
  in this shard is a formed-state artefact.
- The four "baseline no longer reproduces" records of RESULTS-OZ-P1J6
  split two ways, derived independently per record (§7): three are
  the source-level tail-drop DEFECT class (0x082263f0, 0x082d4a34,
  0x0829bda2) and one is the compiled-sibcall class (0x08266534).
  For all four: no source or ledger change on this branch touches
  them, the defects were present when their baselines were recorded,
  and every baseline is an fw-opt-route standing measured under the
  pre-repair tail-blind runner. Same answer as P1-K3 §7 / P1-K4 §7 /
  P1-K5 §7 for their sets, derived independently for shard 6.
  Formed-state artefact: none of the four. Baseline staleness by
  source change: none of the four. 0x08266534's NV Phase-2
  optimisation keep is part of that evidence, not an exception to
  it (§3.2).

## §2 — FINDING (a): stock tail exits dropped at the exit (C and Rust)

Common shape: stock restores its frame (`pop.w {…, lr}`), sets the
tail callee's argument registers, and exits `b.w <target>`. Both
sources of each record render the path as a plain return — in most
cases returning the tail call's first argument or the preceding
call's result — and no `ext_<target>` exists in either source's
code. Under tail-exec the stock callee body executes and its result
(and writes) replace the returned value; the candidates never call
it. This is the original NX tail class in the C twins, inherited
identically by the ports.

### §2.1 0x082263f0 — span 44 B — sole exit tail-calls the sibling initialiser 0x82263bc

Stock has no return exit at all. After the lazy-init call
`bl 0x8309760` (r0 = 1, on the word[pool 0x1423520C] == 0 path, its
result stored back), the `bl 0x8226388` call and the
`bl 0x81e0c2c` call (r0 = a0, r1 = a1, r2 = a2 — all reproduced
verbatim by both sources), stock runs `pop.w {r3, r4, r5, r6, r7,
lr}` @0x08226414 and exits `b.w 0x82263bc` @0x08226418, with
r0–r2 left by the 0x81e0c2c call. 0x82263bc is the preceding
sibling initialiser: it returns −1 when its pool word is 0
(`mov.w r0, #-1` @0x82263dc), otherwise it makes the 0x8308e70
call (0, 0, 0) and the 0x8309260 log call and returns 0
(`movs r0, #0` @0x82263d8; body verified @0x082263bc–0x082263e0).
The record's return value is therefore always the tail callee's
0 / −1, never the 0x81e0c2c result.
**FINDING — C:** item (a). The twin ends
`return ext_081e0c2c(a0, a1, a2, a3);`. No `ext_082263bc` exists.
**FINDING — Rust:** item (a), same evidence; the port ends
`unsafe { ext_081e0c2c(a0, a1, a2, a3) }`.
Gate signature fits exactly: all 97 joint cases fail for both
legs — 95 `r0 differs` (stock returns 0/−1 from the tail body,
the candidates return the modelled 0x81e0c2c result) and 2
candidate-nonreturn faults (corpus a `arg0=0x0`, corpus b
`b-arg0-0`, both legs, `Invalid instruction
(UC_ERR_INSN_INVALID)` — the riding blob sibcall of §2.1 note
below landing on formed a0 = 0). Gate comparable collapses to
0/45 because every case takes this exit.
Riding form, not the joint-fail cause: both compiled blobs
sibcall the 0x81e0c2c call itself (C blob `pop.w {r4, r5, r6, r7,
r8, lr}` / `b.w 0x81e0c2c` @blob 0x08226428; Rust blob likewise
@rblob 0x0822643c), because the sources' final action is that
call's return. Stock BLs it and then tails; the candidates both
drop the tail and sibcall the call.

### §2.2 0x082d4a34 — span 86 B — sole exit tail-calls the tail finaliser 0x82d11a0 (r1 = 6)

Stock's field-fill sequence (the 0x13 / 0x1e / 0 bytes at
base+halfword[a0] +4/+6/+7, a1 at +8, a3 at +9), the two
0x8309de0 copy calls on the a3 != 0 paths (all reproduced verbatim
by both sources) converge on `mov r0, r6` @0x082d4a78 (r6 = a0),
`movs r1, #6` @0x082d4a7a, `pop.w {r4, r5, r6, lr}` @0x082d4a7c
and exit `b.w 0x82d11a0` @0x082d4a80. 0x82d11a0 is a tail
finaliser over the record at r0 with count r1: on the count ≤ 1
fall-through and on the count > 1 branch alike
(`bhi #0x82d11f2`) it writes two bytes near the record end
(`strb r5, [r3, #-4]`, `strb r2, [r3, #-3]` with r3 = a0 +
halfword[a0]) and calls 0x8308dd0 with r0 = 1, returning that
call's result (body verified @0x082d11a0–0x082d120e).
**FINDING — C:** item (a). The twin ends `return a0;`.
No `ext_082d11a0` exists.
**FINDING — Rust:** item (a), same evidence in `fn_082d4a34.rs`.
Gate signature fits exactly: 94 joint cases fail for both legs —
92 `r0 differs` (the finaliser's 0x8308dd0 result replaces a0 in
the stock runs) and 2 `memory writes differ` (the finaliser's
two byte writes, which the candidates never produce). Gate
comparable collapses to 0/22 because every case takes this exit.

### §2.3 0x0829bda2 — span 64 B — sole exit tail-calls the same finaliser 0x82d11a0 (r1 = 0)

Stock: the 0x829b5ce call (r0 = byte[a0+4], r1 = 1, r2 = a1),
the header byte 0x11 stored at a1 + halfword[a1], the
0x82bb550 call whose result is stored at the tail record +4, and
the four halfword field copies from a0+0x58…+0x5C (all reproduced
verbatim by both sources), then `mov r0, r4` @0x0829bdd6
(r4 = a1), `movs r1, #0` @0x0829bdd8, `pop.w {r4, r5, r6, lr}`
@0x0829bdda and exit `b.w 0x82d11a0` @0x0829bdde. With r1 = 0 the
finaliser takes its count > 1 branch (`subs r3, r1, #1` wraps),
which still writes the two bytes near the record end and calls
0x8308dd0, returning its result (§2.2 body evidence).
**FINDING — C:** item (a). The twin ends `return a1;`.
No `ext_082d11a0` exists.
**FINDING — Rust:** item (a), same evidence in
`append_byte_fill_tail_fields__0829bda2.rs`.
Gate signature fits exactly: 82 joint cases fail for both legs —
80 `r0 differs` and 2 `memory writes differ`, the same two
signatures as §2.2. Gate comparable collapses to 0/21 because
every case takes this exit.

### §2.4 0x08279960 — span 194 B — main exit tail-calls the sibling handler 0x8279918 (RECLASSIFIED from testability)

Stock exits two ways. The two early-out paths (0x8282a20 result
== 0, 0x8281af0 result == 0) return the pool constant 0x03FFFFF2
by `pop.w {r4, r5, r6, r7, r8, sb, sl, pc}` @0x08279a1e — both
sources carry this path (`return FAIL_CODE`). Every other path
converges on the closing block @0x08279a0c: r3 = r8
(the 0x8281af0 result + 4), r2 = sb (that result + 9),
r0 = r5 = a0, `movs r1, #5` @0x08279a12,
`pop.w {r4, r5, r6, r7, r8, sb, sl, lr}` @0x08279a14 and exit
`b.w 0x8279918` @0x08279a18. 0x8279918 is the preceding sibling
handler — a near-twin of this record (same 0x81fc7fc log calls
with codes 0xF1/0xF2, the same 0x8282a20 entry call; body verified
@0x08279918 onwards). All ten BL callees and all six pool
constants of the record's own body are reproduced verbatim by
both sources.
**FINDING — C:** item (a), the main exit only. The twin ends
`return a0;`. No `ext_08279918` exists; the sibling handler is
never called.
**FINDING — Rust:** item (a), same evidence; the port ends by
returning its first argument.
Why P1-J6 classed it testability, and why that class does not
survive the asm leg: gate comparable 23/29, blocks 7/13,
failures 0, fn_diff IDENTICAL, joint_ab 0. The lost comparable
cases and blocks are exactly the coverage the stock side's tail
execution consumes: on the main exit the stock run leaves the
record for the sibling handler's body, whose execution on formed
cases goes non-comparable, while on the cases that stay
comparable the handler's compared state coincides with the
candidates' return of a0, so no case reaches a compared
difference. That is the P1-K4 §2.10 (0x081d4440) shape — a
genuine dropped tail whose only gate-visible trace is coverage
loss — not the P1-K5 testability shape, where the record's only
tail exit is carried by both sources. P1-J6's testability class
is therefore RECLASSIFIED: genuine shared source-level defect,
with a testability overlay. The dropped dispatch runs on every
non-early-out call of this record on real hardware; in the
candidates it never runs.

### §2.5 0x0825fa00 — span 92 B — gate-PASS, latent: closing exit tail-calls the dispatch 0x824aa70

Stock exits two ways. The guard exits (a2 != 1, a1 != 0x40,
0x825cdb4 result == 0, and the closing 0x824b548 result == 0)
return by `pop {r3, r4, r5, pc}` @0x0825fa5a — both sources carry
these paths. On the success path, after the three state-byte
clears at pool 0x1423B3DC, the 0x825f954 call and the closing
`bl 0x824b548` @0x0825fa4a (all reproduced verbatim by both
sources), stock runs `pop.w {r3, r4, r5, lr}` @0x0825fa50,
`movs r0, #1` @0x0825fa54 and exits `b.w 0x824aa70`
@0x0825fa56. 0x824aa70 is an indexed dispatch: it computes
`0x4C * r0` into the table at its pool base and branches on the
entry's state byte (body verified @0x0824aa70–0x0824aa9c).
**FINDING — C:** item (a), the success-path exit only. The twin
ends `return 1;` — it returns the tail call's first argument as
if it were the result. No `ext_0824aa70` exists.
**FINDING — Rust:** item (a), same evidence in `fn_0825fa00.rs`.
Why the gate passes (53-PASS side, named so the fix round does
not mistake this for a gate contradiction): gate 128/128,
fn_diff IDENTICAL, joint_ab 0 — on every gated case the tail
callee's execution leaves the compared state (return register
and compared windows) identical to the candidates' return of 1.
The callee's distinguishing work is its dispatch on the table
entry, whose effects the gated corpora do not reach a compared
difference on. On real hardware that dispatch runs on every
successful call of this record; in the candidates it never
runs. Genuine defect, gate-invisible on this shard's corpora —
the same standing as P1-K4 §2.11 (0x082de898) and P1-K5 §2.8
(0x0821fd24), with an indexed dispatch callee in place of the
zero-fill memset / handler dispatch.

## §3 — Blob leg: 0x08266534 — compiled-sibcall defect in BOTH blobs (source level CLEAN)

### §3.1 The defect

Source level CLEAN in both sources for the exit structure —
hand-verified in full: the entry guards (a0 == 4, a1 == 0), the
stored-byte compare at pool 0x1424050A+0xF against uxtb(a2), the
loop over the 3-byte-stride table with its 0x820c358 call and
0x8309260 log call (r0 = pool 0x08339008, r1 = pool 0x060C2997,
r2 = 4, r3 = the index — all reproduced), and the early log call
`bl 0x8309e10` @0x08266556 on the (stored == current or
current > 0x64) path, after which stock restores SP
(`add sp, #0x14` @0x0826655a) and returns by
`pop.w {…, pc}` @0x0826655c. Both sources render that call as
`return ext_08309e10(0x08339008, 0x060C294D, 2, current)` — a
BL + return at source level.
Both compiled blobs exit it by sibling call: C blob
`pop.w {r4, r5, r6, r7, r8, sb, sl, lr}` @blob 0x08266550, then
the argument loads, then `b.w 0x8309e10` @blob 0x0826655a; Rust
blob `pop.w {r8, sb, sl}` / `pop.w {r4, r5, r6, r7, lr}` then
`b.w 0x8309e10` @rblob 0x082665be. 0x8309e10 is a veneer
(§Method) whose target word is the RAM address 0x04003a6d, so
each candidate executes the real RAM-resident log body behind
it with SP restored to the record's entry value. Stock passes
that call a stack argument — `str r5, [sp]` @0x08266552, the
current byte, written into the frame stock has NOT yet torn
down (`sub sp, #0x14` @0x0826653a) — and with the frame torn
down the body's stack reads land on caller-leftover stack.
Gate signature fits exactly: the single joint case is the
steering case that takes this path, named by the re-run as
`joint@0826654e:arg0=0x4,arg1=0x0,arg2=0x2` — both legs
candidate-nonreturn, `fault: Invalid instruction
(UC_ERR_INSN_INVALID)` in the fn_diff geometry; at the P1-J6
gate's relocated geometry the same case is the recorded
"candidate did not return at cap 300000". Every other gated
case avoids the path or stays comparable (gate 115/134,
failures 0, fn_diff IDENTICAL, 0 divergent) — the defect is
exactly one case wide on these corpora, which is why it
presents as a near-pass.
Secondary source note, item (d): at that same call, stock's r3
is the STORED byte (`ldrb r3, [r6, #0xf]` @0x08266542, the
value compared against current) and the current byte travels
as the fifth, stack argument; both sources pass `current` as
r3 and drop the stack argument — an argument-provenance swap
at a modelled call, invisible to every gate, to be restored
with the sibcall fix. The loop path's 0x8309260 log call
likewise carries stack arguments in stock (`strd r5, r0,
[sp, #4]` and `str r3, [sp]` @0x0826658e–96) that both sources
drop (§5 note 4).

### §3.2 The NV Phase-2 keep, as evidence

This record's Rust port was last changed by the NV Phase-2
optimisation keep, commit a1528bd82 (2026-12-29: "step the slot
address instead of re-deriving the stride multiply — RS insns
1421 -> 1181 (-16.9%), exact hold (116/0, blocks 12/12),
fn_diff IDENTICAL"; the NV table at `decomp/cwork/nv2/
table-266534.json` records baseline 116/0/12/12 and variant
116/0/12/12, decision keep). That history is evidence about the
runner, not about the record: the keep was measured under the
pre-repair tail-blind runner, under which the compiled form's
sibcall exit was abstracted exactly as a BL is now, so an exact
hold was the only outcome that runner could produce on this
path. The optimisation did not introduce the sibcall — the
source shape it optimised (a final `return ext_08309e10(…)`)
already compiled to one, in both twins — and no source on this
branch has touched the record since (§7). The NV keep neither
convicts nor clears the record; the asm + blob leg above does.

## §4 — 0x082d1942 — the shard's port defect: Rust-blob sibcall of the veneer 0x83091c0 on the mismatch path, plus a shared dropped tail

### §4.1 Stock structure (span 72 B)

Four callees by BL — 0x830a250 (entry, args a0–a3), 0x83091c0,
0x82d193c, 0x8309d20 — and two tail exits, both to veneers:

1. Null-link path: `bl 0x830a250` @0x082d1946; if word[a0] == 0,
   `pop.w {r4, r5, r6, lr}` @0x082d194e and exit
   `b.w 0x83091c0` @0x082d1952, with r0 = the 0x830a250 result
   and r1–r3 as the callee left them.
2. Matched path (word[a0] != 0 and word[a0+4] ==
   word[word[a0]+8]): after the field clear, the mid call
   `bl 0x83091c0` @0x082d196a (r0 = the 0x830a250 result,
   r1 = word[a0+4], r2 = 0, r3 = a3), the `bl 0x82d193c`
   (link + 0x10) and `bl 0x8309d20` (word[link+12]) calls, stock
   runs `mov r0, r4` @0x082d197e (r4 = link),
   `pop.w {r4, r5, r6, lr}` @0x082d1980 and exits
   `b.w 0x8309150` @0x082d1984.
3. Mismatch path (fields differ): the same mid call
   `bl 0x83091c0` @0x082d196a, then `cbz r6` to
   `pop {r4, r5, r6, pc}` @0x082d1988 — a BL + return.

### §4.2 What the C twin does (passes everywhere)

The C twin (Task GT sim candidate of record) carries the
null-link tail in return form (`return ext_083091c0(r0, r1, r2,
r3);` after the frame reloads) and the mid call as an ordinary
call on both the matched and mismatch paths. Its compiled blob
sibcalls 0x83091c0 on exactly one path — the null-link path
(`addw sp, sp, #0x804`; `pop.w {r4, r5, r6, r7, r8, sb, lr}`;
`b.w 0x83091c0` @blob 0x082d19d4) — which is stock's own tail
form on that path (§4.1 item 1), with stock-identical SP at the
branch. Everywhere else the C blob exits BL + return. Result:
c_status pass on all 93 comparable fn_diff cases.

### §4.3 What the Rust port does (the defect, exact mechanism)

The port's source is behaviourally identical to the C twin's
render except for how it leaves the mismatch path:

```rust
let mid = unsafe { ext_083091c0(first, head_field, 0, a3) };
if !matched {
    return mid;
}
```

`return mid` puts the mid call in tail position on the mismatch
path, and the compiled Rust blob sibcalls it there: the
mismatch block @rblob 0x082d199e (`movs r5, #0; movs r2, #0;
mov r3, sb; str r5, [r6]`) falls into the shared epilogue
`pop.w {r8, sb, fp}` @0x082d19a6 / `pop.w {r4, r5, r6, r7, lr}`
@0x082d19aa and exits `b.w 0x83091c0` @rblob 0x082d19ae.
The port's other two 0x83091c0 exits are not the defect: the
null-link sibcall at the same blob address is stock's own form
(§4.1 item 1, shared with the C blob), and the matched path
calls 0x83091c0 by BL @rblob 0x082d1970.

So the exact faulting path is: **link != 0, word[a0+4] !=
word[link+8] — the common case on formed inputs.** There stock
makes the mid call by BL with SP at entry − 16 (its
`push {r4, r5, r6, lr}` frame live) and the runner models the
return; the port instead tears its frame down and tail-branches
through the veneer 0x83091c0 (`bx ip` to the RAM-resident body
at 0x04003452), executing that body with SP restored to the
record's entry value. The body's stack-relative reads therefore
land 16 bytes off the frame stock presents, on caller-leftover
stack, and on formed cases the execution faults
(`UC_ERR_INSN_INVALID` / `UC_ERR_EXCEPTION` / unmapped read) or
does not return — never reaching the compared return at all.
Gate/fn_diff signature fits exactly: every one of the 61
divergent cases (33 corpus a + 28 corpus b) is c_status pass /
r_status nonreturn with one of those fault strings; the P1-J6
gate (Rust leg) records 26 such cases, first `case all-one:
fault: Invalid instruction (UC_ERR_INSN_INVALID)`. It is not a
relocation effect (the stock-entry diagnostic reproduces it),
not a source-semantics difference (the sources agree value for
value; only the compiled exit form differs), and not the
null-link tail (both blobs share that form and the C twin
passes through it). First pure port-only defect in the Block-4
shards: the C twin's frame-reload epilogue keeps its mid call
out of tail position; the port's direct `return mid` does not.

### §4.4 Secondary, shared: the matched-path tail 0x8309150 is dropped by BOTH sources

Neither source contains `ext_08309150`; both render the matched
path as a return of the link pointer after the 0x8309d20 call,
where stock tail-calls the veneer 0x8309150 (→ RAM body
0x04004924) with r0 = link (§4.1 item 2).
**FINDING — C:** item (a), the matched-path exit only.
**FINDING — Rust:** item (a), same evidence, secondary to §4.3.
Gate signature fits: the record's only 2 joint cases (corpus b
`b-arg2-4294967295` and `b-arg3-8`, both legs `r0 differs`) are
the cases where the stock side's tail execution of the
0x8309150 body returns a value different from the link pointer
the candidates return; on the remaining matched cases the
body's compared state coincides with returning the link.

## §5 — Notes (CLEAN, flagged as required)

### Note 1. Dispatch table — 0x081cc254 TBB, 8 entries — CLEAN both

The shard's only dispatch table: `tbb [pc, r3]` @0x081cc266,
r3 = (word[a0+0x10] & 0x7F) − 1 in 0..7, table bytes at
0x081cc26a = `11 1a 06 18 06 06 06 04` (byte offsets ×2 from
0x081cc26a), targets 0x081cc28c / 0x081cc29e / 0x081cc276 /
0x081cc29a / 0x081cc276 / 0x081cc276 / 0x081cc276 / 0x081cc272 —
all in-span case bodies returning 3-or-1 (the +0x28 word's
0x10-bit test), 5, 0, 4, 0, 0, 0, 2 respectively. The C twin's
switch reproduces the target list label for label
(`case 0: goto L081cc28c; case 1: goto L081cc29e; … case 7:
goto L081cc272;`) and the Rust port's match reproduces the
value list (0 ⇒ the bit test, 1 ⇒ 5, 3 ⇒ 4, 7 ⇒ 2, _ ⇒ 0);
the out-of-table values (0, >8 with the 0x10/0x20/0x40 specials
→ 6/7/8) are carried by both. The sweep filed the table's first
four bytes as a pool word (0x1a11f003) — that is the table, not
a literal pool; the record's one true pool-adjacent constant
is carried. CLEAN in both sources. No TBH exists in any span,
and no register-indirect transfer (`blx`/`bx` register form)
exists in any of the 60 spans.

### Note 2. Sibcall-shaped blob exits that reproduce stock's own tail form

Hand-verified real sibcall exits (SP restored, `pop {…, lr}`,
`b.w` to a callee) that are NOT findings — in each case stock
itself tail-calls the same target on the corresponding path and
the sources carry the call in return form with matching
arguments, so the compiled form matches stock's form:

- 0x0835f558, both blobs → 0x8366168: stock's negative-sbyte
  exit is `pop.w {r3, r4, r5, lr}` @0x0835f5b0, `ldr r1, [pc]`
  (pool 0x060D0223), `movs r2, #0`, `movs r0, #1`,
  `b.w 0x8366168` @0x0835f5ba; both sources end
  `return ext_08366168(1, 0x060D0223, 0, a3)`.
- 0x08365380, both blobs → 0x8342ba0: stock's closing exit is
  `add sp, #0xc; pop.w {r4, r5, lr}` @0x083653c8–ca,
  `b.w 0x8342ba0` @0x083653ce (r0 = pool base + 0x284,
  r1 = the saved [sp+4] word, r2 = 0xA, r3 = word[r5+8]); both
  sources end `return ext_08342ba0(base + 0x284, arg1v, 0xA,
  w2)`.
- 0x082e6690, Rust blob only → 0x8309de0: stock's closing exit
  (both length paths converge on it) is `add sp, #8;
  pop.w {r4, r5, r6, lr}` @0x082e66c8–ca, `b.w 0x8309de0`
  @0x082e66ce (split path: r0 = a0+0xC, r1 = a1+0xC, r2 = the
  uxth remainder; long path: r0 = a0, r1 = a1, r2 = a2); the
  port ends `return ext_08309de0(a0 + 0xC, a1 + 0xC, d, d)` /
  `return ext_08309de0(a0, a1, a2, h6)` — argument for argument
  in the registers the callee reads. The C blob exits this call
  BL + return. (§6: this record's testability class stands.)
- 0x082d1942, both blobs → 0x83091c0 on the null-link path
  only: stock's own form there (§4.1 item 1, §4.2).

### Note 3. 0x081f46e4 — Rust-blob sibcall on the u == 0 path only (note, not a finding)

Stock calls 0x81f45ac by BL mid-record (`bl 0x81f45ac`
@0x081f46f8, r0 = 0x14, r1 = the 0x81ed0f0 result u), then
conditionally calls 0x81ed10c and returns the 0x81f45ac result
by `pop {r3, r4, r5, pc}`. The Rust port's source has the same
structure, but on the u == 0 path the later conditional cannot
fire, so the compiler sibcalls the call on that path alone
(`ldr r8, [sp], #4; pop.w {r4, r5, r6, r7, lr}`;
`b.w 0x81f45ac` @rblob 0x081f472e); on the u != 0 path the blob
calls by BL @rblob 0x081f4708. Named here so the closing
accounting can see it. It is not counted a defect: the call
site carries no stack-passed argument in stock (no `str [sp]`
precedes the BL; the record's frame is `push {r3, r4, r5,
lr}` with no stack argument slots), the target is a plain
function (not a veneer), and no gated case diverges (gate
35/35, fn_diff IDENTICAL, joint_ab 0). The fix round may still
choose to force the BL form for uniformity; the asm leg does
not convict it.

### Note 4. Stack-passed arguments dropped at modelled calls (source notes, not gate causes)

Named here so the closing accounting can see the full
population; in each case the runner models the BL, so the drop
is invisible to every gate, and in each case the fix round for
the record's primary defect should restore the argument with
it: 0x08266534 (the current byte to the 0x8309e10 call — with
the r3 provenance swap of §3.1 — and the r5/r0 pair + r3 to the
loop path's 0x8309260 log call).

### Note 5. Constants the compare leg flagged, both non-findings

0x0835f558 Rust `miss_pool 0x90008`: the port carries the pool
word as `0x0009_0008` (underscore form), which the compare
regex does not tokenise; the C twin carries `0x00090008u`.
0x081cc254 both sources `miss_pool 0x1a11f003`: the TBB table
bytes of note 1, not a pool word. CLEAN in both sources.

## §6 — The 7 P1-J6 gate FAILs: asm-leg explanation

Joint-fail cases below are from the re-run of fn_diff corpora
a+b through the P1-J6 relocation setup (`joint_detail.py`); all
5 re-run records' P1-J6 tallies reproduced exactly.

| Record | P1-J6 class | Asm-explained? | Mechanism |
|---|---|---|---|
| 0x08266534 | C defect | YES — reclassified as compiled-form defect | Source level CLEAN in both (§3.1); BOTH compiled blobs sibcall the early log call 0x8309e10 (veneer to the RAM body at 0x04003a6c) where stock uses BL + return, with the frame torn down and stock's stack-passed current byte lost. 1 joint case, the steering case `joint@0826654e:arg0=0x4,arg1=0x0,arg2=0x2`: both legs candidate-nonreturn (`UC_ERR_INSN_INVALID` at entry geometry; did-not-return at cap in the gate geometry). Secondary source note: r3 provenance swap + dropped stack argument at that call (§3.1, §5 note 4). NV Phase-2 keep (a1528bd82) measured this compiled form exact-hold under the pre-repair runner — evidence about the runner, not a verdict (§3.2) |
| 0x082263f0 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.1): stock's sole exit tail-calls the sibling initialiser 0x82263bc (returns 0 / −1) after the 0x81e0c2c call; both sources return the 0x81e0c2c result. 97 joint cases: 95 `r0 differs` + 2 candidate-nonreturn (a0 = 0 cases, riding blob sibcall of 0x81e0c2c), both legs |
| 0x082d4a34 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.2): the sole-exit tail call to the finaliser 0x82d11a0 (r0 = a0, r1 = 6) is rendered as `return a0;`. 94 joint cases: 92 `r0 differs`, 2 `memory writes differ`, both legs |
| 0x0829bda2 | C defect | YES — confirmed, source-level | Genuine shared defect in BOTH sources (§2.3): the sole-exit tail call to the same finaliser 0x82d11a0 (r0 = a1, r1 = 0) is rendered as `return a1;`; the finaliser's count>1 branch still writes and calls. 82 joint cases: 80 `r0 differs`, 2 `memory writes differ`, both legs |
| 0x08279960 | testability | RECLASSIFIED — genuine shared defect, source-level | §2.4: the main exit's tail call to the sibling handler 0x8279918 (r0 = a0, r1 = 5, r2 = buf+9, r3 = alloc+4) is dropped in both sources, which return a0. 0 failures / 0 divergent / joint_ab 0 because the stock side's tail execution goes non-comparable on the lost cases (comparable 23/29, blocks 7/13 are that coverage) and coincides on the surviving ones — the K4 0x081d4440 shape. P1-J6's testability class does not survive; the overlay is real, the verdict is defect |
| 0x082e6690 | testability | YES — class stands, no defect | Sources CLEAN vs asm (both 0x81fd344 calls, both in-body 0x8309de0 calls, and the closing tail carried in return form with matching arguments — §5 note 2); the Rust blob's sibcall of 0x8309de0 reproduces stock's own tail form, the C blob exits BL + return. 0 failures, 0 divergent, joint_ab 0. Formed comparable collapses (3 of baseline 29) because the stock side tail-executes the 0x8309de0 copy body on formed pointers whose outcomes go non-comparable — a coverage property of a record whose exit is a copy tail, not a semantic difference. P1-J6's testability class confirmed; the K4/K5 reclassification shape (a second, dropped tail) was checked for explicitly and is absent — this record's only tail exit is the 0x8309de0 exit and both sources carry it |
| 0x082d1942 | port defect | YES — confirmed, mechanism named exactly | §4.3: the Rust port's `return mid` on the mismatch path (link != 0, fields differ) compiles to a sibling call of the veneer 0x83091c0 (→ RAM body 0x04003452) where stock BLs the mid call with its frame live and returns; the C twin keeps the call in BL form (frame-reload epilogue) and passes. All 61 divergent cases are c pass / r nonreturn (UC_ERR_INSN_INVALID / UC_ERR_EXCEPTION / unmapped / did-not-return). Secondary, shared: both sources drop the matched-path tail 0x8309150 (§4.4) — the record's 2 joint cases (`r0 differs`, both legs) |

## §7 — Git leg: the four baseline-regression records, per record

Question: did these records' sources, or their shared helpers /
callees, change on this branch since their ledger baselines were
recorded — and were the baselines measured under the pre-repair
tail-blind runner? Answer for all four: **no source change,
baselines under the pre-repair runner**.

- Branch commits (`main..HEAD` on `oz-expansion`, 50 commits)
  touching any of the 8 source files of 0x08266534 / 0x082263f0 /
  0x082d4a34 / 0x0829bda2, or `decomp/ledger.json`: **none**.
  (The same holds for the sources of 0x08279960, 0x082e6690,
  0x082d1942 and 0x0825fa00, checked the same way: none.)
- Last change per source (full history): the C twins of the
  four regression records live in the untracked
  `decomp/cwork/lz/csrc/` tree (Task IJ2/IJ3 readability
  rewrites of 2026-12-27/28 per their own headers, predating
  every baseline). Rust ports: 0x08266534 Task NV Phase 2
  (a1528bd82, 2026-12-29 — the optimisation keep of §3.2),
  0x082263f0 Task IR8 (080fcf4ee, 2026-12-28), 0x082d4a34
  Task IR6 (21f6ceae5, 2026-12-28), 0x0829bda2 Task IV3
  (98ff2bc2a, 2026-12-28). Nothing has touched any of the 8
  files since its baseline was recorded. (Same for the
  non-regression FAIL / FINDING records checked: 0x08279960
  Task IR6, f2ce1d806, 2026-12-28; 0x082e6690 Task IR9,
  2ee54586b, 2026-12-29; 0x082d1942 Task NC2-C, 4f88210ca,
  2026-12-29, its C twin Task GT, 9de57b256, 2026-12-25;
  0x0825fa00 Task IV2, f8a6311a2, 2026-12-28 — all pre-baseline
  or baseline-era, no branch commits.)
- Ledger baselines (the exact-hold references for this shard),
  all fw-opt-route standings (fw_opt_driver_rs.py) recorded
  2026-12-28/29: 0x082263f0 Task IR8, 45 comparable / 0
  failures / blocks 3/3; 0x082d4a34 Task IR6, 22/0/7/7;
  0x0829bda2 Task IV3, 21 comparable (per the P1-J6 gate
  baseline); 0x08266534 gate baseline 134 comparable, with the
  NV table's own runs at 116/0/12/12 (§3.2). Every one predates
  the runner repairs (Task OS tail-exec, formed-state
  modelling).
- Callees / shared helpers: the gate and fn_diff legs execute
  the STOCK bytes for every callee; a callee's candidate source
  cannot affect these records' verdicts (the P1-K3 §7 argument,
  unchanged). The branch's source-changing commits (P1-G / P1-L
  series / P2 fix commits) touch other records' files —
  verified for the 8 files above.

Verdict on the class, per record: **shared source-level
tail-drop defect** for the three (0x082263f0, 0x082d4a34,
0x0829bda2 — §2.1–§2.3); **compiled-sibcall** for 0x08266534
(§3); **formed-state artefact for none**; **baseline staleness
by source change for none**. The four records' defects were
present in the sources (and, for 0x08266534, in the compiled
form those sources produce under the standing recipes) when
their baselines were recorded. What changed between the
baseline runs and P1-J6 is the runner, not the sources: every
baseline is an fw-opt-route standing measured under the
pre-repair runner, which abstracted tail arrivals; under the
repaired runner all four fail exactly where the asm leg says
they should. The two remaining FAILs are answered the same way
where applicable: 0x08279960's defect (§2.4) was likewise
present at its IR6 baseline (29/0/13/13, pre-repair runner) and
0x082e6690 has no defect to explain (§6); 0x082d1942's port
defect (§4.3) was present in the NC2-C port when its baseline
(29/0/5/5, pre-repair runner) was recorded — the pre-repair
runner abstracted the port's sibcall arrival exactly as it
abstracted stock's tails.

## §8 — Per-record verdicts

Exit form is the stock exit; callees/pools are distinct counts
checked against both sources (all matched except as noted in
§2–§5). Blob exit is the compiled blob's exit form (fn_diff
compile path), C and Rust columns separately; "sibcall" entries
are the hand-verified exits of §2–§5.

| # | Record | Span B | Exit form (stock) | Callees | Pools | C | Rust | Blob exit (C) | Blob exit (Rust) |
|---|--------|-------:|-------------------|--------:|------:|---|------|---------------|---------------|
| 1 | 0x08362708 | 66 | pop {r3, r4, r5, r6, r7, pc} | 5 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 2 | 0x0833cab0 | 66 | pop {r4, pc} | 4 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 3 | 0x0829cc48 | 72 | pop {r3, r4, r5, r6, r7, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 4 | 0x08225fa0 | 96 | pop {r3, r4, r5, pc} | 2 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 5 | 0x082a9d28 | 56 | pop {r3, r4, r5, r6, r7, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 6 | 0x082b30e2 | 84 | pop {r4, pc} | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 7 | 0x081fcf2c | 110 | pop.w {r4, r5, r6, r7, r8, sb, pc} | 4 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 8 | 0x0829cbf8 | 72 | pop {r3, r4, r5, r6, r7, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 9 | 0x0821abdc | 62 | pop {r4, r5, r6, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 10 | 0x081dbc1c | 74 | pop {r3, r4, r5, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 11 | 0x0836258c | 56 | pop {r3, r4, r5, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 12 | 0x082a0d20 | 142 | pop {r4, r5, r6, pc} | 10 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 13 | 0x08266534 | 118 | pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc} | 3 | 5 | CLEAN (§3.1 note) | CLEAN (§3.1 note) | sibcall `b.w 0x8309e10` (defect, §3) | sibcall `b.w 0x8309e10` (defect, §3) |
| 14 | 0x082a6a00 | 52 | pop {r3, r4, r5, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 15 | 0x08264bd4 | 62 | pop {r4, pc} | 5 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 16 | 0x081dab64 | 68 | pop.w {r4, r5, r6, r7, r8, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 17 | 0x08279960 | 194 | pop.w {r4, r5, r6, r7, r8, sb, sl, pc}; tail b.w #0x8279918 | 10 | 6 | FINDING | FINDING | BL + return | BL + return |
| 18 | 0x082a5ab0 | 64 | pop {r4, r5, r6, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 19 | 0x08355214 | 106 | pop {r4, r5, r6, pc} | 3 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 20 | 0x082cf578 | 68 | pop.w {r3, r4, r5, r6, r7, r8, sb, pc} | 3 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 21 | 0x0835c4fc | 40 | pop {r3, pc} | 3 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 22 | 0x082d890c | 90 | pop {r4, r5, pc} | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 23 | 0x082a8278 | 56 | pop {r4, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 24 | 0x0821c3a8 | 74 | pop {r4, pc} | 3 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 25 | 0x0828f208 | 62 | pop {r4, r5, r6, pc} | 2 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 26 | 0x082263f0 | 44 | tail b.w #0x82263bc | 3 | 1 | FINDING | FINDING | sibcall `b.w 0x81e0c2c` (riding, §2.1) | sibcall `b.w 0x81e0c2c` (riding, §2.1) |
| 27 | 0x082dc472 | 122 | pop {r3, r4, r5, pc} | 4 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 28 | 0x082350c4 | 50 | ldr pc, [sp], #4 | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 29 | 0x081cffcc | 42 | pop {r4, pc} | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 30 | 0x082d2250 | 78 | pop {r3, r4, r5, pc} | 8 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 31 | 0x082a6ea4 | 52 | pop {r4, r5, r6, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 32 | 0x081f061c | 52 | pop {r4, r5, r6, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 33 | 0x081f46e4 | 40 | pop {r3, r4, r5, pc} | 3 | 0 | CLEAN | CLEAN | BL + return | sibcall `b.w 0x81f45ac` (u == 0 path only; note, §5 note 3) |
| 34 | 0x082a2698 | 108 | pop {r4, r5, r6, pc} | 4 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 35 | 0x08346e0c | 100 | pop.w {r3, r4, r5, r6, r7, r8, sb, pc} | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 36 | 0x082d52e8 | 46 | pop {r4, pc} | 1 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 37 | 0x081cc9d4 | 98 | pop {r4, pc} | 0 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 38 | 0x082a0fe0 | 80 | pop {r3, r4, r5, pc} | 4 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 39 | 0x082e28c4 | 54 | pop {r4, pc} | 3 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 40 | 0x0825fa00 | 92 | pop {r3, r4, r5, pc}; tail b.w #0x824aa70 | 6 | 3 | FINDING | FINDING | BL + return | BL + return |
| 41 | 0x081e95cc | 98 | pop {r4, r5, r6, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 42 | 0x081d00fc | 52 | pop {r4, r5, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 43 | 0x0835f558 | 104 | pop {r3, r4, r5, pc}; tail b.w #0x8366168 | 3 | 5 | CLEAN | CLEAN | sibcall `b.w 0x8366168` (stock form) | sibcall `b.w 0x8366168` (stock form) |
| 44 | 0x0828e2a0 | 56 | pop {r3, r4, r5, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 45 | 0x082476bc | 74 | pop {r4, r5, r6, r7, pc} | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 46 | 0x081e7d04 | 72 | pop {r4, r5, r6, pc} | 3 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 47 | 0x081ccf70 | 92 | pop {r4, r5, r6, pc} | 5 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 48 | 0x08365380 | 86 | pop {r4, r5, pc}; tail b.w #0x8342ba0 | 1 | 1 | CLEAN | CLEAN | sibcall `b.w 0x8342ba0` (stock form) | sibcall `b.w 0x8342ba0` (stock form) |
| 49 | 0x08359d14 | 40 | pop {r3, r4, r5, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 50 | 0x082b0c40 | 138 | pop.w {r4, r5, r6, r7, r8, pc} | 8 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 51 | 0x082d4a34 | 86 | tail b.w #0x82d11a0 | 2 | 0 | FINDING | FINDING | BL + return | BL + return |
| 52 | 0x082ba988 | 78 | bx lr | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 53 | 0x082e6690 | 84 | tail b.w #0x8309de0 | 3 | 2 | CLEAN | CLEAN | BL + return | sibcall `b.w 0x8309de0` (stock form) |
| 54 | 0x08358b58 | 42 | pop {r3, r4, r5, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 55 | 0x08230c26 | 54 | pop {r4, r5, pc} | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 56 | 0x082d1942 | 72 | pop {r4, r5, r6, pc}; tail b.w #0x83091c0; tail b.w #0x8309150 | 4 | 0 | FINDING (§4.4) | FINDING (§4.4) | sibcall `b.w 0x83091c0` (stock form, null-link path) | sibcall `b.w 0x83091c0` (defect, mismatch path, §4.3) |
| 57 | 0x08256e44 | 40 | pop {r4, r5, r6, pc} | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 58 | 0x082a0c48 | 50 | pop {r3, r4, r5, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 59 | 0x0829bda2 | 64 | tail b.w #0x82d11a0 | 2 | 0 | FINDING | FINDING | BL + return | BL + return |
| 60 | 0x081cc254 | 86 | bx lr (×8 case bodies); tbb [pc, r3] | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |

Counts: source verdicts — C: 54 CLEAN, 6 FINDING (0x082263f0,
0x082d4a34, 0x0829bda2, 0x08279960, 0x082d1942, 0x0825fa00) of 60;
Rust: 54 CLEAN, 6 FINDING (the same six records)
of 60. Blob leg: 2 records carry a hand-verified sibcall exit
that is a defect — 0x08266534 in both blobs (§3), 0x082d1942 in
the Rust blob only (§4.3) — 1 record carries a riding sibcall on
a source-convicted record (0x082263f0, both blobs, §2.1), 3
records carry sibcall exits that reproduce stock's own tail
form and are not defects (0x0835f558 and 0x08365380 in both
blobs, 0x082e6690 in the Rust blob — §5 note 2; 0x082d1942's
null-link sibcall in both blobs is likewise stock form), and 1
record carries a path-limited sibcall noted but not convicted
(0x081f46e4, Rust blob, §5 note 3). The remaining 53 records'
blobs exit BL + return in both sources on every path the sweep
could verify. One dispatch table exists in the 60 spans (TBB,
0x081cc254, 8 entries, §5 note 1); no TBH exists; no
register-indirect transfer exists in any span. Every direct
callee set and every literal-pool constant matched in both
sources except as noted in §2–§5.
