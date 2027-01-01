# ASM-AUDIT-P1K — static triple-source audit, OZ Phase 1-J Block-4 shard 1 (60 records)

Date: 2027-01-01. Auditor: OZ Phase 1-K worker (asm leg). AUDIT ONLY — nothing fixed.

## Population

The 60 records gated in Phase 1-J (`decomp/cwork/oz/p1j/ext-assignment-shard1.json`,
verdicts in RESULTS-OZ-P1J.md: 54 gate-PASS, 6 gate-FAIL), audited at the
committed state of branch `oz-expansion` @ f13626c36 (the state P1-J gated).
Worktree note: uncommitted edits to `decomp/src/app/081c/app_fn_081cd8ec.c`
and `decomp/src/rust/fn_081dd528.rs` (a sibling phase's in-flight fix)
appeared in the worktree at 00:42 UTC, after this audit's extraction ran
(00:41 UTC); all evidence below is the pre-edit HEAD state. The edits are
modifications, not deletions/reverts, and were left untouched.

## Method

Replicates ASM-AUDIT-P1F.md exactly, plus the Phase 1-H blob leg:

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). All 60 spans
  swept to exactly their census size. Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  C twin and Rust port as cited per record in the P1-J fn_diff artefacts
  (`p1j/fndiff-*.json` `record.c_src` / `record.rs_src`).
