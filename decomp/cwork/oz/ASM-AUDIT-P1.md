# ASM-AUDIT-P1 — static triple-source audit, OZ Blocks 1+2 (10 records)

Date: 2026-12-31. Auditor: OZ Phase 1-B worker (asm leg). AUDIT ONLY — nothing fixed.

## Method

- Stock image: `~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`
  (stock S865 V310.1.865.10), flash base of raw 0 = `0x08122000`
  (the tree's standing route: `decomp/tools/pipeline.py` `IMAGE` / `FLASH_OF_RAW0`,
  same constants `gen_asm.py` uses).
- Disassembly: Capstone 5.0.7 (`decomp-tools` venv), `CS_ARCH_ARM`,
  `CS_MODE_THUMB | CS_MODE_MCLASS`, linear sweep over exactly the census span
  (`census_span_B` from `oz-worklist-ranked.csv`). Every span swept to exactly
  its census size (coverage noted per record). Literal-pool targets resolved
  against the image and the pool word values read out.
- Sources checked against the ASM checklist (never against each other):
  - C twin: the readability-rewrite C the Rust port's header cites as its
    original. In this worktree that text survives under `decomp/cwork/ij*/`
    (the `src/app/...` paths named in the Rust headers are not present in
    oz-wt for 9 of the 10; the ij-variant text is the same rewrite lineage and
    is what is audited here). Per record the exact file is named.
  - Rust port: the ledger `c_conversion.source` under `decomp/src/rust/`.
- Checklist per record: (a) every exit — return vs tail branch/call + target;
  (b) TBB/TBH dispatch tables — location, length, data-not-code;
  (c) register-indirect branches/calls + register provenance;
  (d) literal-pool loads + constants carried; (e) direct callee set.
- Verdict per record per source: CLEAN, or FINDING with checklist item, asm
  evidence (address + instruction bytes), and the disagreeing source.

## Headline result

- Block 1 (7 records): C CLEAN ×7, Rust CLEAN ×7.
- Block 2 (3 records): FINDING ×3, each against BOTH C and Rust, all on
  checklist item (a) — the NX tail class, confirmed from disassembly:
  stock exits by tail branch; both sources render a plain return.
- No TBB/TBH in any of the 10 spans. No register-indirect branch/call in
  records 1–9. (Record 10's artefactual extent contains one `ldr.w pc`
  table dispatch belonging to the parent body — see its section.)
- Recurring structural note (not a finding): for records 1, 2, 4, 5, 8 the
  literal pool sits at/after the census span end; the census size counts code
  only. Both sources encode the pool constants directly and match them.

---

## Block 1

### 1. 0x082704d0 — span 50 B — C CLEAN, Rust CLEAN

Sources: C `cwork/ij4/variants/0x082704d0.c`; Rust `src/rust/fn_082704d0.rs`.

Stock disassembly (full span; sweep 21 insns, 50/50 B):

```
0x082704d0: 00b5       push     {lr}
0x082704d2: 89b0       sub      sp, #0x24
0x082704d4: 0b4b       ldr      r3, [pc, #0x2c]  ; pool@0x08270504 = 0x082705bd
0x082704d6: 0393       str      r3, [sp, #0xc]
0x082704d8: 7ab1       cbz      r2, #0x82704fa
0x082704da: 0b4b       ldr      r3, [pc, #0x2c]  ; pool@0x08270508 = 0x0832c29b
0x082704dc: 0593       str      r3, [sp, #0x14]
0x082704de: 0a23       movs     r3, #0xa
0x082704e0: 0790       str      r0, [sp, #0x1c]
0x082704e2: 0622       movs     r2, #6
0x082704e4: 01a8       add      r0, sp, #4
0x082704e6: adf81030   strh.w   r3, [sp, #0x10]
0x082704ea: 13f055f9   bl       #0x8283798
0x082704ee: 01a8       add      r0, sp, #4
0x082704f0: 13f078fd   bl       #0x8283fe4
0x082704f4: 09b0       add      sp, #0x24
0x082704f6: 5df804fb   ldr      pc, [sp], #4
0x082704fa: 044b       ldr      r3, [pc, #0x10]  ; pool@0x0827050c = 0x0832c294
0x082704fc: 0593       str      r3, [sp, #0x14]
0x082704fe: 0723       movs     r3, #7
0x08270500: eee7       b        #0x82704e0
```

