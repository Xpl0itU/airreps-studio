# ASM-AUDIT-P1K2 — static triple-source audit, OZ Phase 1-J2 Block-4 shard 2 (60 records)

Date: 2027-01-01. Auditor: OZ Phase 1-K2 worker (asm leg). AUDIT ONLY — nothing fixed.

## Population

The 60 records gated in Phase 1-J2 (`decomp/cwork/oz/p1j2/ext-assignment-shard2.json`,
verdicts in RESULTS-OZ-P1J2.md: 56 gate-PASS, 4 gate-FAIL), audited at the
committed state of branch `oz-expansion` @ 29e002ff5 (the state P1-J2 gated).
Worktree note: no tracked deletions or modifications were present in the
worktree at audit start (only untracked scratch directories, incl. sibling
phases' `p1j3/`/`p1l2/`); nothing needed restoring and nothing was touched.

## Method

Replicates ASM-AUDIT-P1K.md exactly, including its compiled-blob sibcall leg,
extended to the Rust blob (the tooling produces one for every record here):

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). All 60 spans
  swept to exactly their census size. Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  C twin and Rust port as cited per record in the P1-J2 fn_diff artefacts
  (`p1j2/fndiff-*.json` `record.c_src` / `record.rs_src`).
- Checklist per record: (a) every exit — return vs tail branch/call +
  target; (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried; (e) direct callee set.
- Blob leg: each C twin and each Rust port compiled through fn_diff's own
  compile path (`compile_candidates`, gcc13@-Os for C) and the compiled
  blob's exit form recorded — specifically whether a blob exits by a tail
  branch to a callee with SP restored early (the compiled-sibcall class,
  invisible at source level). Blob exits were classified on real code only;
  literal-pool bytes after a blob's final return are not code and were
  excluded by hand wherever a candidate branch fell in that region
  (0x08294a64 — the `b #0x8294f16` at blob 0x08294b34 is pool data, the
  real exit is a pop-pc return).
- Joint-fail leg: for the 4 P1-J2 gate FAILs the fn_diff corpora a+b were
  re-run through the P1-J2 relocation setup (`joint_detail.py`) to name
  every joint-fail case (both candidates fail vs stock, agree with each
  other) with its detail string. All four records' P1-J2 counts reproduced
  exactly (14 / 1 / 1+0 / 1+1).
- Extraction: `asm-audit-p1k2-scratch/audit_p1k2.py` (sweep + checklist),
  `asm-audit-p1k2-scratch/blob_p1k2.py` (C + Rust blob compile + exit
  form), `asm-audit-p1k2-scratch/compare2.py` (numeric-normalised
  callee/pool comparison), `asm-audit-p1k2-scratch/joint_detail.py`;
  per-record listings `dis_*.txt` / `blob_*.txt` / `rblob_*.txt`,
  machine checklist `checklist.json`, blob exits `blob_exits.json`.
  Every FINDING below was hand-verified against the raw disassembly
  before being written down.

## Headline result

- Source level: 59 of 60 records CLEAN in both sources. Callee sets match
  the asm in all 120 source checks (the only delta is 0x08270758, whose
  sources carry three callees that live in arm bodies beyond the census
  span, §2); every literal-pool constant is carried by both sources in
  every record except the TBB table word of 0x08270758, which is table
  data, not a constant (§2).
- One source-level FINDING, against BOTH sources: 0x08270758, items
  (a)+(b)+(e) — a TBB dispatch arm whose body both sources render as a
  stub (§2). P1-J2 classified this record "testability"; the asm leg
  reclassifies it as a genuine shared defect (§5).
- Blob leg: exactly 3 records have a compiled-blob sibcall exit.
  0x08236162 sibcalls in BOTH blobs on its a0==0 path and is the second
  defect (§3); 0x081d6d98 sibcalls in both blobs on one path but is a
  gate-PASS record with no divergent case anywhere (§4 note 1). The
  remaining 57 records' C and Rust blobs exit BL + return.
- No register-indirect branch/call exists inside any of the 60 spans
  (`bx lr` returns excepted). One TBB table exists (0x08270758, §2).
- All 4 P1-J2 gate FAILs are explained by the asm leg (§5): two are
  reclassified as genuine shared defects (0x08270758 source-level,
  0x08236162 compiled-sibcall), and the two joint-fail records
  (0x082fcbe4, 0x0835833c) are formed-state/stock-side artefacts — no
  asm-visible shared defect exists in either (§5).

## §2 — FINDING: 0x08270758 (C and Rust), items (a) + (b) + (e) — TBB arm body missing

Sources: C `cwork/lz/csrc/app_fn_08270758.c`; Rust
`src/rust/fn_08270758.rs`. Census span 120 B — the span truncates this
record: its literal pool sits at 0x08270878–0x0827088c and two of its
four dispatch arms lie entirely above the span end (0x082707d0).

Stock prologue calls `bl 0x081fc2e4` @0x0827076e (args
r0 = pool 0x0830F809, r1 = pool 0x06044B58, r2 = 2, r3 = a0); if
a0 == 0 it then calls `bl 0x081fc7fc` @0x0827077e (r1 = pool
0x060D52C5 + 0x53, r3 = 0x5D). It then dispatches on
`code = byte[a1] − 1`, range-checked ≤ 3 @0x08270786–8a, via
`tbb [pc, r3]` @0x0827078c (bytes `dfe803f0`), table at 0x08270790,
4 byte entries `39 02 20 3f` — data, not code (the linear sweep
desynchronises over 0x08270790–93; the "pool word" 0x3F200239 at
0x08270790 is the four table bytes). Targets (table base 0x08270790
+ 2×entry), each hand-verified against the block that follows it:

```
code 0 (byte 1): 0x08270802  cbz r4 → 0x08270872 (return a0==0 ? 0); else bl 0x08279f18, return 0
code 1 (byte 2): 0x08270794  clamp halfword[a0+0x1a] to 0x2A0, bl 0x0827a028, bl 0x081fd558 (r0 = pool 0x20150000)
code 2 (byte 3): 0x082707d0  bl 0x0827a028, bl 0x082665c0 (r0 = sub+0x44, r2 = 0x29), bit test → bl 0x082706a4, bl 0x081fd558 (r0 = pool 0x20160000)
code 3 (byte 4): 0x0827080e  the long arm below
```

The code-3 arm body at 0x0827080e–0x08270874 is a full block, not a
stub: it loads p = word[a1+8], h6 = halfword[p+6], h4 = halfword[p+4],
builds a 0x88-byte stack struct at sp+0x88 and a second at sp+0xC,
stores a byte flag through pool pointer 0x14241420 (`strb r3, [r7]`
@0x08270828, cleared @0x0827086e), and calls `bl 0x082665c0` twice
(@0x0827082a, @0x08270834), `bl 0x08309de0` @0x0827084c and
`bl 0x0826e820` @0x08270868, exiting via `b 0x082707ca` with r0 = the
last callee's result.

**FINDING — C:** items (a) + (b) + (e). The twin's switch reproduces
codes 1 and 2 faithfully and code 0's non-null path, but its
`default:` arm (code 3) performs only the arm's first two loads
(`p`, `h6`, `h4`, both then cast to void) and returns `r0v` — the
result of the prologue's `ext_081fc2e4`. None of the arm's four
callees (0x082665c0, 0x08309de0, 0x0826e820) is called, none of its
stores happens, and the return value is wrong. Sub-finding, same
arm family: on code 0 with a0 == 0, stock branches to 0x08270872
(`mov r0, r4` — returns 0), while the twin returns `r0v`, by then
the result of `ext_081fc7fc`.
**FINDING — Rust:** items (a) + (b) + (e), same evidence. The port's
`_ =>` arm mirrors the C stub (its own comment: "The C's two reads
whose values are discarded") and its `0 =>` arm returns
`tracked_result` on obj == 0. No `ext_08309de0` / `ext_0826e820`
exists in either source.

This is the gate failure P1-J2 recorded: the formed joint-steering
case `joint@0827078c:fld1:0=0x4,ptr(arg0)+0=0x30000100` (byte[a1] = 4
is exactly code 3) fails `r0 differs` for both legs, in fn_diff
corpus a as well as at the gate (reproduced, §5).

## §3 — Blob leg: 0x08236162 — compiled sibcall in BOTH blobs (a0==0 path)

Source level this record is CLEAN in both sources — exits, callee
set (3) and the stack pair-table constants all match the asm
hand-verified slot by slot (frame+956 ≡ sp+4; the 0x3E80 word is
both the [sp+0x24] table entry and the live r3 argument of
`bl 0x081d96b0` @0x082361ac in stock and in both sources). The
defect exists only in the compiled blobs' exit form on the
a0 == 0 path, the Phase 1-H mechanism of ASM-AUDIT-P1K §3:

Stock a0 == 0 path is a true BL + return: `movs r2, #1; mov r0, r2;
bl 0x082360ec` @0x0823616c–6e, then `add sp, #0x3c; pop {r4, r5, pc}`
@0x08236172–74.
The compiled C blob exits that path by sibling call: `addw sp, sp,
#0x804` @blob 0x08236172, `pop.w {r4, r5, lr}` @0x08236176 (bytes
`bde83040`), `b.w 0x82360ec` @0x0823617a (bytes `fff7b7bf`) — SP
fully restored before the branch.
The compiled Rust blob exits the same path from its out-of-line
frameless block: `movs r0, #1; movs r1, #0; movs r2, #1`
@rblob 0x082362e6–ea, `b.w 0x82360ec` @0x082362ec (bytes
`fff7febe`) — no frame was ever pushed on that path, so the branch
is the exit.
Under the runner a non-call exit is not abstracted (Task OS repair
of the NX blind spot), so the real callee 0x082360ec executes
against candidate state where stock's BL form is modelled — and
the gate signature lands exactly there: `case arg0=0x0: r0 differs`
for both legs, reproduced in fn_diff corpora a and b
(`a: arg0=0x0`, `b: b-arg0-0`, both `r0 differs`, §5).
Verdict: no source-level asm disagreement; the defect is the
compiled-sibcall class in both twins' compiled forms. P1-J2
classified this record "testability"; the asm leg reclassifies it.

## §4 — Notes (CLEAN, flagged as required)

### Note 1. 0x081d6d98 — span 184 B — C CLEAN, Rust CLEAN (blob sibcall form, no divergence)

Both compiled blobs exit one path by sibling call to the log
veneer: C blob `pop.w {r4, r5, r6, lr}` @0x081d6ed2 (bytes
`bde87040`), `b.w 0x8309260` @0x081d6ed6 (bytes `32f1c3b9`); Rust
blob likewise `b.w 0x8309260` @0x081d6f90, SP restored early. The
C twin's second `ext_08309260` call is a source-level
`return ext_08309260(...)` and the Rust port mirrors it. Stock's
exit is BL + return (`bl 0x08309260` @0x081d6e48 with five stack
arguments built at [sp..sp+0x10], then `add sp, #0x28; pop {r4, pc}`),
so the form is the §3 shape — but this record is gate-PASS with
fn_diff IDENTICAL and joint_fail 0 on every corpus: no case in any
corpus diverged. Recorded as a sibcall-shaped blob exit on a PASS
record, not a convicted finding; it is the one place in this shard
where the sibcall form is carried into a placed candidate without
an observed failure.

### Note 2. 0x081ca76c / 0x081ca518 — spans 464 / 596 B — CLEAN both (soft-FP cluster, cross-row folds)

The population's two compiler soft-float records. 0x081ca76c's
span branches below itself (5 unconditional + 8 conditional
branches to 0x081ca5f6 / 0x081ca762 / 0x081ca74c / 0x081ca710 /
0x081ca6b4, inside the sibling row 0x081ca518's span): those are
the shared pack tail and helper blocks of the FP cluster, which
both sources reproduce as internal blocks of the folded unit (the
C twin's header documents the Task HY cross-row fold; worklist
`tail_exits = 1` is this fold, not an NX tail — no callee is
involved and both sources contain the target blocks). 0x081ca518's
10 in-span "exits" are the cluster's shared epilogues (plain and
IT-predicated `pop {r4, r5, r6, pc}` / `bx lr`), likewise folded in
both sources. No direct callees and no literal pools exist in
either span. CLEAN in both sources.

### Note 3. 0x081ccd94 / 0x081ccd18 / 0x081ccdbc — spans 36 / 36 / 32 B — CLEAN both

Each has three plain `bx lr` exits (r0 = 0 and two r0 = −1 paths)
and one pool word (0x0830C368, a data-table base indexed
`ldr.w r3, [r3, r0, lsl #2]` — a data load, not a TBB). No callees,
no tails. Both sources render the same three return paths — the
same shape as ASM-AUDIT-P1K §4 note 3. CLEAN in both.

### Note 4. 0x081cea98 — span 40 B — CLEAN both (two-exit leaf, pool past span end)

Two `bx lr` exits (r0 = 0 @0x081ceab8, r0 = −1 @0x081ceabe), no
callees. Its two literal pools sit just past the census span end
(0x0830C4AF, the record-table base used by the `mla` @0x081ceaa0,
and 0xA20C0004, the store-offset word loaded @0x081ceab2); both
constants are carried verbatim by both sources. CLEAN in both.

## §5 — The 4 P1-J2 gate FAILs: asm-leg explanation

Joint-fail cases below are from the re-run of fn_diff corpora a+b
through the P1-J2 relocation setup (`joint_detail.py`); all four
records' P1-J2 tallies reproduced exactly.

| Record | P1-J2 class | Asm-explained? | Mechanism |
|---|---|---|---|
| 0x08270758 | testability | YES — reclassified as defect | Genuine shared source defect in BOTH sources (§2): the TBB code-3 arm body (0x0827080e–74, four calls + struct/flag stores) is rendered as a two-load stub returning the prologue callee's result. The one joint case is that arm: corpus a `joint@0827078c:fld1:0=0x4,ptr(arg0)+0=0x30000100: r0 differs` (both legs). The blocks drop (4/6) is the census span truncating the record at 120 B — two arms and the pool live above the span — but the failure itself is the stub, not the geometry |
| 0x08236162 | testability | YES — reclassified as defect | Compiled-sibcall class in BOTH compiled blobs on the a0==0 path (§3); source level CLEAN. Joint cases: corpus a `arg0=0x0: r0 differs`, corpus b `b-arg0-0: r0 differs`, both legs both corpora |
| 0x082fcbe4 | C defect | YES — as formed-state artefact, not a defect | No asm-visible shared defect: every stock call, store offset and the pool global (0x142470A4) verified identical in both sources slot by slot (frame+784 ≡ sp; six published words at out+396..420 from sp+0x48/0x6C/0x94/0xB8/0x0/0x24, the conditional sixth on first-callee result == 6, return = second 0x082F7E20 result). All 14 joint cases are corpus-b pointer-graduation cases — `b-stackgrad-self`, `b-stackgrad-ptr`, `b-gradptr-a{0..3}-{1,4,20}` — every one `memory writes differ (['win_14000000'])` for both legs: they place argument pointers inside the RAM window, where the harness's callee/stack modelling, not the record's semantics, produces the write set. Gate corpus passes in full (35/35, exact_hold True). The record's P1-J2 "C defect" class does not survive the asm leg |
| 0x0835833c | C defect | YES — as formed-state artefact, not a defect | No asm-visible shared defect: the whole span hand-verified against both sources, including the register-leftover argument discipline both sources track explicitly (r2/r3 into `bl 0x0835E814` on all three entry paths; r3 = 0x4E2 and the sp-relative leftovers into `bl 0x0834BC10`; r6 = a0+0x50 post-increment pointer into `bl 0x0835E6F4`; pool constant 0x060CD8D9 carried by both). The single joint case is corpus b `b-stackgrad-self: r0 differs` (both legs) — the self-referential formed case, whose self-pointer resolves into the stock-side window. Gate corpus passes in full (38/38, exact_hold True). The record's P1-J2 "C defect" class does not survive the asm leg |

## §6 — Per-record verdicts

Exit form is the stock exit; callees/pools are distinct counts
checked against both sources (all matched, §headline). Blob exit
is the compiled blob's exit form (fn_diff compile path), C and
Rust columns separately.

| # | Record | Span B | Exit form (stock) | Callees | Pools | C | Rust | Blob exit (C) | Blob exit (Rust) |
|---|--------|-------:|-------------------|--------:|------:|---|------|---------------|---------------|
| 1 | 0x0828b230 | 72 | pop {r4, r5, pc} | 4 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 2 | 0x08251160 | 72 | pop {r4, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 3 | 0x082207cc | 56 | pop {r4, r5, pc} | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 4 | 0x081cef2c | 38 | pop {r3, pc} | 2 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 5 | 0x081cea98 | 40 | bx lr×2 | 0 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 6 | 0x0822d1fc | 454 | pop.w {r4, r5, r6, r7, r8, pc} | 12 | 10 | CLEAN | CLEAN | BL + return | BL + return |
| 7 | 0x08264e64 | 86 | pop {r4, pc} | 5 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 8 | 0x0828f67c | 114 | pop {r4, r5, pc} | 3 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 9 | 0x08257b20 | 180 | pop.w {r4, r5, r6, r7, r8, pc} | 8 | 6 | CLEAN | CLEAN | BL + return | BL + return |
| 10 | 0x08246fb4 | 56 | pop {r4, r5, pc} | 1 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 11 | 0x08294a64 | 158 | pop.w {r4, r5, r6, r7, r8, pc} | 6 | 5 | CLEAN | CLEAN | **sibcall** `b.w 0x8294f16` | BL + return |
| 12 | 0x0827ab5c | 84 | pop {r4, r5, pc} | 2 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 13 | 0x0826eba0 | 114 | pop {r4, r5, r6, r7, pc} | 8 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 14 | 0x081cea18 | 68 | pop {r4, r5, pc} | 1 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 15 | 0x081ce970 | 70 | pop {r4, pc} | 1 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 16 | 0x081ce9c4 | 70 | pop {r4, pc} | 1 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 17 | 0x0828f704 | 72 | ldr pc, [sp], #4 | 3 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 18 | 0x081d6d98 | 184 | pop {r4, pc} | 2 | 5 | CLEAN | CLEAN | **sibcall** `b.w 0x8309260` (sp early) | **sibcall** `b.w 0x8309260` (sp early) |
| 19 | 0x081ccd94 | 36 | bx lr×3 | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 20 | 0x081ccd18 | 36 | bx lr×3 | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 21 | 0x081ccdbc | 32 | bx lr×3 | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 22 | 0x082840a4 | 64 | pop {r4, pc} | 4 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 23 | 0x08294bc0 | 58 | pop {r4, r5, pc} | 3 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 24 | 0x08297efc | 60 | ldr pc, [sp], #4 | 3 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 25 | 0x08218d80 | 102 | pop {r4, pc} | 1 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 26 | 0x082cac18 | 192 | pop {r4, r5, r6, r7, pc} | 8 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 27 | 0x081cebb4 | 46 | pop {r4, pc} | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 28 | 0x081d5cf0 | 126 | ldr pc, [sp], #4 | 5 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 29 | 0x083536a4 | 266 | pop {r4, r5, r6, r7, pc} | 6 | 11 | CLEAN | CLEAN | BL + return | BL + return |
| 30 | 0x081e7abc | 158 | pop {r4, r5, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 31 | 0x081ca76c | 464 | pop {r4, r5, r6, pc} + popgt {r4, r5, r6, pc} + 5 tail b.w + 8 cond tail | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 32 | 0x081f0b4c | 158 | pop.w {r4, r5, r6, r7, r8, pc} | 7 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 33 | 0x08270758 | 120 | pop.w {r4, r5, r6, r7, r8, sb, pc} + TBB | 4 | 5 | **FINDING** (a)+(b)+(e) | **FINDING** (a)+(b)+(e) | BL + return | BL + return |
| 34 | 0x0827acc0 | 144 | pop.w {r4, r5, r6, r7, r8, pc} | 5 | 4 | CLEAN | CLEAN | BL + return | BL + return |
| 35 | 0x081cbee4 | 60 | pop {r4, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 36 | 0x082fd580 | 66 | pop {r4, r5, r6, r7, pc} | 3 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 37 | 0x081ca518 | 596 | pop {r4, r5, r6, pc}×7 + popgt {r4, r5, r6, pc} + pople {r4, r5, r6, pc} + bx lr | 0 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 38 | 0x081e5378 | 122 | pop {r4, pc} | 2 | 2 | CLEAN | CLEAN | BL + return | BL + return |
| 39 | 0x081d5808 | 90 | ldr pc, [sp], #4 | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 40 | 0x0823c6e2 | 66 | pop {r4, r5, r6, r7, pc} | 5 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 41 | 0x0821ab20 | 86 | pop {r4, pc} | 4 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 42 | 0x08218f68 | 76 | pop {r4, r5, r6, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 43 | 0x082fcbe4 | 78 | pop {r4, r5, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 44 | 0x08240b68 | 46 | pop {r4, r5, r6, r7, pc} | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 45 | 0x081f3aa4 | 268 | pop.w {r4, r5, r6, r7, r8, sb, pc} | 6 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 46 | 0x0834ab7c | 72 | pop {r4, r5, r6, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 47 | 0x082433ca | 108 | pop {r4, r5, pc} | 3 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 48 | 0x08236162 | 92 | pop {r4, r5, pc} | 3 | 0 | CLEAN (source); blob defect §3 | CLEAN (source); blob defect §3 | **sibcall** `b.w 0x82360ec` (sp early) | **sibcall** `b.w 0x82360ec` |
| 49 | 0x081f67d4 | 96 | pop {r4, r5, pc} | 3 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 50 | 0x0823ff24 | 58 | pop {r4, r5, pc} | 4 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 51 | 0x0829afd0 | 338 | pop {r4, r5, r6, r7, pc} | 1 | 29 | CLEAN | CLEAN | BL + return | BL + return |
| 52 | 0x0835833c | 186 | pop {r4, r5, r6, pc} | 6 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 53 | 0x081cc65c | 106 | pop {r4, r5, r6, pc} | 7 | 3 | CLEAN | CLEAN | BL + return | BL + return |
| 54 | 0x0823920c | 108 | pop {r4, r5, pc} | 2 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 55 | 0x08245044 | 62 | ldr pc, [sp], #4 | 1 | 0 | CLEAN | CLEAN | BL + return | BL + return |
| 56 | 0x0823ba54 | 88 | pop {r4, r5, r6, pc} | 4 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 57 | 0x0833a06c | 156 | pop {r4, pc} | 5 | 5 | CLEAN | CLEAN | BL + return | BL + return |
| 58 | 0x0834ae68 | 54 | ldr pc, [sp], #4 | 2 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 59 | 0x081ce838 | 44 | pop {r4, pc} | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |
| 60 | 0x081ce8a0 | 44 | pop {r4, pc} | 0 | 1 | CLEAN | CLEAN | BL + return | BL + return |

Counts: 120 source-verdicts — 118 CLEAN, 2 FINDING (0x08270758
against both sources, items (a)+(b)+(e)). Blob leg: 3 records
with a sibcall exit of 60 — 0x08236162 in both blobs (defective,
the P1-J2 gate failure, §3) and 0x081d6d98 in both blobs (no
divergence observed, §4 note 1); the other 58 records' blobs exit
BL + return in both sources (0x08294a64's candidate pool branch
hand-excluded, §Method). No TBB/TBH exists in any span except
0x08270758's, whose code-3 arm is the §2 finding. No
register-indirect branch/call exists inside any span. Every
direct callee and every literal-pool constant matched in both
sources in all 60 records, except as noted in §2.

Scratch (extraction scripts, checklist JSON, blob-exit JSON,
per-record stock and C/Rust blob listings):
`decomp/cwork/oz/asm-audit-p1k2-scratch/` (uncommitted working files).

## Verdict summary

| Population | Records | C | Rust |
|------------|--------:|---|------|
| P1-J2 gate-PASS | 56 | CLEAN ×56 | CLEAN ×56 |
| P1-J2 gate-FAIL | 4 | FINDING ×1 (0x08270758); blob-sibcall defect ×1 (0x08236162); CLEAN ×2 (0x082fcbe4, 0x0835833c — joint fails are formed-state artefacts, §5) | FINDING ×1 (0x08270758); blob-sibcall defect ×1 (0x08236162); CLEAN ×2 (0x082fcbe4, 0x0835833c) |

Records clean in both sources at source level: 59 of 60.
Findings by source: C 1, Rust 1 (both 0x08270758), plus 1
compiled-sibcall defect carried by both sources' blobs
(0x08236162) that is invisible at source level, and 1
sibcall-shaped blob exit on a PASS record (0x081d6d98, note
only). All 4 gate FAILs asm-explained (§5): 2 reclassified as
genuine shared defects, 2 reclassified as formed-state artefacts
with no asm-visible defect.