- Checklist per record: (a) every exit — return vs tail branch/call +
  target; (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried; (e) direct callee set.
- Blob leg (the Phase 1-H addition): each C twin compiled through
  fn_diff's own compile path (gcc13@-Os, the P1-H `check_blob.py` route)
  and the compiled blob's exit form recorded — specifically whether the
  blob ends in a tail branch to its final callee with SP restored early
  (the compiled-sibcall class, invisible at source level). Blob exits
  were classified on real code only; literal-pool bytes after a blob's
  final return are not code and were excluded by hand wherever a
  candidate branch fell in that region (0x081e5678, 0x081ed7f0,
  0x0825e0ec, 0x0828b604 — all four hand-verified as pool data, real
  exits are pop-pc returns).
- Extraction: `asm-audit-p1k-scratch/audit_p1k.py` (sweep + checklist),
  `asm-audit-p1k-scratch/blob_p1k.py` (blob compile + exit form);
  per-record listings `dis_*.txt` / `blob_*.txt`, machine checklist
  `checklist.json`, blob exits `blob_exits.json`. Every FINDING below
  was hand-verified against the raw disassembly before being written
  down.

## Headline result

- Source level: 59 of 60 records CLEAN in both sources. Callee sets
  match the asm in all 120 source checks; every literal-pool constant
  is carried by both sources in every record except the TBB table
  word of 0x0828b604, which is table data, not a constant (§4).
- One source-level FINDING, against BOTH sources: 0x081f8d70, items
  (a)+(e) — the NX tail class (§2). P1-J classified this record
  "testability"; the asm leg reclassifies the gate failure as a
  genuine defect (§5).
- Blob leg: exactly 4 of 60 compiled C blobs exit by sibling call.
  Three are the P1-J C-defect records (0x081cd8ec, 0x081fd3f4,
  0x0825a0fc — §3); the fourth is 0x081cd7f0, whose stock exit is
  itself that tail branch, so the form is reproduced, not defective
  (§4 note 1). The remaining 56 blobs exit BL + return.
- No register-indirect branch/call exists inside any of the 60 spans
  (`bx lr` returns excepted). One TBB table exists (0x0828b604, §4).
- All 6 P1-J gate FAILs are explained by the asm leg (§5).

## §2 — FINDING: 0x081f8d70 (C and Rust), items (a) + (e) — NX tail class

Sources: C `cwork/lz/csrc/app_fn_081f8d70.c`; Rust
`src/rust/record_key_accept_check__081f8d70.rs`. Span 184 B.

Stock is a key dispatch: it logs via `bl 0x08309260` @0x081f8d84, then
compares the halfword at [a0+4] against 0x200, 0x201, 0x20E, 0x20F,
0x220, 0x240, 0x250. On any other value it returns 0
(`pop {r4, r5, pc}` @0x081f8db2). On each accepted key it tears the
frame down (`add sp, #0xc; pop.w {r4, r5, lr}` — LR, not PC) and
exits by unconditional tail branch to a distinct handler entry below
the record, with (r0, r1) = (a0, a2). Worklist `tail_exits = 7`
confirmed from the bytes:

```
key 0x200: pop.w {r4, r5, lr} @0x081f8dda; b.w 0x081f8a94 @0x081f8dde (bytes fff759be)
key 0x201: pop.w {r4, r5, lr} @0x081f8de8; b.w 0x081f8afe @0x081f8dec (bytes fff787be)
key 0x20e: pop.w {r4, r5, lr} @0x081f8df6; b.w 0x081f8bba @0x081f8dfa (bytes fff7debe)
key 0x20f: pop.w {r4, r5, lr} @0x081f8e04; b.w 0x081f8bfa @0x081f8e08 (bytes fff7f7be)
key 0x220: pop.w {r4, r5, lr} @0x081f8dcc; b.w 0x081f8c54 @0x081f8dd0 (bytes fff740bf)
key 0x240: pop.w {r4, r5, lr} @0x081f8e12; b.w 0x081f8c94 @0x081f8e16 (bytes fff73dbf)
key 0x250: pop.w {r4, r5, lr} @0x081f8e20; b.w 0x081f8cc4 @0x081f8e24 (bytes fff74ebf)
```

The targets are full function entries, hand-verified: 0x081f8a94
begins `push {r3, r4, r5, lr}` and calls 0x081f4214 with r1 = 0x200;
0x081f8c54 begins `push {r3, r4, r5, lr}` and calls 0x081f4214 with
r1 = 0x220. The record pointer is the handlers' first argument, not
the record's return value.

**FINDING — C:** items (a) + (e). The C twin renders every accepted
key as `return a0;` (switch cases 0x200/0x201/0x20E/0x20F/0x220/
0x240/0x250 fall to `return a0`). It never reaches any of the seven
handler entries; the handlers are callees in tail position that no
source performs.
**FINDING — Rust:** items (a) + (e), same evidence. The port's match
returns `record` for the same seven keys; no tail transfer. Both
sources' headers state the wrong model ("returning the record
pointer for an accepted key").

## §3 — Blob leg: the compiled-sibcall class (Phase 1-H mechanism)

In all three P1-J C-defect records the source-level checklist is
CLEAN — exits, tables, pools and callee set all match — and the
defect exists only in the compiled C blob's exit form, exactly the
invisibility class RESULTS-OZ-P1H established: GCC sibling-calls the
twin's final call; under the runner a non-call exit is not
abstracted, so the real callee executes with the candidate's stack
state instead of the modelled return (Task OS repair of the NX
blind spot). In each record stock passes argument material on the
stack to that final callee.

### 3.1 0x081cd8ec — span 2,030 B — blob sibcall to 0x08309260, stack arguments

Stock final call: `bl 0x08309260` @0x081ce0d0, preceded by stack
arguments `str r2, [sp]` @0x081ce090 / `strd r1, r0, [sp, #4]`
@0x081ce0be (and the twin block at 0x081ce08c–92), then
`add sp, #0x34; pop.w {r4, …, pc}` @0x081ce0d4–d6 — a true BL +
return. The C twin's final action (HEAD) is
`r0 = ext_08309260(r0, r1, r2, r3);` followed by non-volatile frame
reloads and `return r0;`. The compiled blob's ONLY exit is the
sibcall: stack-arg stores `str r2, [sp, #0x3a8]` /
`str r1, [sp, #0x3b0]` @blob 0x081ce34a/44, then
`addw sp, sp, #0x804` @0x081ce352, `pop.w {r4, …, lr}`
@0x081ce356 (bytes `bde8f04f`), `b.w 0x8309260` @0x081ce35a
(bytes `3af181bf`). The target 0x08309260 is a long-branch veneer
(`push {r0}; ldr r0, [pc] = 0x040039c5; mov ip, r0; pop {r0};
bx ip`), so the real RAM-resident callee executes reading its
stack arguments from caller-leftover stack at the restored SP.
fn_diff signature matches: C twin 102 nonreturn + 4 fail in
corpus a (128 divergent in b), Rust passes all.

### 3.2 0x081fd3f4 — span 48 B — blob sibcall to 0x08267b0a, stack struct

Stock builds a 0x18-byte stack-passed struct (`strd r1, r2, [sp]`
@0x081fd406, `strd r4, r3, [sp, #8]` @0x081fd402,
`str r3, [sp, #0x14]` @0x081fd400) and calls `bl 0x08267b0a`
@0x081fd416, then `add sp, #0x1c; pop.w {r4, lr}; add sp, #4;
bx lr` @0x081fd41a–22 — true BL + return. The compiled blob ends
`addw sp, sp, #0x804` @0x081fd428, `pop {r4, r5, r6}` @0x081fd42c,
`b.w 0x8267b0a` @0x081fd42e (bytes `6af06cbb`) — SP restored
before the branch, so the callee reads its struct from
caller-leftover stack. fn_diff: C twin fails all 107 cases, Rust
passes all.

### 3.3 0x0825a0fc — span 72 B — blob sibcall to 0x08259ef4, stack-struct pointer

Stock builds an 11-byte struct at sp+4 (`stm r3!, {r0, r1}`
@0x0825a10c, `strh`/`strb` @0x0825a112–14, `strb.w r5, [sp, #0xb]`
@0x0825a116) and calls `bl 0x08259ef4` @0x0825a13c with
(r0 = a0, r1 = sp+4, r2 = 0xb), then `add sp, #0x14;
pop {r4, r5, pc}` @0x0825a140–42. The compiled blob exits
`pop.w {r4, …, lr}` @0x0825a178 (bytes `bde8f047`),
`movs r2, #0xb` @0x0825a17c, `b.w 0x8259ef4` @0x0825a17e
(bytes `fff7b9be`). In the blob the struct pointer is the
candidate-frame literal r1 = 0x0830AC00 (pool word @0x0825a198);
the sibcall makes the runner execute the real callee against
candidate-frame state where the BL form would have been
abstracted to a modelled return. fn_diff: C twin 96 nonreturn +
11 fail, Rust passes all.

### 3.4 0x081dd528 — the port-defect record: sibcall class on the Rust side

Source level this record is CLEAN in both sources: stock's three
paths converge on the shared block at 0x081dd55c ending
`bl 0x081cd310` @0x081dd562 + `add sp, #0x1c; pop {r4, …, pc}`
@0x081dd566–68; callee set (8) and pool constants (9) match both
sources; no tables, no register-indirect, single return exit.
The C twin's compiled blob exits BL + return (verified) and the
C twin passes fn_diff. The HEAD Rust port renders all three exits
as a bare `return ext_081cd310(...)` / tail expression with no
post-call frame reload — the exact compiled-sibcall candidate
shape P1-H flagged — and the gate/fn_diff signature lands on
those paths: gate failure "case all-zero: r0 differs" (all-zero
takes the first return site), fn_diff C passes / Rust fails ×5.
Verdict: no source-level asm disagreement; the defect is the
compiled-sibcall class in the Rust port's compiled form, the
mirror image of §3.1–3.3. (The Rust candidate blob was not
compiled in this audit; the classification rests on the stock
exit form, the HEAD source shape, the verified C-blob contrast,
and the gate signature.)

## §4 — Notes (CLEAN, flagged as required)

### Note 1. 0x081cd7f0 — span 170 B — C CLEAN, Rust CLEAN (stock tail form, reproduced)

Stock's ONLY exit is a tail branch: `add sp, #0xc;
pop.w {r4, r6, lr}` @0x081cd890–92 (LR, not PC), then
`b.w 0x08309260` @0x081cd896 (bytes `3bf1e3bc`) — the veneer of
§3.1, target 0x040039C5. No return exists in the span; worklist
`tail_exits = 1` confirmed. Unlike the §2 record, the tail target
is the very callee both sources invoke as their final action with
identical arguments (r0 = 0x08339318, r1 = r6 + 0x16A, r2 = 1,
r3 = [r4 + 0x88]) and return its result — the reproduced form of
ASM-AUDIT-P1F §B1-note-1, not the NX defect shape. The C blob's
sibcall exit (`b.w 0x8309260`, SP restored early) matches stock's
own exit form here. CLEAN in both sources, with the blob-exit
column marked sibcall for the record.

### Note 2. 0x0828b604 — span 160 B — C CLEAN, Rust CLEAN (TBB table, reproduced)

The population's one dispatch table: `tbb [pc, r2]` @0x0828b610
(bytes `dfe802f0`), index r2 = byte[a1] − 6 range-checked ≤ 0xD
@0x0828b60c–0e, table at 0x0828b614, 14 byte entries, data not
code (the linear sweep desynchronises over 0x0828b614–21; the
"pool word" 0x1E111A07 at 0x0828b614 is the first four table
bytes). Targets (table base 0x0828b614 + 2×entry): key 6 →
0x0828b622, 7 → 0x0828b648 (the return-0 epilogue), 8 →
0x0828b636, 9 → 0x0828b650, 10/11/12/14/15/17 → 0x0828b648,
13 → 0x0828b658, 16 → 0x0828b692, 18 → 0x0828b666, 19 →
0x0828b67e. Both sources reproduce the dispatch exactly: switch /
match arms {0, 2, 3, 7, 10, 12, 13} on (byte − 6) with the same
per-arm bodies and constants (0x30000009 / 0x30000008 /
0x3000001C / 0x3000001D, 0x0832DA88), default → return 0. Exit is
`ldr pc, [sp], #4` @0x0828b64c. CLEAN in both.

### Note 3. 0x081ccd40 / 0x081ccd6c — spans 38 / 36 B — CLEAN both

Each has three plain `bx lr` exits (r0 = 0 and two r0 = −1 paths)
and one pool word (0x0830C368, a data-table base indexed
`ldr.w r3, [r3, r0, lsl #2]` — a data load, not a TBB). No
callees, no tails. Both sources render the same three return
paths. CLEAN in both.

## §5 — The 6 P1-J gate FAILs: asm-leg explanation

| Record | P1-J class | Asm-explained? | Mechanism |
|---|---|---|---|
| 0x081cd8ec | C defect | YES | Compiled sibcall + stack arguments (§3.1) — the P1-H mechanism, proven from the blob bytes |
| 0x081fd3f4 | C defect | YES | Compiled sibcall + stack struct (§3.2) |
| 0x0825a0fc | C defect | YES | Compiled sibcall, stack-struct pointer (§3.3) |
| 0x081dd528 | port defect | YES | Compiled-sibcall class on the Rust side; no source-level disagreement (§3.4) |
| 0x081cd7f0 | testability | YES — as testability, not defect | Stock's only exit is a tail branch through the 0x08309260 veneer to RAM code; sources reproduce it (§4 note 1) and fn_diff is IDENTICAL. The gate comparable collapse (5/103) is formed-state coverage of a veneer/RAM tail exit, not a divergence |
| 0x081f8d70 | testability | YES — reclassified as defect | Genuine NX-class source defect in BOTH sources (§2): 7 tail branches to distinct handler entries rendered as `return a0`. The comparable/blocks collapse (87/94, 9/16) is the formed-state side, but the 1 gate failure sits at 0x081f8dc6 — the 0x220 tail-branch block — where stock enters the handler and the candidate returns a0 |

## §6 — Per-record verdicts

Exit form is the stock exit; callees/pools are distinct counts
checked against both sources (all matched, §headline). Blob exit
is the compiled C twin's exit form (fn_diff compile path).

| # | Record | Span B | Exit form (stock) | Callees | Pools | C | Rust | Blob exit (C) |
|---|--------|-------:|-------------------|--------:|------:|---|------|---------------|
| 1 | 0x081cd8ec | 2030 | return pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc} | 6 | 8 | CLEAN | CLEAN | **sibcall** `b.w` (see §3) |
| 2 | 0x081d26bc | 452 | return pop.w {r4, r5, r6, r7, r8, pc} | 7 | 16 | CLEAN | CLEAN | BL + return |
| 3 | 0x082128a4 | 104 | return pop {r4, r5, r6, pc} | 9 | 3 | CLEAN | CLEAN | BL + return |
| 4 | 0x0823e438 | 118 | return pop {r4, r5, r6, r7, pc} | 6 | 4 | CLEAN | CLEAN | BL + return |
| 5 | 0x0820c6c8 | 104 | return pop {r4, r5, r6, r7, pc} | 3 | 3 | CLEAN | CLEAN | BL + return |
| 6 | 0x081ccab8 | 94 | return pop {r4, pc} | 4 | 6 | CLEAN | CLEAN | BL + return |
| 7 | 0x081e5678 | 270 | return pop {r4, pc} | 8 | 20 | CLEAN | CLEAN | BL + return |
| 8 | 0x08240c60 | 80 | return pop {r4, pc} | 4 | 5 | CLEAN | CLEAN | BL + return |
| 9 | 0x0825f67c | 120 | return pop {r4, r5, r6, pc} | 3 | 2 | CLEAN | CLEAN | BL + return |
| 10 | 0x08236a6c | 110 | return pop {r4, r5, pc} | 4 | 3 | CLEAN | CLEAN | BL + return |
| 11 | 0x082369f8 | 104 | return pop {r4, r5, pc} | 5 | 3 | CLEAN | CLEAN | BL + return |
| 12 | 0x08346874 | 112 | return pop.w {r4, r5, r6, r7, r8, sb, pc} | 3 | 6 | CLEAN | CLEAN | BL + return |
| 13 | 0x0823cb08 | 124 | return pop {r4, pc} | 2 | 6 | CLEAN | CLEAN | BL + return |
| 14 | 0x08265d38 | 104 | return pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc} | 2 | 2 | CLEAN | CLEAN | BL + return |
| 15 | 0x0825a4d0 | 44 | return pop {r4, r5, pc} | 3 | 3 | CLEAN | CLEAN | BL + return |
| 16 | 0x0827d4c0 | 356 | return pop.w {r4, r5, r6, r7, r8, sb, sl, pc} | 6 | 2 | CLEAN | CLEAN | BL + return |
| 17 | 0x081ce384 | 68 | return pop {r4, r5, pc} | 3 | 2 | CLEAN | CLEAN | BL + return |
| 18 | 0x081f8d70 | 184 | return `pop {r4, r5, pc}` (r0=0) + 7 tail `pop.w {r4, r5, lr}` + `b.w` to handler entries below the record | 1 | 2 | **FINDING** (a)+(e) | **FINDING** (a)+(e) | BL + return |
| 19 | 0x0823ed18 | 148 | return pop {r4, r5, r6, r7, pc} | 9 | 9 | CLEAN | CLEAN | BL + return |
| 20 | 0x08274d3c | 162 | return pop {r4, r5, pc} | 5 | 7 | CLEAN | CLEAN | BL + return |
| 21 | 0x08228ea0 | 102 | return pop {r4, r5, r6, r7, pc} | 4 | 6 | CLEAN | CLEAN | BL + return |
| 22 | 0x081cd444 | 34 | return pop {r4, pc} | 3 | 2 | CLEAN | CLEAN | BL + return |
| 23 | 0x08266a08 | 60 | return pop {r4, pc} | 2 | 5 | CLEAN | CLEAN | BL + return |
| 24 | 0x08265674 | 56 | return ldr pc, [sp], #4 | 2 | 3 | CLEAN | CLEAN | BL + return |
| 25 | 0x0828b604 | 160 | return ldr pc, [sp], #4 | 4 | 6 | CLEAN | CLEAN | BL + return |
| 26 | 0x081fea6c | 208 | return pop {r4, r5, r6, r7, pc} | 13 | 4 | CLEAN | CLEAN | BL + return |
| 27 | 0x08255668 | 134 | return pop {r4, r5, r6, pc} | 5 | 3 | CLEAN | CLEAN | BL + return |
| 28 | 0x08263814 | 200 | return pop {r4, r5, r6, r7, pc} | 1 | 4 | CLEAN | CLEAN | BL + return |
| 29 | 0x081ed7f0 | 74 | return pop {r4, r5, pc} | 5 | 6 | CLEAN | CLEAN | BL + return |
| 30 | 0x081e4fc8 | 202 | return pop {r4, r5, r6, r7, pc} | 2 | 3 | CLEAN | CLEAN | BL + return |
| 31 | 0x081ce640 | 52 | return pop {r4, pc} | 2 | 2 | CLEAN | CLEAN | BL + return |
| 32 | 0x081cd7f0 | 170 | tail `pop.w {r4, r6, lr}` + `b.w 0x08309260` (veneer), no return | 2 | 4 | CLEAN | CLEAN | **sibcall** `b.w` (see §3) |
| 33 | 0x081ce5f4 | 66 | return pop {r4, r5, pc} | 3 | 2 | CLEAN | CLEAN | BL + return |
| 34 | 0x081cbe10 | 156 | return pop {r4, r5, pc} | 0 | 5 | CLEAN | CLEAN | BL + return |
| 35 | 0x082969e8 | 82 | return pop {r4, r5, r6, pc} | 5 | 5 | CLEAN | CLEAN | BL + return |
| 36 | 0x081ff6d4 | 92 | return pop {r4, r5, r6, r7, pc} | 4 | 4 | CLEAN | CLEAN | BL + return |
| 37 | 0x081cce6c | 66 | return pop {r4, pc} | 2 | 3 | CLEAN | CLEAN | BL + return |
| 38 | 0x082777dc | 76 | return pop {r4, r5, pc} | 4 | 3 | CLEAN | CLEAN | BL + return |
| 39 | 0x081cc06c | 32 | return pop {r4, pc} | 1 | 1 | CLEAN | CLEAN | BL + return |
| 40 | 0x08271cdc | 68 | return ldr pc, [sp], #4 | 4 | 3 | CLEAN | CLEAN | BL + return |
| 41 | 0x08275d20 | 80 | return pop {r4, pc} | 4 | 4 | CLEAN | CLEAN | BL + return |
| 42 | 0x0833bed8 | 72 | return pop {r4, r5, r6, pc} | 3 | 3 | CLEAN | CLEAN | BL + return |
| 43 | 0x0825e0ec | 90 | return pop {r4, r5, pc} | 3 | 3 | CLEAN | CLEAN | BL + return |
| 44 | 0x0825a0fc | 72 | return pop {r4, r5, pc} | 3 | 1 | CLEAN | CLEAN | **sibcall** `b.w` (see §3) |
| 45 | 0x08258c10 | 62 | return ldr pc, [sp], #4 | 3 | 3 | CLEAN | CLEAN | BL + return |
| 46 | 0x08201074 | 106 | return pop {r4, r5, r6, pc} | 5 | 4 | CLEAN | CLEAN | BL + return |
| 47 | 0x082156e4 | 170 | return pop {r4, r5, r6, r7, pc} | 8 | 4 | CLEAN | CLEAN | BL + return |
| 48 | 0x08277cc4 | 52 | return ldr pc, [sp], #4 | 2 | 1 | CLEAN | CLEAN | BL + return |
| 49 | 0x081fdbc8 | 132 | return pop {r4, r5, pc} | 12 | 3 | CLEAN | CLEAN | BL + return |
| 50 | 0x081ceb68 | 72 | return pop {r4, r5, pc} | 2 | 1 | CLEAN | CLEAN | BL + return |
| 51 | 0x082110e0 | 114 | return pop {r4, r5, pc} | 8 | 1 | CLEAN | CLEAN | BL + return |
| 52 | 0x081fd3f4 | 48 | return bx lr | 1 | 2 | CLEAN | CLEAN | **sibcall** `b.w` (see §3) |
| 53 | 0x081cbec0 | 30 | return pop {r4, pc} | 1 | 1 | CLEAN | CLEAN | BL + return |
| 54 | 0x081ccd40 | 38 | return bx lr ×3 | 0 | 1 | CLEAN | CLEAN | BL + return |
| 55 | 0x081ccd6c | 36 | return bx lr ×3 | 0 | 1 | CLEAN | CLEAN | BL + return |
| 56 | 0x0827abbc | 66 | return pop {r4, r5, r6, pc} | 2 | 2 | CLEAN | CLEAN | BL + return |
| 57 | 0x081dd528 | 184 | return pop {r4, r5, r6, r7, pc} | 8 | 9 | CLEAN | CLEAN | BL + return |
| 58 | 0x08210f54 | 98 | return pop {r4, r5, pc} | 5 | 3 | CLEAN | CLEAN | BL + return |
| 59 | 0x08248f90 | 64 | return pop {r4, r5, pc} | 3 | 3 | CLEAN | CLEAN | BL + return |
| 60 | 0x08251c2c | 104 | return pop {r4, pc} | 6 | 3 | CLEAN | CLEAN | BL + return |