Checklist:
- (a) Exits: one return only — `ldr pc, [sp], #4` @0x082704f6 (after
  `add sp, #0x24`). No tail branch/call. Internal branch `b 0x082704e0`
  @0x08270500 rejoins the main path. Return value = result of the second call.
- (b) TBB/TBH: none.
- (c) Register-indirect: none.
- (d) Pool (all three words lie just past the census span end 0x08270502):
  0x082705BD (stored to frame first, both branches), 0x0832C29B (name,
  selector ≠ 0, tag 0xA), 0x0832C294 (name, selector = 0, tag 7).
- (e) Callees: 0x08283798, 0x08283FE4 — both called with
  (frame+4, a1, 6, tag).

C: writes 0x082705BD first, branches on `a2 == 0` → (0x0832C294, 7) else
(0x0832C29B, 0xA), calls both callees in order with (rec, a1, 6, tag),
returns the second call. Matches (a)–(e). **CLEAN.**
Rust: identical constants, branch, callee set and return. **CLEAN.**

### 2. 0x081faf6c — span 40 B — C CLEAN, Rust CLEAN

Sources: C `cwork/ij4/variants/0x081faf6c.c`;
Rust `src/rust/post_table_record__081faf6c.rs`.

```
0x081faf6c: 70b5       push     {r4, r5, r6, lr}
0x081faf6e: 094e       ldr      r6, [pc, #0x24]  ; pool@0x081faf94 = 0x142313b0
0x081faf70: 86b0       sub      sp, #0x18
0x081faf72: fff72ffb   bl       #0x81fa5d4
0x081faf76: 3369       ldr      r3, [r6, #0x10]
0x081faf78: 53b9       cbnz     r3, #0x81faf90
0x081faf7a: 074d       ldr      r5, [pc, #0x1c]  ; pool@0x081faf98 = 0x0830a5a0
0x081faf7c: 0fcd       ldm      r5!, {r0, r1, r2, r3}
0x081faf7e: 01ac       add      r4, sp, #4
0x081faf80: 0fc4       stm      r4!, {r0, r1, r2, r3}
0x081faf82: 2b68       ldr      r3, [r5]
0x081faf84: 2360       str      r3, [r4]
0x081faf86: 1422       movs     r2, #0x14
0x081faf88: 01a9       add      r1, sp, #4
0x081faf8a: 3046       mov      r0, r6
0x081faf8c: 0ef128ff   bl       #0x8309de0
0x081faf90: 06b0       add      sp, #0x18
0x081faf92: 70bd       pop      {r4, r5, r6, pc}
```

Checklist:
- (a) One return: `pop {r4, r5, r6, pc}` @0x081faf92. Early path
  (`[r6+0x10] != 0`) returns the first call's result in r0 untouched.
  No tail branch/call.
- (b) None. (c) None.
- (d) Pool (at/after span end 0x081faf94): 0x142313B0 (base in r6),
  0x0830A5A0 (20-byte template copied to the frame buffer).
- (e) Callees: 0x081FA5D4 (args forwarded unchanged), then conditionally
  0x08309DE0 with (0x142313B0, frame_buf, 0x14, [template+16]).

C: identical structure, constants, 20-byte copy, callee args, early return
of the first result. **CLEAN.**
Rust: `STATE_WORD = 0x142313C0` = 0x142313B0+0x10 ✓; copies 5 words;
calls (TARGET, rec, 0x14, last word). **CLEAN.**

### 3. 0x081f7560 — span 50 B — C CLEAN, Rust CLEAN

Sources: C `cwork/ij3/variants/0x081f7560.c`;
Rust `src/rust/pack_frame_record__081f7560.rs`.

```
0x081f7560: 10b5       push     {r4, lr}
0x081f7562: 88b0       sub      sp, #0x20
0x081f7564: 9df83840   ldrb.w   r4, [sp, #0x38]
0x081f7568: 0694       str      r4, [sp, #0x18]
0x081f756a: 9df83440   ldrb.w   r4, [sp, #0x34]
0x081f756e: 0594       str      r4, [sp, #0x14]
0x081f7570: 0224       movs     r4, #2
0x081f7572: 0494       str      r4, [sp, #0x10]
0x081f7574: bdf83040   ldrh.w   r4, [sp, #0x30]
0x081f7578: 0394       str      r4, [sp, #0xc]
0x081f757a: 9df82c40   ldrb.w   r4, [sp, #0x2c]
0x081f757e: 0294       str      r4, [sp, #8]
0x081f7580: 9df82840   ldrb.w   r4, [sp, #0x28]
0x081f7584: cde90034   strd     r3, r4, [sp]
0x081f7588: 0123       movs     r3, #1
0x081f758a: fff773ff   bl       #0x81f7474
0x081f758e: 08b0       add      sp, #0x20
0x081f7590: 10bd       pop      {r4, pc}
```

