# MW-SPIKE3 verification notes (proposer-only; no names assigned)

Rule (RESULTS-MW.md, SPIKE 3, pre-registered): proposals count only at
BSim similarity >= 0.70; every proposal verified against the
disassembly before it counts; ADOPT iff verified precision >= 80%
among >=0.70 proposals AND >= 8/30 verified identifications.

Measured (verify_mw3.py, as printed):
  proposals 0 verified 0 precision None yield 0/30
=> 0 proposals at >=0.70, so precision is undefined (0/0) and yield
   is 0/30. ADOPT bar NOT met. Verdict: REJECT (do not adopt).

Per-sample table. 'best match' is the highest-similarity BSim return
at any similarity (QueryNearest thresh=0.0); evidence = capstone
Thumb disassembly of the sample function (first instructions).

| sample | size B | insns | best match (exe, name, addr) | sim | >=0.70 proposals | verified? | disasm evidence (first insns) |
|---|---|---|---|---|---|---|---|
| 0x081fcd20 | 204 | 79 | cm4_s865.bin, alloc_struct_install_handlers, 0x08240064 | 0.165 | 0 | no | push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}; mov sb, r3; ldr r3, [pc, #0xc4]; mov r5, r2 |
| 0x0820c1e6 | 22 | 10 | (no matches returned) | - | 0 | no | push {r4, r5}; mov r3, r0; cbz r0, #0x820c1f6; cbz r1, #0x820c1f6 |
| 0x0820f298 | 60 | 25 | (no matches returned) | - | 0 | no | push {r4, lr}; cbz r0, #0x820f2cc; ldr r4, [r0]; cbz r4, #0x820f2bc |
| 0x08210ae8 | 40 | 19 | (no matches returned) | - | 0 | no | ldr r2, [pc, #0x24]; push {r4, lr}; movs r3, #5; movs r4, #0 |
| 0x08210b48 | 88 | 40 | (no matches returned) | - | 0 | no | push {r0, r1, r2, r4, r5, r6, r7, lr}; ldr r7, [pc, #0x54]; mov r5, r0; mov r6, r1 |
| 0x0821315c | 24 | 2 | (no matches returned) | - | 0 | no | ldr r0, [pc, #0]; bx lr |
| 0x08228ea0 | 102 | 44 | (no matches returned) | - | 0 | no | push {r4, r5, r6, r7, lr}; ldr r7, [pc, #0x64]; ldrb r3, [r7, #1]; cmp r3, #1 |
| 0x082511b4 | 74 | 31 | (no matches returned) | - | 0 | no | push {r4, lr}; mov r4, r0; sub sp, #0x18; cbz r1, #0x82511ce |
| 0x08281984 | 30 | 14 | (no matches returned) | - | 0 | no | push {r4, lr}; ldr r4, [pc, #0x1c]; mov r3, r0; mov r0, r4 |
| 0x08281b58 | 56 | 24 | (no matches returned) | - | 0 | no | cmp r2, #0x10; push {r0, r1, r2, r3, r4, r5, r6, lr}; mov r4, r1; bhi #0x8281b88 |
| 0x082828f4 | 128 | 47 | (no matches returned) | - | 0 | no | push.w {r4, r5, r6, r7, r8, lr}; sub sp, #0x18; cmp r0, #0x22; mov r5, r1 |
| 0x08282d90 | 24 | 11 | (no matches returned) | - | 0 | no | push {r4, lr}; mov r4, r1; bl #0x8282c98; cbz r0, #0x8282da4 |
| 0x082914b8 | 12 | 5 | (no matches returned) | - | 0 | no | cbnz r2, #0x82914c0; movs r2, #0x17; b.w #0x827a784; movs r2, #0x1b |
| 0x0829688c | 52 | 18 | (no matches returned) | - | 0 | no | push {r4, lr}; bl #0x82977d4; cbz r0, #0x82968a4; bl #0x82977e4 |
| 0x082b7bd0 | 96 | 45 | (no matches returned) | - | 0 | no | ldrb r3, [r0, #1]; cmp r3, #1; bne #0x82b7bec; ldrh r3, [r0, #0x12] |
| 0x082bb66a | 48 | 21 | (no matches returned) | - | 0 | no | push {r4}; mov r3, r0; ldrh r4, [r1]; mov r0, r1 |
| 0x082d26d0 | 128 | 52 | (no matches returned) | - | 0 | no | push.w {r3, r4, r5, r6, r7, r8, sb, lr}; mov r6, r0; mov r7, r1; mov sb, r2 |
| 0x082d285e | 10 | 3 | (no matches returned) | - | 0 | no | movs r3, #4; orr r1, r1, #6; b.w #0x82d261e |
| 0x082d31c8 | 208 | 80 | (no matches returned) | - | 0 | no | push.w {r3, r4, r5, r6, r7, r8, sb, lr}; mov sb, r3; ldr r3, [r1, #4]; mov r5, r0 |
| 0x082dc5e8 | 336 | 124 | (no matches returned) | - | 0 | no | push.w {r4, r5, r6, r7, r8, lr}; ldrb.w r3, [r1, #0x2c]; sub sp, #0x18; mov r5, r0 |
| 0x082f3308 | 650 | 197 | (no matches returned) | - | 0 | no | push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}; sub sp, #0x5c; mov fp, r0; mov r6, r1 |
| 0x082f58d8 | 250 | 90 | (no matches returned) | - | 0 | no | push {r4, r5, r6, r7}; mov r4, r0; ldr r5, [r0, #0x10]; ldr r2, [r0, #0x14] |
| 0x082f9354 | 80 | 28 | (no matches returned) | - | 0 | no | push {r0, r1, r4, lr}; str r0, [sp, #4]; movs r0, #0x10; bl #0x8309830 |
| 0x082fd8c8 | 138 | 51 | (no matches returned) | - | 0 | no | push {r4, r5, r6, r7, lr}; sub sp, #0x5c; mov r5, r1; mov r6, r0 |
| 0x08308dc0 | 10 | 5 | (no matches returned) | - | 0 | no | push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0} |
| 0x08309010 | 10 | 5 | (no matches returned) | - | 0 | no | push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0} |
| 0x08309180 | 10 | 5 | (no matches returned) | - | 0 | no | push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0} |
| 0x08309530 | 10 | 5 | (no matches returned) | - | 0 | no | push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0} |
| 0x08309a80 | 10 | 5 | (no matches returned) | - | 0 | no | push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0} |
| 0x0830a0e0 | 10 | 5 | (no matches returned) | - | 0 | no | push {r0}; ldr r0, [pc, #8]; mov ip, r0; pop {r0} |

Only one sample returned any match at all: 0x081fcd20 ->
alloc_struct_install_handlers @0x08240064 (cm4_s865.bin), sim
0.16531074409372373, signif 2.7395707582482114 (raw line in
query_results.jsonl). Below the 0.70 threshold: not a proposal,
not verified, does not count.

Positive control (same QueryBSim.java, same DB): the 34 S705
functions whose decided names also exist in the S865 registry were
queried against the DB. Only 1/34 (nvdm_cksum_section) returned
any match (its S865 twin at sim 1.0); 33/34 returned no matches at
all, not even self-matches (raw: control_results.jsonl).
Signature generation itself is proven on both sides: DB-side
bsim listfuncs counts 670/48/50/146 lines for
cm4_s865/cm4_s705/cm4_s605/cm4_boot (program function counts
668/46/48/145, +2/+2/+2/+1 header lines), and query-side
generatesigs signed all 30 sample functions (query-side-listfuncs.txt).
So the empty result is a BSim feature-vector property of this
corpus (call-heavy, feature-sparse Thumb-2 functions return no
nearest neighbours), not a missing-signature artefact. It also
means the spike cannot distinguish 'no true counterpart in DB'
from 'counterpart present but vector-invisible' for these callees.