Counts: 120 source-verdicts — 118 CLEAN, 2 FINDING (0x081f8d70
against both sources, items (a)+(e)). Blob leg: 4 sibcall exits of
60 — 3 defective (the P1-J C-defect records, §3.1–3.3), 1 matching
stock's own tail form (0x081cd7f0, §4 note 1); 56 BL + return.
0x081dd528's port defect is the same compiled-sibcall class on
the Rust side (§3.4). No TBB/TBH exists in any span except
0x0828b604's, which both sources reproduce (§4 note 2). No
register-indirect branch/call exists inside any span. Every
direct callee and every literal-pool constant matched in both
sources in all 60 records.

Scratch (extraction scripts, checklist JSON, blob-exit JSON,
per-record stock and blob listings, HEAD copies of the two
concurrently edited sources): `decomp/cwork/oz/asm-audit-p1k-scratch/`
(uncommitted working files).

## Verdict summary

| Population | Records | C | Rust |
|------------|--------:|---|------|
| P1-J gate-PASS | 54 | CLEAN ×54 | CLEAN ×54 |
| P1-J gate-FAIL | 6 | FINDING ×1 (0x081f8d70); blob-sibcall defect ×3 (0x081cd8ec, 0x081fd3f4, 0x0825a0fc); CLEAN ×2 (0x081cd7f0 note, 0x081dd528 §3.4) | FINDING ×1 (0x081f8d70); compiled-sibcall class ×1 (0x081dd528); CLEAN ×4 |

Records clean in both sources at source level: 59 of 60.
Findings by source: C 1, Rust 1 (both 0x081f8d70), plus 3 C-blob
sibcall defects and 1 Rust compiled-sibcall-class defect that are
invisible at source level. All 6 gate FAILs asm-explained (§5).