Checklist:
- (a) One return: `pop {r4, pc}` @0x081f7590; returns the callee's result.
  No tail branch/call.
- (b) None. (c) None. (d) No literal pool (census agrees:
  `has_literal_pool: false`). Stack-passed args at [sp+0x28..0x38] are
  repacked into the frame in order byte, byte, const 2, half, byte, byte,
  with a3 stored by `strd`.
- (e) Callee: 0x081F7474 with (a0, a1, a2, 1).

C: same repack order/widths, constant 2, call (a0, a1, a2, 1), returns its
result. **CLEAN.** Rust: identical. **CLEAN.**

### 4. 0x0823d220 — span 44 B — C CLEAN, Rust CLEAN

Sources: C `cwork/ij2/variants/0x0823d220.c` (the Rust header cites the
IJ3 rewrite text at a `src/app` path absent from this worktree; the ij2
variant audited here matches the asm on every checklist item);
Rust `src/rust/fn_0823d220.rs`.

```
0x0823d220: 07b5       push     {r0, r1, r2, lr}
0x0823d222: 0023       movs     r3, #0
0x0823d224: 0df10301   add.w    r1, sp, #3
0x0823d228: 01a8       add      r0, sp, #4
0x0823d22a: 0193       str      r3, [sp, #4]
0x0823d22c: 8df80330   strb.w   r3, [sp, #3]
0x0823d230: 97f750f9   bl       #0x81d44d4
0x0823d234: 019b       ldr      r3, [sp, #4]
0x0823d236: 054a       ldr      r2, [pc, #0x14]  ; pool@0x0823d24c = 0x1420768d
0x0823d238: 0549       ldr      r1, [pc, #0x14]  ; pool@0x0823d250 = 0x0609d9dc
0x0823d23a: 1370       strb     r3, [r2]
0x0823d23c: 0548       ldr      r0, [pc, #0x14]  ; pool@0x0823d254 = 0x08339318
0x0823d23e: dbb2       uxtb     r3, r3
0x0823d240: 0122       movs     r2, #1
0x0823d242: ccf00df8   bl       #0x8309260
0x0823d246: 03b0       add      sp, #0xc
0x0823d248: 5df804fb   ldr      pc, [sp], #4
```

Checklist:
- (a) One return: `ldr pc, [sp], #4` @0x0823d248; returns second call's
  result. No tail branch/call.
- (b) None. (c) None.
- (d) Pool (at span end 0x0823d24C, outside the census span):
  0x1420768D (byte store target), 0x0609D9DC, 0x08339318.
- (e) Callees: 0x081D44D4 (buf+4, buf+3, a2, 0) on a 5-byte zeroed buffer;
  0x08309260 (0x08339318, 0x0609D9DC, 1, uxtb(buf_word)).

C: same buffer use, byte store to 0x1420768D, same call args and constants.
**CLEAN.** Rust: identical (`OUTPUT_CELL = 0x1420768D`). **CLEAN.**

### 5. 0x082de130 — span 52 B — C CLEAN, Rust CLEAN

Sources: C `cwork/ij3/variants/0x082de130.c`; Rust `src/rust/fn_082de130.rs`.

