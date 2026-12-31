# ASM-AUDIT-P1F — static triple-source audit, OZ Phase 1-D graduates (64 records)

Date: 2026-12-31. Auditor: OZ Phase 1-F worker (asm leg). AUDIT ONLY — nothing fixed.

## Population

The 64 records Phase 1-D moved out of Block 5: rows with `block = 5` in
`oz-worklist-ranked.csv` and `block ∈ {1, 2}` in `oz-worklist-measured.csv`
(56 → Block 1, 8 → Block 2; counts confirmed against RESULTS-OZ-P1D.md).

## Method

Replicates ASM-AUDIT-P1.md exactly:

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`.
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census
  span (`census_span_B` from `oz-worklist-measured.csv`). 63 of 64 spans
  swept to exactly their census size; the exception is the artefactual
  0x0828d720 extent (see its note). Literal-pool targets resolved against
  the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  - C twin: the ledger Rust port's cited C source of record under
    `decomp/src/app/...` (two records cite `decomp/src/bt/lc/...`).
  - Rust port: the ledger `c_conversion.source` under `decomp/src/rust/`.
- Checklist per record: (a) every exit — return vs tail branch/call + target;
  (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried; (e) direct callee set.
- Verdict per record per source: CLEAN, or FINDING with checklist item, asm
  evidence (address + instruction bytes), and the disagreeing source.
- Extraction script: `asm-audit-p1f-scratch/audit_p1f.py` (sweep + checklist),
  `asm-audit-p1f-scratch/targets.py` (tail-target blocks); per-record
  listings in `asm-audit-p1f-scratch/dis_*.txt`, machine checklist in
  `asm-audit-p1f-scratch/checklist.json`. Every FINDING below was
  hand-verified against the raw disassembly before being written down.

## Headline result

- Block 1 (56 records): C CLEAN ×56, Rust CLEAN ×56 — with two records
  carrying explicit notes, not findings: 0x082d5550 (tail form reproduced
  semantically, §B1-note-1) and 0x0828d720 (artefactual census span,
  §B1-note-2).
- Block 2 (8 records): FINDING ×8, each against BOTH C and Rust, all on
  checklist item (a) — the NX tail class, confirmed from disassembly:
  stock exits by tail branch to a distinct function entry / shared block;
  both sources render a plain return and never reach the target.
  0x0828d694 additionally fails item (e): the tail target is a callee
  whose side effect no source performs.
- No TBB/TBH table exists in any of the 64 spans. No register-indirect
  branch/call exists inside any span (`bx lr` returns excepted); the one
  register-indirect transfer in evidence is the `bx ip` veneer at
  0x081ce4d0's tail target, outside its span (see its section).
- Recurring structural note (not a finding): for most small records the
  literal pool sits at/after the census span end; the census size counts
  code only. Both sources encode the pool constants directly and match
  them in every case.

## Block 2 — the tail-class records (all FINDING, both sources)

For each: the worklist flags tail-class membership (`tail_affected` /
`tail_exits` / `tail_unknown`). The disassembly states the stock exit
form exactly; the tail target was disassembled separately
(`asm-audit-p1f-scratch/tail_targets.txt`).

### 1. 0x081ce4d0 — span 14 B — FINDING (C and Rust), item (a) (+ (c) at target)

Sources: C `src/app/081c/app_fn_081ce4d0.c`; Rust `src/rust/fn_081ce4d0.rs`.

```
0x081ce4d0: 034b       ldr      r3, [pc, #0xc]  ; pool@0x081ce4e0 = 0x14206d4c
0x081ce4d2: 1878       ldrb     r0, [r3]
0x081ce4d4: 80f00100   eor      r0, r0, #1
0x081ce4d8: 1870       strb     r0, [r3]
0x081ce4da: 3bf179bc   b.w      #0x8309dd0
```

Checklist:
- (a) ONE exit only, a **tail branch**: `b.w 0x08309DD0` @0x081ce4da
  (bytes `3bf179bc`). No return instruction in the span. The target is a
  long-branch veneer: `push {r0}` / `ldr r0, [pc] = 0x0400163d` /
  `mov ip, r0` / `pop {r0}` / `bx ip` @0x08309dd0–d8 — control leaves
  with r0 = the toggled byte and never returns through this record.
  Worklist `tail_exits = 1` confirmed from the bytes.
- (b) None. (c) None in the span; the veneer's `bx ip` @0x08309dd8
  (bytes `6047`, ip := 0x0400163D from its pool word) is the
  register-indirect leg of this record's exit, recorded here.
- (d) Pool (at span end 0x081ce4de, outside the census span):
  0x14206D4C — matches both sources.
- (e) Callee set: none — the record calls nothing; it tail-branches.

**FINDING — C:** item (a). The C twin toggles the byte at 0x14206D4C
and then `return r0;` on every path. It has no tail branch; stock
never returns, it transfers through the 0x08309DD0 veneer to
0x0400163D.
**FINDING — Rust:** item (a), same evidence. The port likewise ends
with the toggled byte as its return value; no tail transfer.

### 2. 0x081cee80 — span 8 B — FINDING (C and Rust), item (a)

Sources: C `src/app/081c/app_fn_081cee80.c`; Rust `src/rust/fn_081cee80.rs`.

```
0x081cee80: 014b       ldr      r3, [pc, #4]  ; pool@0x081cee88 = 0x142094d0
0x081cee82: 1968       ldr      r1, [r3]
0x081cee84: fff7e4bf   b.w      #0x81cee50
```

Checklist:
- (a) ONE exit only, a **tail branch**: `b.w 0x081CEE50` @0x081cee84
  (bytes `fff7e4bf`). No return in the span. 0x081CEE50 is a full
  function entry (`push {r4, r5, r6, lr}` @0x081cee50) that consumes
  r1 = the word loaded from 0x142094D0 and r0 = a0. Worklist
  `tail_exits = 1` confirmed.
- (b) None. (c) None.
- (d) Pool (at span end 0x081cee88): 0x142094D0 — both sources load it.
- (e) Callee set: none — the record calls nothing; it tail-branches.

**FINDING — C:** item (a). The C twin loads the word into r1 and then
`return r0;` (a0 unchanged). Stock tail-branches to 0x081CEE50 with
that r1; the twin never reaches it.
**FINDING — Rust:** item (a), same evidence. The port reads the word,
discards it (`let _ = read_word(0x142094D0);`) and returns a0.

### 3. 0x081cd36a — span 6 B — FINDING (C and Rust), item (a)

Sources: C `src/app/081c/app_fn_081cd36a.c`; Rust `src/rust/fn_081cd36a.rs`.

```
0x081cd36a: 0021       movs     r1, #0
0x081cd36c: 00f086b9   b.w      #0x81cd67c
```

Checklist:
- (a) ONE exit only, a **tail branch**: `b.w 0x081CD67C` @0x081cd36c
  (bytes `00f086b9`), after setting r1 = 0. No return in the span.
  0x081CD67C is a full function entry
  (`push {r0, r1, r2, r3, r4, r5, r6, lr}` @0x081cd67c) consuming
  r0 = a0 and r1 = 0. Worklist `tail_exits = 1` confirmed.
- (b) None. (c) None. (d) No literal pool. (e) Callee set: none.

**FINDING — C:** item (a). The C twin sets r1 = 0 and then
`return r0;`. Stock tail-branches to 0x081CD67C; the twin never
reaches it.
**FINDING — Rust:** item (a), same evidence. The port's own header
states it "returns the first argument unchanged"; no tail transfer
to 0x081CD67C.

### 4. 0x081cd7ec — span 4 B — FINDING (C and Rust), item (a)

Sources: C `src/app/081c/app_fn_081cd7ec.c`; Rust `src/rust/fn_081cd7ec.rs`.

```
0x081cd7ec: 18f038b9   b.w      #0x81e5a60
```

Checklist:
- (a) The record's ONLY instruction is a **tail branch**:
  `b.w 0x081E5A60` @0x081cd7ec (bytes `18f038b9`). The target block
  @0x081e5a60 sets r1 = 0, r0 = 8 and continues `b.w 0x081E58A4` —
  a shared tail inside another function. The worklist's
  `tail_unknown = yes` is resolved by the disassembly: the exit
  form is unambiguous from the bytes.
- (b) None. (c) None. (d) None. (e) Callee set: none.

**FINDING — C:** item (a) + semantics. The C twin is `return r0;` —
it returns a0 unchanged and does not even perform the target
block's r0 = 8 / r1 = 0 setup, let alone the transfer.
**FINDING — Rust:** item (a) + semantics, same evidence. The port
body is `a0`, checked against the asm directly (not via C).

### 5. 0x081ce434 — span 12 B — FINDING (C and Rust), item (a)

Sources: C `src/app/081c/app_fn_081ce434.c`; Rust `src/rust/fn_081ce434.rs`.

```
0x081ce434: 0128       cmp      r0, #1
0x081ce436: 02d8       bhi      #0x81ce43e
0x081ce438: c0b2       uxtb     r0, r0
0x081ce43a: fff7cdbf   b.w      #0x81ce3d8
0x081ce43e: 7047       bx       lr
```

Checklist:
- (a) TWO exits. On the a0 > 1 path, a plain return `bx lr`
  @0x081ce43e (bytes `7047`) with r0 = a0. On the a0 ≤ 1 path the
  exit is a **tail branch**: `b.w 0x081CE3D8` @0x081ce43a
  (bytes `fff7cdbf`) with r0 = uxtb(a0). 0x081CE3D8 is a full
  function entry (`push {r4, lr}` @0x081ce3d8; calls 0x08309260,
  then works on the 0xA2020000 block). Worklist `tail_exits = 1`
  confirmed.
- (b) None. (c) None. (d) No literal pool in the span.
- (e) Callee set: none in the span — the ≤1 path tail-branches.

**FINDING — C:** item (a). The C twin returns uxtb(a0) on the ≤1
path (its labels L081ce438/L081ce43e are both plain returns). Stock
tail-branches to 0x081CE3D8 on that path.
**FINDING — Rust:** item (a), same evidence. The port likewise
returns `r0 & 0xFF` on the ≤1 path; no tail transfer.

### 6. 0x081cb500 — span 16 B — FINDING (C and Rust), item (a)

Sources: C `src/app/081c/app_fn_081cb500.c`; Rust `src/rust/fn_081cb500.rs`.

```
0x081cb500: 4878       ldrb     r0, [r1, #1]
0x081cb502: 0978       ldrb     r1, [r1]
0x081cb504: 11b1       cbz      r1, #0x81cb50c
0x081cb506: 0021       movs     r1, #0
0x081cb508: fff702bf   b.w      #0x81cb310
0x081cb50c: fff76cbf   b.w      #0x81cb3e8
```

Checklist:
- (a) TWO exits, both **tail branches**; no return anywhere in the
  span. Byte-at-a1 ≠ 0 path: r1 := 0, `b.w 0x081CB310` @0x081cb508
  (bytes `fff702bf`). Byte-at-a1 = 0 path: `b.w 0x081CB3E8`
  @0x081cb50c (bytes `fff76cbf`). Both targets are full function
  entries (`push {r0, r1, r2, r4, r5, r6, r7, lr}` @0x081cb310;
  `push {r4, r5, r6, r7, lr}` @0x081cb3e8) consuming r0 = byte[a1+1]
  and r1. Worklist `tail_exits = 2` confirmed from the bytes.
- (b) None. (c) None. (d) No literal pool. (e) Callee set: none.

**FINDING — C:** item (a). The C twin loads both bytes and then
`return r0;` on both paths (labels L081cb506/L081cb50c). Stock
returns from neither path; it tail-branches to 0x081CB310 or
0x081CB3E8.
**FINDING — Rust:** item (a), same evidence. The port's pc-dispatch
arms end in `return r0` on both paths; no tail transfer to either
target.

### 7. 0x081d0134 — span 24 B — FINDING (C and Rust), item (a)

Sources: C `src/app/081d/app_fn_081d0134.c`; Rust `src/rust/fn_081d0134.rs`.

```
0x081d0134: 10b5       push     {r4, lr}
0x081d0136: 0446       mov      r4, r0
0x081d0138: fff780ff   bl       #0x81d003c
0x081d013c: 2046       mov      r0, r4
0x081d013e: fff761ff   bl       #0x81d0004
0x081d0142: 2046       mov      r0, r4
0x081d0144: bde81040   pop.w    {r4, lr}
0x081d0148: fff7d8bf   b.w      #0x81d00fc
```

Checklist:
- (a) ONE exit only, a **tail branch**: `pop.w {r4, lr}` @0x081d0144
  (bytes `bde81040` — LR restored, NOT pc) followed by
  `b.w 0x081D00FC` @0x081d0148 (bytes `fff7d8bf`), reached with
  r0 = a0. No return in the span. 0x081D00FC is a full function
  entry (`push {r0, r1, r2, r4, r5, lr}` @0x081d00fc) — the
  clear-bit sibling of 0x081D0004/0x081D003C, clearing the channel
  bit in the word at 0xA2210000 under the same critical section.
  Worklist `tail_exits = 1` confirmed.
- (b) None. (c) None. (d) No literal pool.
- (e) Callees: 0x081D003C then 0x081D0004, both with the entry
  arguments — both sources match. The tail target 0x081D00FC is
  not called by either source.

**FINDING — C:** item (a). The C twin calls both helpers, restores
r4/lr_ and then `return r0;` (a0). Stock tail-branches to
0x081D00FC — the record's actual clear-bit operation, which the
twin does not reproduce in any form.
**FINDING — Rust:** item (a), same evidence. The port's header
claims it "returns its first argument" after the two calls; no
tail transfer to 0x081D00FC.

### 8. 0x0828d694 — span 26 B — FINDING (C and Rust), items (a) + (e)

Sources: C `src/app/0828/app_fn_0828d694.c`; Rust `src/rust/fn_0828d694.rs`.

```
0x0828d694: 08b5       push     {r3, lr}
0x0828d696: 01f087fd   bl       #0x828f1a8
0x0828d69a: ff20       movs     r0, #0xff
0x0828d69c: 00f024fe   bl       #0x828e2e8
0x0828d6a0: bde80840   pop.w    {r3, lr}
0x0828d6a4: 0248       ldr      r0, [pc, #8]  ; pool@0x0828d6b0 = 0x142418f8
0x0828d6a6: 0822       movs     r2, #8
0x0828d6a8: 0021       movs     r1, #0
0x0828d6aa: d8f789bf   b.w      #0x82665c0
```

Checklist:
- (a) ONE exit only, a **tail branch**: `pop.w {r3, lr}` @0x0828d6a0
  (bytes `bde80840` — LR restored, NOT pc) followed by
  `b.w 0x082665C0` @0x0828d6aa (bytes `d8f789bf`), with
  r0 = 0x142418F8, r1 = 0, r2 = 8 prepared after the pop. No
  return in the span. 0x082665C0 is the byte-fill (memset-form)
  entry: it broadcasts r1's low byte and calls its fill loop
  0x082665EE, returning r0 = the destination pointer. Worklist
  `tail_exits = 1` confirmed.
- (b) None. (c) None.
- (d) Pool (at span end 0x0828d6ae, outside the census span):
  0x142418F8 — both sources carry the constant.
- (e) Callees in the span: 0x0828F1A8 (entry args), then
  0x0828E2E8 (0xFF, a1, a2, a3) — both sources match. The tail
  target 0x082665C0 (0x142418F8, 0, 8, a3) is a third callee in
  tail position; neither source calls it.

**FINDING — C:** items (a) + (e). The C twin performs the two
calls, loads r0 = 0x142418F8, r2 = 8, r1 = 0 — and then
`return r0;`. The rendered register setup is exactly the tail
call's argument setup with the call removed: stock zero-fills
8 bytes at 0x142418F8 via 0x082665C0 and returns its result;
the twin performs no fill. (The return value coincides only
because the fill entry returns its destination pointer.)
**FINDING — Rust:** items (a) + (e), same evidence. The port
returns the constant 0x142418F8 after the two calls; no call to
0x082665C0, no fill.

## Block 1 — notes on two records (CLEAN, flagged as required)

### B1-note-1. 0x082d5550 — span 26 B — C CLEAN, Rust CLEAN (tail form, reproduced)

Stock exit is a tail branch: `pop.w {r3, lr}` @0x082d555c
(bytes `bde80840`) then `b.w 0x08267DD4` @0x082d5566
(bytes `92f735bc`), with (r0, r1, r2, r3) = (0x0832E881,
0x08330EFD, 0xB6, a3). Unlike every Block-2 record, the tail
target here is the very callee both sources invoke as their
final action with identical arguments, returning its result
(C: `r0 = ext_08267dd4(r0, r1, r2, r3); return r0;`; Rust: the
`ext_08267dd4(...)` call as the tail expression). Target,
arguments, side effects and returned value all match the asm;
only the mechanical form (call-and-return vs tail branch)
differs, which is the C/Rust rendering of a tail call to the
returned callee itself — not the NX defect shape, where the
tail target is a distinct body the source never reaches.
Worklist `tail_exits = 1` (this record sits in Block 1 with
`tail_affected = False`) confirmed from the bytes. Pool:
0x08330F1A, 0x08330EFD, 0x0832E881 — all match. Sibling
0x082d5528 (plain `pop {r3, pc}` return of 0) is likewise CLEAN
in both sources.

### B1-note-2. 0x0828d720 — census span 15,748 B (artefact) — C CLEAN, Rust CLEAN

The census span is artefactual, the same shape as ASM-AUDIT-P1
record 10: the extent contains 116 census rows (per the C
source's Task GY header) — many whole functions and their
literal pools (the linear sweep desynchronises at the first
pool word, 0x0828d76c). The record's own code is a 4-byte
thunk only:

```
0x0828d720: 03f0bebe   b.w      #0x82914a0
0x082914a0: 0048       ldr      r0, [pc, #0]  ; pool@0x082914a4 = 0x0832df45
0x082914a2: 7047       bx       lr
```

Checklist (for the record = the thunk): (a) exit is the tail
branch to the shared block 0x082914A0, which loads 0x0832DF45
and returns it; (b) no TBB/TBH; (c) none; (d) the block's pool
word 0x0832DF45; (e) callee set empty. Both sources render
exactly this reachable behaviour (C: `goto L082914a0; r0 =
0x0832DF45u; return r0;`; Rust: the constant 0x0832DF45 as the
body). **CLEAN** in both — flagged here as the population's one
artefactual span, not as a finding: unlike P1's 0x081d7d6e,
neither source misrenders the thunk.

## Block 1 — per-record verdicts (all C CLEAN, Rust CLEAN)

Exit-form summary per record; pool constants and callee set were
checked against both sources in every case and matched.

| # | Record | Span B | Exit form (stock) | Callees | Pool constants |
|---|--------|-------:|-------------------|---------|----------------|
| 1 | 0x081cee40 | 12 | return bx lr @0x81cee4a | — | 0x830c6c0 |
| 2 | 0x081cf04c | 24 | return pop pc @0x81cf05e | 0x81cf58c | — |
| 3 | 0x081cd370 | 14 | return pop pc @0x81cd37c | 0x81cd560 | — |
| 4 | 0x081ce5cc | 20 | return bx lr @0x81ce5de | — | 0xa2060000 |
| 5 | 0x081cedb0 | 22 | return ldr pc @0x81cedc2 | 0x830a290 | — |
| 6 | 0x081cd35c | 14 | return pop pc @0x81cd368 | 0x81cd560 | — |
| 7 | 0x081ce4f4 | 18 | return bx lr @0x81ce504 | — | 0xa2060000 |
| 8 | 0x081ce4e4 | 12 | return bx lr @0x81ce4ee | — | 0xa2060000 |
| 9 | 0x081ca9d8 | 16 | return pop pc @0x81ca9e6 | 0x81ca94c | — |
| 10 | 0x081ce5e4 | 10 | return bx lr @0x81ce5ec | — | 0xa2060000 |
| 11 | 0x081ca9e8 | 18 | return ldr pc @0x81ca9f6 | 0x81ca9d8 | — |
| 12 | 0x081ca9fc | 18 | return ldr pc @0x81caa0a | 0x81ca9d8 | — |
| 13 | 0x081caa10 | 18 | return ldr pc @0x81caa1e | 0x81ca9d8 | — |
| 14 | 0x081caa24 | 18 | return ldr pc @0x81caa32 | 0x81ca9c8 | — |
| 15 | 0x081caa38 | 18 | return ldr pc @0x81caa46 | 0x81ca9c8 | — |
| 16 | 0x081ce4c4 | 6 | return bx lr @0x81ce4c8 | — | 0x142094ac |
| 17 | 0x081ce3d0 | 4 | return bx lr @0x81ce3d2 | — | 0x61698 |
| 18 | 0x081cc058 | 16 | return bx lr @0x81cc066 | — | 0x14209056 |
| 19 | 0x081cc7f0 | 32 | return bx lr @0x81cc80e | — | 0x830c368 |
| 20 | 0x082d5528 | 26 | return pop pc @0x82d5540 | 0x81fd344, 0x8267dd4 | 0x8330eba, 0x8330efd, 0x832e881 |
| 21 | 0x082d5550 | 26 | tail `pop.w {r3, lr}` + `b.w 0x08267DD4`, reproduced as call-and-return (§B1-note-1) | 0x081FD344 | 0x08330F1A, 0x08330EFD, 0x0832E881 |
| 22 | 0x0828e328 | 30 | return ldr pc @0x828e342 | 0x81fc2e4 | 0x14208787, 0x1420878a, 0x603584c, 0x830f7ce |
| 23 | 0x0828e4c8 | 40 | return pop pc @0x828e4da | 0x81fc33c, 0x827a440 | 0x6035a62, 0x830f7ce, 0x6035a20 |
| 24 | 0x0828bc5c | 32 | return bx lr @0x828bc7a | — | 0x828a2c9 |
| 25 | 0x081d0004 | 50 | return pop pc @0x81d002e | 0x8309fb0, 0x830a390 | 0xa2210008 |
| 26 | 0x081d003c | 50 | return pop pc @0x81d0066 | 0x8309fb0, 0x830a390 | 0xa2210000 |
| 27 | 0x081ccc78 | 30 | return bx lr @0x81ccc8e, return bx lr @0x81ccc94 | — | 0x830c368 |
| 28 | 0x081cc46c | 36 | return bx lr @0x81cc488, return bx lr @0x81cc48e | — | 0xe000e100 |
| 29 | 0x081cc4c0 | 36 | return bx lr @0x81cc4dc, return bx lr @0x81cc4e2 | — | 0xe000e100 |
| 30 | 0x08228f34 | 20 | return bx lr @0x8228f40, return bx lr @0x8228f46 | — | 0x142352d4 |
| 31 | 0x0828f584 | 32 | return pop pc @0x828f5a2 | 0x828e7c0, 0x828f420 | — |
| 32 | 0x0828f63c | 32 | return pop pc @0x828f65a | 0x828e7c0, 0x828f420 | — |
| 33 | 0x0828f65c | 30 | return pop pc @0x828f678 | 0x828e7c0, 0x828f420 | — |
| 34 | 0x0828d860 | 26 | return pop pc @0x828d874 | 0x828e364, 0x828e3a0 | — |
| 35 | 0x081cc95c | 30 | return bx lr @0x81cc978 | — | 0xc9000078, 0xa00a0078 |
| 36 | 0x081cc984 | 30 | return bx lr @0x81cc9a0 | — | 0xc900000c, 0xa00a000c |
| 37 | 0x081cc9ac | 30 | return bx lr @0x81cc9c8 | — | 0xc9000010, 0xa00a0010 |
| 38 | 0x0828d720 | 15,748 (artefact) | tail `b.w 0x082914A0` → block returns 0x0832DF45 (§B1-note-2) | — | 0x0832DF45 (at target) |
| 39 | 0x081cc444 | 34 | return bx lr @0x81cc464 | — | 0xe000e100 |
| 40 | 0x0828f154 | 20 | return pop pc @0x828f166 | 0x82665c0 | 0x14241904 |
| 41 | 0x081cc200 | 26 | return bx lr @0x81cc218 | — | — |
| 42 | 0x08228f20 | 14 | return bx lr @0x8228f2c | — | 0x142352d4 |
| 43 | 0x081cc1e6 | 26 | return bx lr @0x81cc1fe | — | — |
| 44 | 0x081d053c | 38 | return bx lr @0x81d0560 | — | 0x428fcdc, 0xa2230000, 0xa2090000, 0x11c011b |
| 45 | 0x08237e78 | 36 | return pop pc @0x8237e94 | — | 0x14235738 |
| 46 | 0x081cc1d4 | 18 | return bx lr @0x81cc1e4 | — | — |
| 47 | 0x081cd37e | 28 | return bx lr @0x81cd390, return bx lr @0x81cd394, return bx lr @0x81cd398 | — | — |
| 48 | 0x0822a578 | 6 | return bx lr @0x822a57c | — | 0x142352f0 |
| 49 | 0x08265370 | 6 | return bx lr @0x8265374 | — | 0x14208504 |
| 50 | 0x0826537c | 6 | return bx lr @0x8265380 | — | 0x14208504 |
| 51 | 0x0828e358 | 6 | return bx lr @0x828e35c | — | 0x1420878d |
| 52 | 0x081cb170 | 20 | return bx lr @0x81cb182 | — | — |
| 53 | 0x081cc0c6 | 12 | return bx lr @0x81cc0d0 | — | — |
| 54 | 0x081cc21c | 6 | return bx lr @0x81cc220 | — | 0x1010801 |
| 55 | 0x081ccce0 | 24 | return bx lr @0x81cccf6 | — | 0x830c368 |
| 56 | 0x081cc354 | 4 | return bx lr @0x81cc356 | — | — |

Counts: 128 source-verdicts — 112 CLEAN, 16 FINDING. All 16 findings are
in Block 2, 8 against C and 8 against Rust, every one on checklist
item (a) (0x0828d694 also item (e)). All 8 are the NX tail class:
stock exits by tail branch to a distinct entry/shared block; both
sources render a plain return of a locally computed value and never
reach the target. No asm-vs-source disagreement of any other kind
exists in the 64 records: no TBB/TBH anywhere, no register-indirect
branch/call inside any span, every pool constant and every direct
callee matched in both sources.

Scratch (extraction script, checklist JSON, per-record listings,
tail-target listings): `decomp/cwork/oz/asm-audit-p1f-scratch/`
(uncommitted working files).

## Verdict summary

| Block | Records | C | Rust |
|-------|--------:|---|------|
| 1 | 56 | CLEAN ×56 | CLEAN ×56 |
| 2 | 8 | FINDING ×8, all item (a) (0x0828d694 also (e)) | FINDING ×8, all item (a) (0x0828d694 also (e)) |

Records clean in both sources: 56 of 64. Findings by source: C 8, Rust 8
(16 source-findings, 8 records, every Block-2 record against both sources).