```
0x082de130: 0388       ldrh     r3, [r0]
0x082de132: 1844       add      r0, r3
0x082de134: 1422       movs     r2, #0x14
0x082de136: 4368       ldr      r3, [r0, #4]
0x082de138: 1a80       strh     r2, [r3]
0x082de13a: 0222       movs     r2, #2
0x082de13c: 1a73       strb     r2, [r3, #0xc]
0x082de13e: 4288       ldrh     r2, [r0, #2]
0x082de140: da81       strh     r2, [r3, #0xe]
0x082de142: 4278       ldrb     r2, [r0, #1]
0x082de144: 5a73       strb     r2, [r3, #0xd]
0x082de146: 074b       ldr      r3, [pc, #0x1c]  ; pool@0x082de164 = 0x04297350
0x082de148: 4268       ldr      r2, [r0, #4]
0x082de14a: 9a60       str      r2, [r3, #8]
0x082de14c: 5a7b       ldrb     r2, [r3, #0xd]
0x082de14e: 6ff30202   bfc      r2, #0, #3
0x082de152: 5a73       strb     r2, [r3, #0xd]
0x082de154: 0022       movs     r2, #0
0x082de156: 1a82       strh     r2, [r3, #0x10]
0x082de158: 9a74       strb     r2, [r3, #0x12]
0x082de15a: 034b       ldr      r3, [pc, #0xc]  ; pool@0x082de168 = 0x04025b98
0x082de15c: 0122       movs     r2, #1
0x082de15e: 83f85e20   strb.w   r2, [r3, #0x5e]
0x082de162: 7047       bx       lr
```

Checklist:
- (a) One exit: `bx lr` @0x082de162 (bytes `7047`); leaf, no stack frame.
  Return value = r0 = a0 + ldrh[a0] (`end`), never rewritten after
  @0x082de132. No tail branch/call.
- (b) None. (c) None (`bx lr` excepted, a return).
- (d) Pool (at span end 0x082de164, outside the census span):
  0x04297350 (mirror block base), 0x04025B98 (+0x5E byte set to 1).
- (e) Callee set: empty (leaf; census agrees).

C: every store width/offset matches; `bfc r2, #0, #3` rendered as
`b & ~7u` ✓; returns `end`. **CLEAN.**
Rust: identical, incl. `flags & !7`, `FLAG_CELL = 0x04025B98 + 94`,
returns `end`. **CLEAN.**

### 6. 0x081ec024 — span 42 B — C CLEAN, Rust CLEAN

Sources: C `cwork/ij4/variants/0x081ec024.c`;
Rust `src/rust/list_find_node_by_probe__081ec024.rs`.

```
0x081ec024: 38b5       push     {r3, r4, r5, lr}
0x081ec026: 0d46       mov      r5, r1
0x081ec028: 10b9       cbnz     r0, #0x81ec030
0x081ec02a: 0024       movs     r4, #0
0x081ec02c: 2046       mov      r0, r4
0x081ec02e: 38bd       pop      {r3, r4, r5, pc}
0x081ec030: 046a       ldr      r4, [r0, #0x20]
0x081ec032: 002c       cmp      r4, #0
0x081ec034: f9d0       beq      #0x81ec02a
0x081ec036: 0029       cmp      r1, #0
0x081ec038: f7d0       beq      #0x81ec02a
0x081ec03a: 002c       cmp      r4, #0
0x081ec03c: f5d0       beq      #0x81ec02a
0x081ec03e: 6168       ldr      r1, [r4, #4]
0x081ec040: 2846       mov      r0, r5
0x081ec042: dff795f8   bl       #0x81cb170
0x081ec046: 0028       cmp      r0, #0
0x081ec048: f0d0       beq      #0x81ec02c
0x081ec04a: 2468       ldr      r4, [r4]
0x081ec04c: f5e7       b        #0x81ec03a
```

Checklist:
- (a) Exits: `pop {r3, r4, r5, pc}` @0x081ec02e only, reached with r0 = 0
  (null list / null head / null probe / list end) or r0 = node (probe
  verdict 0). No tail branch/call.
- (b) None. (c) None. (d) No literal pool (census agrees).
- (e) Callee: 0x081CB170 (a1 restored from r5, [node+4], a2, a3) inside
  the walk loop; node advances via [node+0]. The a1==0 check happens once,
  before the loop (r1 is then reused as the call's second arg) — both
  sources reproduce exactly that placement.

C: **CLEAN.** Rust: **CLEAN.**

### 7. 0x082a1484 — span 42 B — C CLEAN, Rust CLEAN

Sources: C `cwork/ij3/variants/0x082a1484.c`;
Rust `src/rust/resolve_and_dispatch__082a1484.rs`.

```
0x082a1484: 10b5       push     {r4, lr}
0x082a1486: 0388       ldrh     r3, [r0]
0x082a1488: 0344       add      r3, r0
0x082a148a: 0446       mov      r4, r0
0x082a148c: 13f8030c   ldrb     r0, [r3, #-0x3]
0x082a1490: 2ff00efb   bl       #0x82d0ab0
0x082a1494: 4379       ldrb     r3, [r0, #5]
0x082a1496: 012b       cmp      r3, #1
0x082a1498: 05d1       bne      #0x82a14a6
0x082a149a: 2246       mov      r2, r4
0x082a149c: 4421       movs     r1, #0x44
0x082a149e: 2ff077fc   bl       #0x82d0d90
0x082a14a2: 0020       movs     r0, #0
0x082a14a4: 10bd       pop      {r4, pc}
0x082a14a6: 2046       mov      r0, r4
0x082a14a8: 67f052fe   bl       #0x8309150
0x082a14ac: f9e7       b        #0x82a14a2
```

Checklist:
- (a) One return: `pop {r4, pc}` @0x082a14a4 with r0 = 0 on both dispatch
  paths. No tail branch/call (both dispatch calls are `bl` with a
  following join to the return).
- (b) None. (c) None. (d) No literal pool (census agrees).
- (e) Callees: 0x082D0AB0 (ldrb[end-3], a1, a2, end); then on
  [found+5] == 1: 0x082D0D90 (found, 0x44, a0, flag); else
  0x08309150 (a0, …). Note: in the else path the asm leaves r1/r2 as the
  first call clobbered them and passes r3 = flag; both sources model the
  args as (a0, a1, a2, flag) — the standing modelling convention for
  caller-saved registers, identical in C and Rust, not an asm-vs-source
  disagreement on any checklist item.

C: **CLEAN.** Rust: **CLEAN.**

---

## Block 2 — the tail-class records

For each: the worklist flags tail-class membership (`tail_affected` /
`tail_exits`). The disassembly below states the stock exit form exactly.

### 8. 0x0825ef5c — span 40 B — FINDING (C and Rust), item (a)

Sources: C `src/app/0825/update_cached_byte_if_changed__0825ef5c.c`;
Rust `src/rust/update_cached_byte_if_changed__0825ef5c.rs`.

```
0x0825ef5c: 0346       mov      r3, r0
0x0825ef5e: 10b5       push     {r4, lr}
0x0825ef60: 0849       ldr      r1, [pc, #0x20]  ; pool@0x0825ef84 = 0x060bab37
0x0825ef62: 0446       mov      r4, r0
0x0825ef64: 0122       movs     r2, #1
0x0825ef66: 0848       ldr      r0, [pc, #0x20]  ; pool@0x0825ef88 = 0x08339008
0x0825ef68: aaf07af9   bl       #0x8309260
0x0825ef6c: 074b       ldr      r3, [pc, #0x1c]  ; pool@0x0825ef8c = 0x1423b3a0
0x0825ef6e: 1b68       ldr      r3, [r3]
0x0825ef70: 3bb1       cbz      r3, #0x825ef82
0x0825ef72: 1a7b       ldrb     r2, [r3, #0xc]
0x0825ef74: a242       cmp      r2, r4
0x0825ef76: 04d0       beq      #0x825ef82
0x0825ef78: 1c73       strb     r4, [r3, #0xc]
0x0825ef7a: bde81040   pop.w    {r4, lr}
0x0825ef7e: fdf7f3b9   b.w      #0x825c368
0x0825ef82: 10bd       pop      {r4, pc}
```

Checklist:
- (a) TWO exits. Normal return `pop {r4, pc}` @0x0825ef82 (bytes `10bd`)
  when the cached pointer is 0 or the cached byte already equals a0.
  On the changed path (store @0x0825ef78 executed) the exit is a
  **tail branch**: `pop.w {r4, lr}` @0x0825ef7a (bytes `bde81040` — LR
  restored, NOT pc) followed by `b.w 0x0825c368` @0x0825ef7e
  (bytes `fdf7f3b9`). 0x0825C368 is a full function entry
  (`push {r0, r1, r2, lr}` @0x0825c368, bytes `07b5`); control reaches it
  with r0 = the 0x08309260 result and never returns through this record.
  Worklist `tail_exits = 1` confirmed from the bytes.
- (b) None. (c) None.
- (d) Pool (at span end 0x0825ef84, outside the census span):
  0x060BAB37, 0x08339008, 0x1423B3A0 — all match both sources.
- (e) Callee: 0x08309260 (0x08339008, 0x060BAB37, 1, a0) — matches.

**FINDING — C:** item (a). The C twin performs the conditional store and
then `return res;` on every path. It has no tail branch to 0x0825C368;
on the changed path it returns the 0x08309260 result to the caller
instead of tail-transferring to 0x0825C368.
**FINDING — Rust:** item (a), same evidence. The port likewise ends
`res` on every path; no tail transfer to 0x0825C368.

### 9. 0x081d7460 — span 54 B — FINDING (C and Rust), item (a)

Sources: C `cwork/ij/variants/0x081d7460.c`; Rust `src/rust/fn_081d7460.rs`.

```
0x081d7460: 0022       movs     r2, #0
0x081d7462: 08b5       push     {r3, lr}
0x081d7464: 1146       mov      r1, r2
0x081d7466: 0123       movs     r3, #1
0x081d7468: 42f20350   movw     r0, #0x2503
0x081d746c: 01f0dcff   bl       #0x81d9428
0x081d7470: 0022       movs     r2, #0
0x081d7472: 0123       movs     r3, #1
0x081d7474: 1146       mov      r1, r2
0x081d7476: 40f20150   movw     r0, #0x501
0x081d747a: 01f0d5ff   bl       #0x81d9428
0x081d747e: 0022       movs     r2, #0
0x081d7480: 1146       mov      r1, r2
0x081d7482: 1620       movs     r0, #0x16
0x081d7484: 09f0d2fb   bl       #0x81e0c2c
0x081d7488: 0520       movs     r0, #5
0x081d748a: 02f08ffb   bl       #0x81d9bac
0x081d748e: bde80840   pop.w    {r3, lr}
0x081d7492: 02f0d3bb   b.w      #0x81d9c3c
```

Checklist:
- (a) ONE exit only, and it is a **tail branch**: `pop.w {r3, lr}`
  @0x081d748e (bytes `bde80840` — LR restored, NOT pc) followed by
  `b.w 0x081D9C3C` @0x081d7492 (bytes `02f0d3bb`). There is no return
  instruction anywhere in the span. 0x081D9C3C is not a function entry
  but a shared tail block inside another function
  (`movs r2, #0` / `str r2, [r0, #8]` / `strb r2, [r0, #0x18]` /
  `b.w 0x081d9c20` @0x081d9c3c), reached with r0 = the 0x081D9BAC
  result. Worklist `tail_exits = 1` confirmed; the worklist's
  `tail_unknown = yes` is resolved by the disassembly: the exit form is
  unambiguous from the bytes.
- (b) None. (c) None. (d) No literal pool (constants via `movw`:
  0x2503, 0x0501, 0x16, 5 — all match both sources).
- (e) Callees in order: 0x081D9428 (0x2503, 0, 0, 1),
  0x081D9428 (0x0501, 0, 0, 1), 0x081E0C2C (0x16, 0, 0, 1),
  0x081D9BAC (5, 0, 0, 1) — all match both sources.

**FINDING — C:** item (a). The C twin ends
`return ext_081d9bac(5u, 0u, 0u, 1u);` — a plain return of the last
call's result. Stock never returns from this record; it tail-branches
to 0x081D9C3C.
**FINDING — Rust:** item (a), same evidence. The port's last expression
is the 0x081D9BAC call result returned to the caller; no tail transfer
to 0x081D9C3C.

### 10. 0x081d7d6e — census span 1402 B (artefact) — FINDING (C and Rust), item (a)

Sources: C `cwork/ij/variants/0x081d7d6e.c`;
Rust `src/rust/return_first_arg_2__081d7d6e.rs`.

The record's own code is the 4-byte entry stub only. Stock bytes at the
entry (span start):

```
0x081d7d6e: 0323       movs     r3, #3
0x081d7d70: 17e7       b        #0x81d7ba2
0x081d7d72: 0423       movs     r3, #4        ; sibling stub, next record over
0x081d7d74: 15e7       b        #0x81d7ba2
```

Shared tail target 0x081D7BA2 (outside and BELOW the census span — it
belongs to the parent body):

```
0x081d7ba2: c4f8d030   str.w    r3, [r4, #0xd0]
0x081d7ba6: 2046       mov      r0, r4
0x081d7ba8: fff71efe   bl       #0x81d77e8
...
```

Provenance of the stub: inside the artefactual extent, the parent body
dispatches through an absolute-address table loaded into pc —
`cmp r3, #4` / `bhi` @0x081d7dcc–ce, `adr r2, #4` @0x081d7dd0,
`ldr.w pc, [r2, r3, lsl #2]` @0x081d7dd2 — table at 0x081D7DD8, 5 words
(r3 ≤ 4), read from the image: `0x081d7ba1, 0x081d7d67, 0x081d7d6b,
0x081d7d6f, 0x081d7d73` (thumb addresses; 0x081d7d6f = this record's
entry | 1). The table bytes are data, not code; this is a register-indexed
`ldr pc` dispatch, NOT a TBB/TBH (none exists in the span).

Checklist (for the record = the entry stub):
- (a) Exit: **tail branch** — `b 0x081D7BA2` @0x081d7d70 (bytes `17e7`)
  after setting r3 = 3. No return; the stub does not touch r0.
  Worklist `tail_exits = 1` confirmed.
- (b) No TBB/TBH for this record. (The `ldr.w pc` table above belongs to
  the parent body inside the census extent, not to the stub.)
- (c) None in the stub. (The parent body's `ldr.w pc, [r2, r3, lsl #2]`
  @0x081d7dd2 is register-indirect with r3 the bounded dispatch index —
  parent code, recorded here only because it sits inside the extent.)
- (d) No literal pool in the stub.
- (e) Callee set: none — the stub calls nothing; it tail-branches.
- Extent note: the 1402 B census span (sweep: 520 insns, 1402/1402 B)
  runs on through the rest of the parent body and further functions;
  it is the worklist's ARTEFACT / trivial-entry case, not one function.
  Only the first 4 bytes are this record.

**FINDING — C:** item (a) + semantics. The C twin is
`return a0;` — it returns the first argument unchanged, sets no r3,
and tail-branches nowhere. Stock sets r3 = 3 and tail-branches to
0x081D7BA2, whose block consumes r3 and r4 (the caller's context) —
behaviour the twin does not reproduce in any form.
**FINDING — Rust:** item (a) + semantics, same evidence. The port body
is `a0` — identical misrender to the C twin, checked against the asm
directly (not via C).

---

## Verdict summary

| # | Record | Block | C | Rust | Basis |
|---|--------|-------|---|------|-------|
| 1 | 0x082704d0 | 1 | CLEAN | CLEAN | return-only exit; pool consts 0x082705BD/0x0832C29B/0x0832C294; callees 0x08283798, 0x08283FE4 |
| 2 | 0x081faf6c | 1 | CLEAN | CLEAN | pop-pc return; pool 0x142313B0/0x0830A5A0; callees 0x081FA5D4, 0x08309DE0 |
| 3 | 0x081f7560 | 1 | CLEAN | CLEAN | pop-pc return; callee 0x081F7474 (…, 1) |
| 4 | 0x0823d220 | 1 | CLEAN | CLEAN | ldr-pc return; pool 0x1420768D/0x0609D9DC/0x08339318; callees 0x081D44D4, 0x08309260 |
| 5 | 0x082de130 | 1 | CLEAN | CLEAN | leaf, bx lr; pool 0x04297350/0x04025B98; bfc = & ~7 |
| 6 | 0x081ec024 | 1 | CLEAN | CLEAN | pop-pc returns; callee 0x081CB170 in walk loop |
| 7 | 0x082a1484 | 1 | CLEAN | CLEAN | pop-pc return of 0; callees 0x082D0AB0, 0x082D0D90, 0x08309150 |
| 8 | 0x0825ef5c | 2 | FINDING (a) | FINDING (a) | stock tail `b.w 0x0825C368` on changed path; sources return |
| 9 | 0x081d7460 | 2 | FINDING (a) | FINDING (a) | stock sole exit tail `b.w 0x081D9C3C`; sources return |
| 10 | 0x081d7d6e | 2 | FINDING (a) | FINDING (a) | stock stub `movs r3,#3; b 0x081D7BA2`; sources `return a0` |

Counts: 20 source-verdicts — 14 CLEAN, 6 FINDING. All 6 findings are
checklist item (a), exit form, tail class; in all 3 Block-2 records the
C twin and the Rust port inherit the identical misrender, which is
exactly the defect shape TOOLING-P0B §4 said the standing gate cannot
see. No asm-vs-C disagreement exists in Block 1. No TBB/TBH table, and
no record-internal register-indirect branch/call, exists in any of the
10 records.

Scratch (disassembly listings per record, source extracts):
`decomp/cwork/oz/asm-audit-scratch/` (uncommitted working files).
