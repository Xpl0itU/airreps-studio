/*
 * Unassigned — no module evidence yet — module file (decomp/src/unassigned/cluster_08220000.S).
 *
 * Each function keeps its own .text.func_<addr> section;
 * tools/pipeline.py byte-compares every section against
 * the original image. See decomp/MODULES.md, STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16

/*
 * fn_08221a30 — flash 0x08221A30 (app+0x57A30), 20 bytes (code + literal pool; census extent 16 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x0821E638. No pool strings.
 * Registers: saves {r4, lr}; returns via {r4, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y adjacent tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_08221a30, "ax", %progbits
    .global fn_08221a30
    .type fn_08221a30, %function
fn_08221a30:
    .global app_fn_08221a30
    .type app_fn_08221a30, %function
app_fn_08221a30:
    push {r4, lr}
    ldr r4, [pc, #0xc]
    movs r0, #2
    mov r1, r4
    bl ext_0821e638
    mov r0, r4
    pop {r4, pc}
    .word 0x14234848  @ pool +0x10
    .size fn_08221a30, .-fn_08221a30

/*
 * fn_08221b84 — flash 0x08221B84 (app+0x57B84), 12 bytes (code + literal pool; census extent 6 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. No pool strings.
 * Registers: in/out: per the instruction sequence in the body; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y adjacent tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_08221b84, "ax", %progbits
    .global fn_08221b84
    .type fn_08221b84, %function
fn_08221b84:
    .global app_fn_08221b84
    .type app_fn_08221b84, %function
app_fn_08221b84:
    ldr r3, [pc, #4]
    ldrb r0, [r3, #0x1c]
    bx lr
    nop
    .word 0x14234842  @ pool +0x8
    .size fn_08221b84, .-fn_08221b84

/*
 * fn_08221b9c — flash 0x08221B9C (app+0x57B9C), 196 bytes (code + literal pool; census extent 158 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x0821EBEC, 0x0821EC18, 0x0821EC48, 0x0821EC58, 0x083056A8, 0x08309260, 0x08309DE0. No pool strings.
 * Registers: saves {r4, r5, r6, lr}; returns via {r4, r5, r6, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y adjacent tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_08221b9c, "ax", %progbits
    .global fn_08221b9c
    .type fn_08221b9c, %function
fn_08221b9c:
    .global app_fn_08221b9c
    .type app_fn_08221b9c, %function
app_fn_08221b9c:
    push {r4, r5, r6, lr}
    ldr r1, [pc, #0x9c]
    ldr r0, [pc, #0x9c]
    ldr r6, [pc, #0xa0]
    movs r2, #0
    bl ext_08309260
    bl ext_0821ec18
    ldr r1, [pc, #0x94]
    ldr r0, [pc, #0x94]
    movs r2, #6
    bl ext_083056a8
    cmp r0, #0
    beq .L8221c2c_08221b9c
    ldr r0, [pc, #0x88]
    movs r2, #6
    mov r1, r6
    bl ext_08309de0
    movs r4, #1
.L8221bc8_08221b9c:
    ldr r1, [pc, #0x80]
    ldr r0, [pc, #0x84]
    movs r2, #6
    bl ext_083056a8
    cbz r0, .L8221be0_08221b9c
    ldr r1, [pc, #0x74]
    ldr r0, [pc, #0x78]
    movs r2, #6
    bl ext_08309de0
    movs r4, #1
.L8221be0_08221b9c:
    ldr r5, [pc, #0x70]
    ldrb r3, [r6, #0x1c]
    ldrb r2, [r5]
    ldr r1, [pc, #0x70]
    ldr r0, [pc, #0x70]
    cmp r2, r3
    mov.w r2, #0x10
    itt ne
    strbne r3, [r5]
    movne r4, #1
    bl ext_083056a8
    cbz r0, .L8221c08_08221b9c
    ldr r1, [pc, #0x58]
    ldr r0, [pc, #0x5c]
    movs r2, #0x10
    bl ext_08309de0
    movs r4, #1
.L8221c08_08221b9c:
    ldrb r3, [r6, #0x1d]
    ldrb.w r2, [r5, #0x27]
    cmp r2, r3
    beq .L8221c30_08221b9c
    strb.w r3, [r5, #0x27]
    bl ext_0821ec48
.L8221c1a_08221b9c:
    movs r0, #0xc
    bl ext_0821ebec
    pop.w {r4, r5, r6, lr}
    movs r1, #0
    movs r0, #0xc
    b.w ext_0821ec58
.L8221c2c_08221b9c:
    mov r4, r0
    b .L8221bc8_08221b9c
.L8221c30_08221b9c:
    bl ext_0821ec48
    cmp r4, #0
    bne .L8221c1a_08221b9c
    pop {r4, r5, r6, pc}
    nop
    .word 0x060855d0  @ pool +0xa0
    .word 0x08338c88  @ pool +0xa4
    .word 0x14234842  @ pool +0xa8
    .word 0x1423481c  @ pool +0xac
    .word 0x14234848  @ pool +0xb0
    .word 0x14234815  @ pool +0xb4
    .word 0x14234812  @ pool +0xb8
    .word 0x1423484e  @ pool +0xbc
    .word 0x14234823  @ pool +0xc0
    .size fn_08221b9c, .-fn_08221b9c

/*
 * fn_08221a10 — flash 0x08221A10 (app+0x57A10), 32 bytes (code + literal pool; census extent 28 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x0821E638, 0x08309DE0. No pool strings.
 * Registers: saves {r0, r1, r2, lr}; returns per the body; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y adjacent tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_08221a10, "ax", %progbits
    .global fn_08221a10
    .type fn_08221a10, %function
fn_08221a10:
    .global app_fn_08221a10
    .type app_fn_08221a10, %function
app_fn_08221a10:
    push {r0, r1, r2, lr}
    mov r1, r0
    str r0, [sp, #4]
    movs r0, #2
    bl ext_0821e638
    ldr r1, [sp, #4]
    ldr r0, [pc, #0xc]
    movs r2, #6
    add sp, #0xc
    ldr.w lr, [sp], #4
    b.w ext_08309de0
    .word 0x14234848  @ pool +0x1c
    .size fn_08221a10, .-fn_08221a10

/*
 * fn_08221b50 — flash 0x08221B50 (app+0x57B50), 52 bytes (code + literal pool; census extent 34 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x08309260. No pool strings.
 * Registers: saves {r0, r1, r2, r4, r5, lr}; returns via {r4, r5, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y adjacent tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_08221b50, "ax", %progbits
    .global fn_08221b50
    .type fn_08221b50, %function
fn_08221b50:
    .global app_fn_08221b50
    .type app_fn_08221b50, %function
app_fn_08221b50:
    push {r0, r1, r2, r4, r5, lr}
    ldr r5, [pc, #0x20]
    ldr r1, [pc, #0x20]
    ldrb r3, [r5, #0x1c]
    str r3, [sp, #4]
    ldr r3, [pc, #0x20]
    ldrb r3, [r3]
    str r3, [sp]
    mov r4, r0
    mov r3, r0
    movs r2, #3
    ldr r0, [pc, #0x18]
    bl ext_08309260
    strb r4, [r5, #0x1c]
    add sp, #0xc
    pop {r4, r5, pc}
    nop
    .word 0x14234842  @ pool +0x24
    .word 0x06085558  @ pool +0x28
    .word 0x14234812  @ pool +0x2c
    .word 0x08338c88  @ pool +0x30
    .size fn_08221b50, .-fn_08221b50

/*
 * fn_08221d94 — flash 0x08221D94 (app+0x57D94), 52 bytes (code + literal pool; census extent 36 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x08309260. No pool strings.
 * Registers: saves {r0, r1, r2, r4, r5, lr}; returns via {r4, r5, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y adjacent tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_08221d94, "ax", %progbits
    .global fn_08221d94
    .type fn_08221d94, %function
fn_08221d94:
    .global app_fn_08221d94
    .type app_fn_08221d94, %function
app_fn_08221d94:
    push {r0, r1, r2, r4, r5, lr}
    ldr r5, [pc, #0x20]
    ldr r1, [pc, #0x20]
    ldrb r3, [r5, #0x1d]
    str r3, [sp, #4]
    ldr r3, [pc, #0x20]
    ldrb.w r3, [r3, #0x27]
    str r3, [sp]
    mov r4, r0
    mov r3, r0
    movs r2, #3
    ldr r0, [pc, #0x14]
    bl ext_08309260
    strb r4, [r5, #0x1d]
    add sp, #0xc
    pop {r4, r5, pc}
    .word 0x14234842  @ pool +0x24
    .word 0x06085740  @ pool +0x28
    .word 0x14234812  @ pool +0x2c
    .word 0x08338c88  @ pool +0x30
    .size fn_08221d94, .-fn_08221d94

/*
 * fn_082204f0 — flash 0x082204F0 (app+0x564F0), 732 bytes (code + literal pool; census extent 668 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x0820C1E6, 0x0820C1FC, 0x0820C214, 0x0821EC18, 0x0821EC48, 0x08220054, 0x082200BC, 0x082201AC. No pool strings.
 * Registers: saves {r4, r5, r6, r7, r8, sb, sl, fp, lr}; returns via {r4, r5, r6, r7, r8, sb, sl, fp, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y largest tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_082204f0, "ax", %progbits
    .global fn_082204f0
    .type fn_082204f0, %function
fn_082204f0:
    .global app_fn_082204f0
    .type app_fn_082204f0, %function
app_fn_082204f0:
    push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
    mov r4, r1
    sub sp, #0x24
    mov r7, r0
    cbz r0, .L82204fe_082204f0
    cbnz r1, .L822050a_082204f0
.L82204fe_082204f0:
    ldr r1, [pc, #0x28c]
    movs r2, #0
.L8220502_082204f0:
    ldr r0, [pc, #0x28c]
    bl ext_08309260
    b .L8220584_082204f0
.L822050a_082204f0:
    ldrh r3, [r1, #4]
    ldr r0, [pc, #0x280]
    ldr r1, [pc, #0x284]
    movs r2, #1
    bl ext_08309260
    ldrb r3, [r7]
    str r3, [sp, #0x10]
    ldrb r3, [r7, #1]
    str r3, [sp, #0xc]
    ldrb r3, [r7, #2]
    str r3, [sp, #8]
    ldrb r3, [r7, #3]
    str r3, [sp, #4]
    ldrb r3, [r7, #4]
    str r3, [sp]
    ldrb r3, [r7, #5]
    ldr r1, [pc, #0x268]
    ldr r0, [pc, #0x260]
    movs r2, #6
    bl ext_08309260
    bl ext_0821ec18
    mov r0, r7
    bl ext_08220054
    mov r6, r0
    cmp r0, #0
    bne .L82205bc_082204f0
    ldr.w sb, [pc, #0x27c]
    str r0, [sp, #0x18]
    strh.w r0, [sp, #0x1c]
    mov r5, r0
    mov.w r8, #0xc
.L8220556_082204f0:
    cmp r5, #4
    bne .L822055e_082204f0
    movs r6, #0
    b .L8220570_082204f0
.L822055e_082204f0:
    mla.w r6, r8, r5, sb
    movs r2, #6
    mov r1, r6
    add r0, sp, #0x18
    bl ext_0820c214
    cbnz r0, .L822058c_082204f0
    strb r5, [r6, #6]
.L8220570_082204f0:
    ldr r1, [pc, #0x228]
    ldr r0, [pc, #0x21c]
    str r5, [sp]
    mov r3, r6
    movs r2, #2
    bl ext_08309260
    cbnz r6, .L8220590_082204f0
.L8220580_082204f0:
    bl ext_0821ec48
.L8220584_082204f0:
    movs r0, #1
.L8220586_082204f0:
    add sp, #0x24
    pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
.L822058c_082204f0:
    adds r5, #1
    b .L8220556_082204f0
.L8220590_082204f0:
    movs r2, #6
    mov r1, r7
    mov r0, r6
    bl ext_0820c1e6
    mov.w r8, #1
.L822059e_082204f0:
    ldr r5, [r6, #8]
    cbnz r5, .L82205ee_082204f0
    mov.w r0, #0x3e8
    bl ext_08309830
    mov r3, r0
    str r0, [r6, #8]
    cbnz r0, .L82205c2_082204f0
    mov r2, r0
    ldr r1, [pc, #0x1ec]
    ldr r0, [pc, #0x1d8]
    bl ext_08309260
    b .L8220580_082204f0
.L82205bc_082204f0:
    mov.w r8, #0
    b .L822059e_082204f0
.L82205c2_082204f0:
    ldr r1, [pc, #0x1e0]
    ldr r0, [pc, #0x1c8]
    movs r2, #1
    bl ext_08309260
    mov r1, r5
    ldr r0, [r6, #8]
    mov.w r2, #0x3e8
    bl ext_0820c1fc
    ldr r5, [r6, #8]
    cmp.w r8, #0
    beq .L82205ee_082204f0
    movs r2, #6
    mov r1, r7
    mov r0, r5
    bl ext_0820c1e6
    movs r3, #0x14
    strh r3, [r5, #6]
.L82205ee_082204f0:
    ldr r3, [pc, #0x1b8]
    ldrh r7, [r5, #6]
    str r3, [sp, #0x18]
    ldrb r3, [r4]
    ldrb.w ip, [r4, #0x1b]
    add r2, sp, #0x20
    add r3, r2
    mov.w lr, #0x18
    ldrb.w r6, [r3, #-0x8]
    movs r2, #0
    adds r6, #0xe
.L822060a_082204f0:
    cmp r2, ip
    blo .L822063c_082204f0
    ldrb r1, [r4, #0x19]
    movs r3, #0
.L8220612_082204f0:
    cmp r3, r1
    blo .L822067a_082204f0
    mov r3, r6
    ldr r1, [pc, #0x190]
    ldr r0, [pc, #0x174]
    movs r2, #1
    bl ext_08309260
    add.w r3, r7, #0x1e
    add r3, r6
    cmp.w r3, #0x3e8
    ldrh r3, [r5, #6]
    bls .L8220690_082204f0
    ldr r1, [pc, #0x17c]
    ldr r0, [pc, #0x15c]
    movs r2, #1
    bl ext_08309260
    b .L8220580_082204f0
.L822063c_082204f0:
    ldr r3, [r4, #0x20]
    lsls r1, r2, #5
    add.w r0, r3, r2, lsl #5
    ldrb r1, [r3, r1]
    ldrb.w r8, [r0, #0x19]
    add r3, sp, #0x20
    add r1, r3
    adds r6, #6
    ldrb.w r3, [r1, #-0x8]
    add r6, r3
    movs r3, #0
.L8220658_082204f0:
    cmp r3, r8
    blo .L8220660_082204f0
    adds r2, #1
    b .L822060a_082204f0
.L8220660_082204f0:
    ldr r1, [r0, #0x1c]
    mla.w r1, lr, r3, r1
    add.w sb, sp, #0x20
    ldrb r1, [r1, #4]
    add r1, sb
    adds r3, #1
    ldrb.w r1, [r1, #-0x8]
    adds r1, #2
    add r6, r1
    b .L8220658_082204f0
.L822067a_082204f0:
    ldr r0, [r4, #0x1c]
    lsls r2, r3, #5
    adds r3, #1
    ldrb r2, [r0, r2]
    add r0, sp, #0x20
    add r2, r0
    ldrb.w r2, [r2, #-0x8]
    adds r2, #2
    add r6, r2
    b .L8220612_082204f0
.L8220690_082204f0:
    ldrb.w r8, [r5, #8]
    ldr r1, [pc, #0x11c]
    ldr r0, [pc, #0xf8]
    add.w r8, r8, #1
    uxtb.w r8, r8
    movs r2, #2
    strb.w r8, [r5, #8]
    str r3, [sp]
    mov r3, r8
    bl ext_08309260
    ldrh r0, [r5, #6]
    add.w sb, r5, r0
    mov r1, r4
    mov r0, sb
    bl ext_082200bc
    ldrh r3, [r4, #0x14]
    strh r3, [r0]
    ldrh r3, [r4, #0x16]
    strh r3, [r0, #2]
    ldrb r3, [r4, #0x19]
    strb r3, [r0, #4]
    ldrb r3, [r4, #0x1b]
    strb r3, [r0, #5]
    strb.w r8, [r0, #6]
    ldr r2, [r4, #0x20]
    ldrb r1, [r4, #0x1b]
    mov r6, r0
    adds r0, #0xe
    bl ext_082201ac
    ldrb r3, [r4, #0x19]
    ldr r1, [pc, #0xd8]
    mov r7, r0
    movs r2, #1
    ldr r0, [pc, #0xa8]
    bl ext_08309260
    ldrb r3, [r4, #0x19]
    cbnz r3, .L8220728_082204f0
    sub.w r0, r7, sb
    strh.w r0, [r6, #7]
    ldrh.w sb, [r5, #6]
    uxtah.w r0, sb, r0
.L82206fe_082204f0:
    strh r0, [r5, #6]
    ldrh.w r2, [r6, #7]
    ldrh r3, [r5, #6]
    str r2, [sp, #4]
    ldrb r2, [r5, #8]
    str r2, [sp]
    ldr r1, [pc, #0xac]
    ldr r0, [pc, #0x80]
    movs r2, #3
    bl ext_08309260
    ldrh r3, [r5, #6]
    cmp.w r3, #0x3e8
    bls .L8220784_082204f0
    bl ext_0821ec48
    ldr r1, [pc, #0x9c]
    movs r2, #0
    b .L8220502_082204f0
.L8220728_082204f0:
    mov.w sl, #0
    ldr.w r8, [r4, #0x1c]
    ldr.w fp, [pc, #0x94]
    mov r0, sl
.L8220736_082204f0:
    ldrb r2, [r4, #0x19]
    ldr r3, [pc, #0x54]
    cmp r2, sl
    bhi .L822074e_082204f0
    sub.w r0, r0, sb
    strh.w r0, [r6, #7]
    ldrh r3, [r5, #6]
    uxtah.w r0, r3, r0
    b .L82206fe_082204f0
.L822074e_082204f0:
    mov r0, r3
    movs r2, #0
    mov r1, fp
    bl ext_08309260
    mov r1, r8
    mov r0, r7
    bl ext_082200bc
    ldrb.w r2, [r8, #0x1a]
    strb r2, [r0]
    ldrb.w r2, [r8, #0x18]
    strb r2, [r0, #1]
    ldr.w r2, [r8, #0x1c]
    ldrb.w r1, [r8, #0x1a]
    adds r0, #2
    bl ext_082201ac
    add.w sl, sl, #1
    add.w r8, r8, #0x20
    b .L8220736_082204f0
.L8220784_082204f0:
    bl ext_0821ec48
    movs r0, #0
    b .L8220586_082204f0
    .word 0x060839e1  @ pool +0x29c
    .word 0x08338c88  @ pool +0x2a0
    .word 0x06083a27  @ pool +0x2a4
    .word 0x06083a7c  @ pool +0x2a8
    .word 0x06083ad5  @ pool +0x2ac
    .word 0x06083b25  @ pool +0x2b0
    .word 0x06083b6b  @ pool +0x2b4
    .word 0x11050300  @ pool +0x2b8
    .word 0x06083bc0  @ pool +0x2bc
    .word 0x06083c0c  @ pool +0x2c0
    .word 0x06083c5a  @ pool +0x2c4
    .word 0x06083cb8  @ pool +0x2c8
    .word 0x06083d73  @ pool +0x2cc
    .word 0x06083de2  @ pool +0x2d0
    .word 0x142347a0  @ pool +0x2d4
    .word 0x06083d16  @ pool +0x2d8
    .size fn_082204f0, .-fn_082204f0

/*
 * fn_082208f4 — flash 0x082208F4 (app+0x568F4), 812 bytes (code + literal pool; census extent 738 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x0821EC18, 0x0821EC48, 0x08220054, 0x082200BC, 0x08220260, 0x08220334, 0x08220424, 0x082207CC. No pool strings.
 * Registers: saves {r4, r5, r6, r7, r8, sb, sl, fp, lr}; returns via {r4, r5, r6, r7, r8, sb, sl, fp, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y largest tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.func_082208f4, "ax", %progbits
    .global fn_082208f4
    .type fn_082208f4, %function
fn_082208f4:
    .global func_082208f4
    .type func_082208f4, %function
func_082208f4:
    push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
    sub sp, #0x6c
    mov r6, r3
    ldrb r3, [r3]
    str r3, [sp, #4]
    ldrb r3, [r1]
    str r3, [sp]
    mov r5, r0
    ldrh r3, [r1, #4]
    ldr r0, [pc, #0x2cc]
    mov r4, r1
    mov r7, r2
    ldr r1, [pc, #0x2cc]
    movs r2, #3
    bl ext_08309260
    ldrb r3, [r5]
    str r3, [sp, #0x10]
    ldrb r3, [r5, #1]
    str r3, [sp, #0xc]
    ldrb r3, [r5, #2]
    str r3, [sp, #8]
    ldrb r3, [r5, #3]
    str r3, [sp, #4]
    ldrb r3, [r5, #4]
    str r3, [sp]
    ldrb r3, [r5, #5]
    ldr r1, [pc, #0x2b0]
    ldr r0, [pc, #0x2a8]
    movs r2, #6
    bl ext_08309260
    bl ext_0821ec18
    ldrb r3, [r6]
    str r3, [sp, #0x44]
    mov r0, r5
    bl ext_08220054
    mov r6, r0
    cbnz r0, .L8220954_082208f4
.L8220948_082208f4:
    bl ext_0821ec48
    movs r0, #3
.L822094e_082208f4:
    add sp, #0x6c
    pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
.L8220954_082208f4:
    movw.w r0, #0x404
    bl ext_08309830
    mov r5, r0
    cbnz r0, .L8220972_082208f4
    mov r2, r0
    ldr r1, [pc, #0x280]
    ldr r0, [pc, #0x270]
    bl ext_08309260
    bl ext_0821ec48
.L822096e_082208f4:
    movs r0, #1
    b .L822094e_082208f4
.L8220972_082208f4:
    movw.w r2, #0x404
    movs r1, #0
    bl ext_082665c0
    mov r0, r6
    mov.w r2, #0x3e8
    mov r1, r5
    bl ext_082207cc
    mov r6, r0
    cbz r0, .L822099e_082208f4
    ldr r1, [pc, #0x258]
    ldr r0, [pc, #0x248]
    movs r2, #0
    bl ext_08309260
    mov r0, r5
    bl ext_08309e90
    b .L8220948_082208f4
.L822099e_082208f4:
    ldrh r2, [r5, #6]
    ldrb r3, [r5, #8]
    ldr r1, [pc, #0x248]
    str r2, [sp]
    ldr r0, [pc, #0x230]
    movs r2, #2
    bl ext_08309260
    ldrb r2, [r5, #8]
    ldr r3, [sp, #0x44]
    cmp r2, r3
    bhs .L82209cc_082208f4
    ldr r1, [pc, #0x238]
    mov r2, r6
.L82209ba_082208f4:
    ldr r0, [pc, #0x21c]
    bl ext_08309260
.L82209c0_082208f4:
    bl ext_0821ec48
    mov r0, r5
    bl ext_08309e90
    b .L822096e_082208f4
.L82209cc_082208f4:
    cbnz r2, .L82209d2_082208f4
    ldr r1, [pc, #0x224]
    b .L82209ba_082208f4
.L82209d2_082208f4:
    ldr.w sl, [pc, #0x204]
    add.w sb, r5, #0x14
    mov r8, r6
.L82209dc_082208f4:
    ldrb r3, [r5, #8]
    ldr r2, [sp, #0x44]
    cmp r3, r2
    bls .L8220ad8_082208f4
    ldr r3, [sp, #0x44]
    ldr r1, [pc, #0x210]
    movs r2, #1
    mov r0, sl
    bl ext_08309260
    bl ext_0821ec18
    ldrb r3, [r4]
    ldr r1, [pc, #0x204]
    movs r2, #1
    mov r0, sl
    bl ext_08309260
    ldrb.w fp, [r4]
    cmp.w fp, #3
    add.w r6, sb, #1
    bne .L8220a8a_082208f4
    movs r2, #0x10
    adds r1, r4, #4
    mov r0, r6
    bl ext_083056a8
    ldrb r3, [r4, #0x13]
    str r3, [sp, #0x38]
    ldrb r3, [r4, #0x12]
    str r3, [sp, #0x34]
    ldrb r3, [r4, #0x11]
    str r3, [sp, #0x30]
    ldrb r3, [r4, #0x10]
    str r3, [sp, #0x2c]
    ldrb r3, [r4, #0xf]
    str r3, [sp, #0x28]
    ldrb r3, [r4, #0xe]
    str r3, [sp, #0x24]
    ldrb r3, [r4, #0xd]
    str r3, [sp, #0x20]
    ldrb r3, [r4, #0xc]
    str r3, [sp, #0x1c]
    ldrb r3, [r4, #0xb]
    str r3, [sp, #0x18]
    ldrb r3, [r4, #0xa]
    str r3, [sp, #0x14]
    ldrb r3, [r4, #9]
    str r3, [sp, #0x10]
    ldrb r3, [r4, #8]
    str r3, [sp, #0xc]
    ldrb r3, [r4, #7]
    str r3, [sp, #8]
    ldrb r3, [r4, #6]
    str r3, [sp, #4]
    ldrb r3, [r4, #5]
    str r3, [sp]
    clz.w r6, r0
    ldrb r3, [r4, #4]
    ldr r1, [pc, #0x1a4]
    movs r2, #0x10
    mov r0, sl
    lsrs r6, r6, #5
    bl ext_08309260
.L8220a66_082208f4:
    bl ext_0821ec48
    cbz r6, .L8220ab8_082208f4
    cmp.w r8, #0
    beq .L8220afe_082208f4
    bl ext_0821ec48
    ldr r1, [pc, #0x18c]
    ldr r0, [pc, #0x15c]
    movs r2, #0
    bl ext_08309260
    mov r0, r5
    bl ext_08309e90
    movs r0, #2
    b .L822094e_082208f4
.L8220a8a_082208f4:
    cmp.w fp, #2
    bne .L8220aae_082208f4
    movs r2, #4
    adds r1, r4, r2
    mov r0, r6
    bl ext_083056a8
    ldr r3, [r4, #4]
    ldr r1, [pc, #0x168]
    clz.w r6, r0
    lsrs r6, r6, #5
    movs r2, #1
.L8220aa6_082208f4:
    mov r0, sl
    bl ext_08309260
    b .L8220a66_082208f4
.L8220aae_082208f4:
    cmp.w fp, #1
    beq .L8220ae6_082208f4
    bl ext_0821ec48
.L8220ab8_082208f4:
    ldr r3, [sp, #0x44]
    ldrb r2, [r5, #8]
    adds r3, #1
    cmp r3, r2
    bne.w .L8220bc6_082208f4
    bl ext_0821ec48
    cmp.w r8, #0
    beq .L8220bae_082208f4
    ldr r1, [pc, #0x13c]
    ldr r0, [pc, #0x104]
    movs r2, #0
    bl ext_08309260
.L8220ad8_082208f4:
    mov r0, r5
    bl ext_08309e90
    bl ext_0821ec48
    movs r0, #0
    b .L822094e_082208f4
.L8220ae6_082208f4:
    movs r2, #2
    adds r1, r4, #4
    mov r0, r6
    bl ext_083056a8
    clz.w r6, r0
    ldrh r3, [r4, #4]
    ldr r1, [pc, #0x118]
    lsrs r6, r6, #5
    mov r2, fp
    b .L8220aa6_082208f4
.L8220afe_082208f4:
    mov r1, r4
    mov r0, sb
    bl ext_08220334
    ldrb r2, [r0, #4]
    ldrb r3, [r0, #5]
    ldr r1, [pc, #0x108]
    str r2, [sp]
    mov r6, r0
    movs r2, #2
    mov r0, sl
    bl ext_08309260
    ldrb r2, [r6, #5]
    ldrb r3, [r7, #0x1b]
    cmp r2, r3
    blo.w .L82209c0_082208f4
    mov r1, r4
    mov r0, r7
    bl ext_08220260
    ldrh r3, [r6]
    strh r3, [r7, #0x14]
    ldrh r3, [r6, #2]
    strh r3, [r7, #0x16]
    ldrb r3, [r6, #4]
    strb r3, [r7, #0x19]
    ldrb r1, [r6, #5]
    ldr r2, [r7, #0x20]
    strb r1, [r7, #0x1b]
    add.w r0, r6, #0xe
    bl ext_08220424
    ldrb r2, [r7, #0x19]
    ldr r3, [r7, #0x1c]
    mov fp, r0
    cbz r2, .L8220b4e_082208f4
    cbz r3, .L8220b6c_082208f4
.L8220b4e_082208f4:
    mov r8, r3
    movs r3, #0
.L8220b52_082208f4:
    ldrb r2, [r7, #0x19]
    cmp r2, r3
    bhi .L8220b72_082208f4
    ldrh.w r3, [r6, #7]
    mov.w r8, #1
    add sb, r3
.L8220b62_082208f4:
    ldr r3, [sp, #0x44]
    adds r3, #1
    uxtb r3, r3
    str r3, [sp, #0x44]
    b .L82209dc_082208f4
.L8220b6c_082208f4:
    ldr r1, [pc, #0xa8]
    mov r2, r8
    b .L82209ba_082208f4
.L8220b72_082208f4:
    ldr.w r2, [r8, #0x1c]
    str r3, [sp, #0x4c]
    add r1, sp, #0x54
    mov r0, fp
    str r2, [sp, #0x48]
    bl ext_08220334
    mov fp, r0
    add r1, sp, #0x54
    mov r0, r8
    bl ext_082200bc
    ldrb.w r1, [fp, #1]
    strb.w r1, [r8, #0x18]
    mov r0, fp
    ldr r2, [sp, #0x48]
    ldrb.w r1, [r0], #2
    strb.w r1, [r8, #0x1a]
    bl ext_08220424
    ldr r3, [sp, #0x4c]
    add.w r8, r8, #0x20
    adds r3, #1
    b .L8220b52_082208f4
.L8220bae_082208f4:
    ldr r1, [pc, #0x6c]
    ldr r0, [pc, #0x24]
    mov r2, r8
    bl ext_08309260
    bl ext_0821ec48
    mov r0, r5
    bl ext_08309e90
    movs r0, #4
    b .L822094e_082208f4
.L8220bc6_082208f4:
    mov r0, sb
    add r1, sp, #0x54
    bl ext_08220334
    ldrh.w r3, [r0, #7]
    add sb, r3
    b .L8220b62_082208f4
    nop
    .word 0x08338c88  @ pool +0x2e4
    .word 0x0608400c  @ pool +0x2e8
    .word 0x0608406f  @ pool +0x2ec
    .word 0x060840c6  @ pool +0x2f0
    .word 0x0608410f  @ pool +0x2f4
    .word 0x06084158  @ pool +0x2f8
    .word 0x060841b4  @ pool +0x2fc
    .word 0x060841fc  @ pool +0x300
    .word 0x0608424e  @ pool +0x304
    .word 0x06084293  @ pool +0x308
    .word 0x060842db  @ pool +0x30c
    .word 0x060843d1  @ pool +0x310
    .word 0x06084341  @ pool +0x314
    .word 0x060844e6  @ pool +0x318
    .word 0x06084389  @ pool +0x31c
    .word 0x06084431  @ pool +0x320
    .word 0x06084492  @ pool +0x324
    .word 0x06084529  @ pool +0x328
    .size fn_082208f4, .-fn_082208f4

/*
 * fn_08224b48 — flash 0x08224B48 (app+0x5AB48), 4804 bytes (code + literal pool; census extent 4748 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x081CE868, 0x081D7460, 0x081D7508, 0x081D7544, 0x081D7560, 0x081D756A, 0x081D757C, 0x081D7638. Literal pool references 'Timer'.
 * Registers: saves {r4, r5, r6, r7, r8, sb, sl, fp, lr}; returns via {r4, r5, r6, r7, r8, sb, sl, fp, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y largest tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.func_08224b48, "ax", %progbits
    .global fn_08224b48
    .type fn_08224b48, %function
fn_08224b48:
    .global func_08224b48
    .type func_08224b48, %function
func_08224b48:
    push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
    movs r4, #0
    sub sp, #0x44
    ldr r1, [pc, #0x2c8]
    ldr r0, [pc, #0x2cc]
    str r4, [sp, #0x28]
    mov r2, r4
    bl ext_08309260
    mov r2, r4
    movs r1, #4
    movs r0, #0x32
    bl ext_083093b0
    ldr r3, [pc, #0x2bc]
    str r3, [sp, #0x18]
    mov r2, r0
    str r0, [r3]
    cmp r0, #0
    beq.w .L8225dc6_08224b48
    movs r0, #1
    bl ext_08309760
    ldr r3, [pc, #0x2ac]
    ldr r5, [pc, #0x2ac]
    str r0, [r3]
    movs r0, #1
    bl ext_08309760
    ldr r3, [pc, #0x2a8]
    str r0, [r3]
    ldr r3, [pc, #0x2a8]
    str r3, [sp]
    movs r3, #1
    mov r2, r3
    mov.w r1, #0x1f4
    ldr r0, [pc, #0x2a0]
    bl ext_08309920
    mov r1, r4
    str r0, [r5]
    ldr r0, [pc, #0x298]
    bl ext_081d757c
    mov r1, r4
    ldr r0, [pc, #0x294]
    bl ext_082375b2
    movs r2, #0xa0
    mov r1, r4
    ldr r0, [pc, #0x290]
    bl ext_082665c0
    movs r2, #0x30
    mov r1, r4
    ldr r0, [pc, #0x288]
    bl ext_082665c0
    bl ext_081d9c48
    ldr r3, [pc, #0x284]
    str r5, [sp, #0x10]
    ldrb r3, [r3]
    cbnz r3, .L8224bd2_08224b48
    bl ext_082298b4
.L8224bd2_08224b48:
    bl ext_08228b88
    ldr r1, [pc, #0x278]
    movs r0, #0x3b
    bl ext_0820c770
    cbz r0, .L8224bea_08224b48
    ldr r1, [pc, #0x270]
    ldr r0, [pc, #0x23c]
    movs r2, #0
    bl ext_08309e10
.L8224bea_08224b48:
    bl ext_08236f34
    ldr r0, [pc, #0x268]
    bl ext_081d97dc
    ldr r0, [pc, #0x264]
    bl ext_081d97e8
    ldr r3, [pc, #0x264]
    str r3, [sp, #0x14]
    ldr r2, [r3]
    cbnz r2, .L8224c1c_08224b48
    movs r0, #0xc4
    bl ext_08309830
    ldr r3, [sp, #0x14]
    str r0, [r3]
    cbnz r0, .L8224c1c_08224b48
    ldr r1, [pc, #0x254]
    movw.w r2, #0x1909
    add.w r0, r1, #0x49
    bl ext_08267e20
.L8224c1c_08224b48:
    ldr r6, [pc, #0x248]
    ldr r3, [r6]
    cbnz r3, .L8224c3a_08224b48
    movs r0, #0xc4
    bl ext_08309830
    str r0, [r6]
    cbnz r0, .L8224c3a_08224b48
    ldr r1, [pc, #0x23c]
    movw.w r2, #0x190f
    add.w r0, r1, #0x49
    bl ext_08267e20
.L8224c3a_08224b48:
    bl ext_08224908
    adds r0, #1
    bne .L8224c4c_08224b48
    ldr r1, [pc, #0x22c]
    ldr r0, [pc, #0x1d8]
    movs r2, #0
    bl ext_08309260
.L8224c4c_08224b48:
    movs r0, #0
    bl ext_08226c8c
    bl ext_0822a69c
    ldr r1, [pc, #0x21c]
    ldr r7, [pc, #0x21c]
    movs r2, #0
    movs r0, #0xd
    bl ext_081d97f4
    bl ext_08226340
    movs r0, #0x30
    bl ext_08309830
    mov r4, r0
    bl ext_082262b8
    movs r2, #0x28
    add.w r1, r4, #8
    ldr r0, [pc, #0x200]
    bl ext_08309de0
    ldr r0, [pc, #0x1fc]
    bl ext_081df5c0
    movs r3, #0
    mov r2, r0
    mov r1, r3
    movs r0, #0x70
    bl ext_081d9428
    ldr r2, [r4, #4]
    movs r3, #0
    movs r1, #1
    movs r0, #0x70
    bl ext_081d9428
    movs r3, #0
    ldr r2, [r4]
    movs r1, #2
    movs r0, #0x70
    bl ext_081d9428
    mov r0, r4
    bl ext_08309e90
    bl ext_08227bc4
    bl ext_0822880c
    bl ext_082ff52c
    bl ext_08237b24
    movs r2, #0
    movs r1, #0xc3
    ldr r0, [pc, #0x1bc]
    bl ext_082fcedc
    movs r0, #0
    bl ext_082fcf28
    ldr r2, [pc, #0x1b4]
    mov.w r1, #0x100000
    movs r0, #0
    bl ext_081fd440
.L8224cda_08224b48:
    ldr r3, [sp, #0x18]
    mov.w r2, #-1
    ldr r0, [r3]
    add r1, sp, #0x28
    bl ext_08309af0
    cmp r0, #0
    beq .L8224cda_08224b48
    ldr r4, [sp, #0x28]
    ldrb r3, [r4, #3]
    subs r3, #1
    cmp r3, #0x1f
    bhi .L8224df6_08224b48
    tbh.w [pc, r3, lsl #1]
    .byte 0x20, 0x00, 0xd4, 0x00, 0xa9, 0x02, 0xe0, 0x02, 0xd3, 0x05, 0x36, 0x03, 0x79, 0x03, 0x9a, 0x03, 0x05, 0x04, 0x25, 0x04, 0xb0, 0x04, 0xc2, 0x04, 0xc2, 0x04, 0xc7, 0x04, 0x7e, 0x00, 0x7e, 0x00, 0x38, 0x05, 0x3c, 0x05, 0x63, 0x05, 0xf3, 0x05, 0xf8, 0x05, 0xfd, 0x05, 0x02, 0x06, 0x0b, 0x06, 0x91, 0x06, 0x68, 0x06, 0x71, 0x06, 0xc6, 0x01, 0xc5, 0x02, 0x3e, 0x08, 0xcc, 0x04, 0x43, 0x08  @ jump table +0x1b2
    ldr.w r8, [pc, #0x158]
    ldrsb.w r5, [r4, #4]
    ldrsb.w r3, [r8]
    mov.w sb, #0
    cmp r3, #1
    str.w sb, [sp, #0x2c]
    bne .L8224d78_08224b48
    add r0, sp, #0x2c
    bl ext_081d7680
    cmp r0, #0
    bne .L8224e10_08224b48
    ldr.w sb, [pc, #0x138]
    ldr.w r3, [sb]
    cbnz r3, .L8224d70_08224b48
    ldr r0, [sp, #0x2c]
    bl ext_08309830
    str.w r0, [sb]
.L8224d70_08224b48:
    ldr.w r0, [sb]
    bl ext_081d7688
.L8224d78_08224b48:
    movs r0, #0xc0
    bl ext_08309830
    mov sb, r0
    cbz r0, .L8224dd8_08224b48
    strb r5, [r0]
    ldrb r3, [r4, #5]
    strb r3, [r0, #1]
    ldrb r3, [r4, #6]
    strb r3, [r0, #2]
    ldr.w r3, [r4, #7]
    str.w r3, [r0, #3]
    ldr r3, [r4, #0x28]
    str r3, [r0, #0x24]
    movs r2, #0x14
    movs r1, #0
    adds r0, #0x54
    bl ext_082665c0
    movw.w r3, #0x1ff
    ldr r2, [pc, #0xe0]
    strh.w r3, [sb, #0x54]
    movs r3, #0
    strb.w r3, [sb, #0x60]
    ldr r3, [r2, #0x30]
.L8224db4_08224b48:
    cbz r3, .L8224dc0_08224b48
    ldrb r0, [r3, #2]
    ldrb.w r1, [sb, #2]
    cmp r0, r1
    bhi .L8224e9c_08224b48
.L8224dc0_08224b48:
    strd.w r2, r3, [sb, #0x2c]
    str.w sb, [r2, #0x30]
    cbz r3, .L8224dce_08224b48
    str.w sb, [r3, #0x2c]
.L8224dce_08224b48:
    ldr r3, [pc, #0x74]
    add.w r3, r3, r5, lsl #3
    str.w sb, [r3, #4]
.L8224dd8_08224b48:
    ldr r3, [pc, #0x68]
    str.w sb, [sp, #8]
    ldrb.w r3, [r3, r5, lsl #3]
    str r3, [sp, #4]
    ldrsb.w r3, [r8]
    str r3, [sp]
    ldr r1, [pc, #0xa0]
    ldr r0, [pc, #0x30]
    mov r3, r5
    movs r2, #4
    bl ext_08309260
.L8224df6_08224b48:
    ldr r3, [sp, #0x14]
    ldr r0, [sp, #0x28]
    ldr r3, [r3]
    cmp r0, r3
    beq.w .L8224cda_08224b48
    ldr r3, [r6]
    cmp r0, r3
    beq.w .L8224cda_08224b48
    bl ext_08309e90
    b .L8224cda_08224b48
.L8224e10_08224b48:
    ldr r1, [pc, #0x7c]
    ldr r0, [pc, #0xc]
    mov r2, sb
    bl ext_08309260
    b .L8224d78_08224b48
    .word 0x06088f2b  @ pool +0x2d4
    .word 0x08338908  @ pool +0x2d8
    .word 0x142351ec  @ pool +0x2dc
    .word 0x14235224  @ pool +0x2e0
    .word 0x142351f4  @ pool +0x2e4
    .word 0x142351f0  @ pool +0x2e8
    .word 0x082230d9  @ pool +0x2ec
    .word 0x083377b6  @ pool +0x2f0
    .word 0x08222ea5  @ pool +0x2f4
    .word 0x08222ed9  @ pool +0x2f8
    .word 0x14235088  @ pool +0x2fc
    .word 0x1423500c  @ pool +0x300
    .word 0x1423530e  @ pool +0x304
    .word 0x08227399  @ pool +0x308
    .word 0x06088f5e  @ pool +0x30c
    .word 0x08222f0d  @ pool +0x310
    .word 0x08222f9d  @ pool +0x314
    .word 0x142351f8  @ pool +0x318
    .word 0x06088faa  @ pool +0x31c
    .word 0x142351fc  @ pool +0x320
    .word 0x0608901d  @ pool +0x324
    .word 0x06089094  @ pool +0x328
    .word 0x08223141  @ pool +0x32c
    .word 0x14209f7a  @ pool +0x330
    .word 0x0425b358  @ pool +0x334
    .word 0x08237b99  @ pool +0x338
    .word 0x08227585  @ pool +0x33c
    .word 0x14235128  @ pool +0x340
    .word 0x06089115  @ pool +0x344
    .word 0x060890d9  @ pool +0x348
    .word 0x14235210  @ pool +0x34c
    .word 0x14234ff4  @ pool +0x350
.L8224e9c_08224b48:
    mov r2, r3
    ldr r3, [r3, #0x30]
    b .L8224db4_08224b48
    ldrsb.w r8, [r4, #4]
    ldr.w sb, [pc, #0x324]
    ldr.w sl, [pc, #0x324]
    add.w r3, sb, r8, lsl #3
    ldr r5, [r3, #4]
    ldr.w r3, [sl]
    cbz r3, .L8224ee4_08224b48
    ldr r0, [sp, #0x10]
    movs r3, #0x14
    str r3, [sp]
    movs r3, #0
    mov r2, r3
    movs r1, #3
    ldr r0, [r0]
    bl ext_08309850
    ldr r2, [pc, #0x2b4]
    movs r3, #0
    strh r3, [r2]
    ldr.w r2, [sl]
    str.w r3, [sl]
    ldrsb.w r2, [r2]
    movs r1, #1
    strb.w r1, [sb, r2, lsl #3]
.L8224ee4_08224b48:
    str r5, [sp, #8]
    ldrb.w r3, [sb, r8, lsl #3]
    str r3, [sp, #4]
    ldr r3, [pc, #0x298]
    ldr r1, [pc, #0x29c]
    ldrsb.w r3, [r3]
    str r3, [sp]
    ldr r0, [pc, #0x298]
    mov r3, r8
    movs r2, #4
    bl ext_08309260
    cmp r5, #0
    beq.w .L8224df6_08224b48
    ldrb r3, [r4, #5]
    strb r3, [r5, #1]
    ldrb.w r3, [r4, #0x24]
    strb.w r3, [r5, #0x20]
    movs r2, #0x1c
    add.w r1, r4, #0x38
    add.w r0, r5, #0x34
    bl ext_08309de0
    movs r2, #0xc
    adds r1, r4, r2
    add.w r0, r5, #8
    bl ext_08309de0
    movs r2, #0xc
    add.w r1, r4, #0x18
    add.w r0, r5, #0x14
    bl ext_08309de0
    ldr r3, [pc, #0x258]
.L8224f3c_08224b48:
    ldr r3, [r3, #0x30]
    cbz r3, .L8224f6a_08224b48
    ldrb r1, [r3, #2]
    ldrb r2, [r5, #2]
    cmp r1, r2
    bhi .L8224f3c_08224b48
    ldrsb.w r2, [r3]
    cmp r2, r8
    beq .L8224f6a_08224b48
    ldr r2, [r5, #0x30]
    cbz r2, .L8224f58_08224b48
    ldr r1, [r5, #0x2c]
    str r1, [r2, #0x2c]
.L8224f58_08224b48:
    ldrd.w r2, r1, [r5, #0x2c]
    str r1, [r2, #0x30]
    ldr r2, [r3, #0x2c]
    str r5, [r2, #0x30]
    ldr r2, [r3, #0x2c]
    str r2, [r5, #0x2c]
    str r5, [r3, #0x2c]
    str r3, [r5, #0x30]
.L8224f6a_08224b48:
    ldr.w sl, [pc, #0x268]
    ldr r1, [pc, #0x228]
    ldr.w r3, [sl]
    ldr r0, [pc, #0x218]
    movs r2, #1
    bl ext_08309260
    ldr.w r4, [sl]
    cmp r4, #0
    beq .L822502a_08224b48
    ldrb r2, [r5, #2]
    ldrb r3, [r4, #2]
    cmp r2, r3
    bhs .L8224fb0_08224b48
    movs r3, #3
    strb.w r3, [sb, r8, lsl #3]
    ldrb r2, [r4, #2]
    ldrb r3, [r5, #2]
    ldr r1, [pc, #0x204]
    ldr r0, [pc, #0x1f4]
    str r2, [sp]
    movs r2, #2
    bl ext_08309260
    movs r3, #0
    ldr r4, [r5, #0x24]
    mov r2, r3
    movs r1, #2
    mov r0, r8
.L8224fac_08224b48:
    blx r4
    b .L8224df6_08224b48
.L8224fb0_08224b48:
    ldrb r3, [r5, #1]
    ldrsb.w fp, [r4]
    cmp r3, #5
    itt ls
    ldrls r2, [pc, #0x1e4]
    ldrbls.w r8, [r2, r3]
    ldrb r3, [r4, #1]
    it hi
    movhi.w r8, #4
    cmp r3, #3
    beq .L8224fda_08224b48
    cbnz r3, .L8225004_08224b48
    ldrb.w r3, [r4, #0x44]
    cmp r3, #2
    bne .L8224ffa_08224b48
    bl ext_081d7460
.L8224fda_08224b48:
    movs r1, #3
    strb.w r1, [sb, fp, lsl #3]
    and.w r3, r8, #0xfd
    cmp r3, #4
    ldr.w sb, [r4, #0x24]
    ldr r3, [pc, #0x1b8]
    ldrsb.w r0, [r4]
    it ne
    movne r3, #0
    mov r2, r8
    blx sb
    b .L822502a_08224b48
.L8224ffa_08224b48:
    cmp r3, #1
    bne .L8224fda_08224b48
    bl ext_08237460
    b .L8224fda_08224b48
.L8225004_08224b48:
    and.w r2, r3, #0xfb
    cmp r2, #1
    bne .L8225062_08224b48
    ldr r3, [pc, #0x198]
    ldrb r3, [r3]
    cmp r3, #1
    bne .L8225036_08224b48
    bl ext_08223c7c
    mvn.w r3, #0x1b00
    cmp r0, r3
    bne .L822505a_08224b48
    ldr r1, [pc, #0x188]
    movs r2, #0
.L8225024_08224b48:
    ldr r0, [pc, #0x168]
    bl ext_08309260
.L822502a_08224b48:
    str.w r5, [sl]
.L822502e_08224b48:
    mov r0, r5
    bl ext_08223f6c
    b .L8224df6_08224b48
.L8225036_08224b48:
    cmp r3, #2
    bne .L822505a_08224b48
    mov r0, fp
    bl ext_08222dec
    mvn.w r3, #0x1b00
    cmp r0, r3
    bne .L822504e_08224b48
.L8225048_08224b48:
    ldr r1, [pc, #0x164]
    movs r2, #0
    b .L8225024_08224b48
.L822504e_08224b48:
    bl ext_08223c7c
    mvn.w r3, #0x1b00
    cmp r0, r3
    beq .L8225048_08224b48
.L822505a_08224b48:
    movs r0, #3
.L822505c_08224b48:
    bl ext_08227870
    b .L8224fda_08224b48
.L8225062_08224b48:
    cmp r3, #2
    bne .L822507c_08224b48
    bl ext_08223cd4
    mvn.w r3, #0x1b00
    cmp r0, r3
    bne .L8225078_08224b48
    ldr r1, [pc, #0x140]
    movs r2, #0
    b .L8225024_08224b48
.L8225078_08224b48:
    movs r0, #5
    b .L822505c_08224b48
.L822507c_08224b48:
    cmp r3, #4
    bne .L8224fda_08224b48
    bl ext_08222e30
    b .L8224fda_08224b48
    ldrsb.w sl, [r4, #4]
    ldr.w r8, [pc, #0x140]
    ldr r1, [pc, #0x128]
    ldr r0, [pc, #0xfc]
    add.w r3, r8, sl, lsl #3
    movs r2, #4
    ldr r5, [r3, #4]
    str r5, [sp, #8]
    ldrb.w r3, [r8, sl, lsl #3]
    str r3, [sp, #4]
    ldr r3, [pc, #0xe4]
    ldrsb.w r3, [r3]
    str r3, [sp]
    mov r3, sl
    bl ext_08309260
    mov sb, r8
    cmp r5, #0
    beq.w .L8224df6_08224b48
    ldrb r3, [r4, #5]
    strb r3, [r5, #1]
    ldrb.w r3, [r4, #0x24]
    strb.w r3, [r5, #0x20]
    movs r2, #0x1c
    add.w r1, r4, #0x38
    add.w r0, r5, #0x34
    bl ext_08309de0
    movs r2, #0xc
    adds r1, r4, r2
    add.w r0, r5, #8
    bl ext_08309de0
    movs r2, #0xc
    add.w r1, r4, #0x18
    add.w r0, r5, #0x14
    bl ext_08309de0
    ldrb r3, [r5, #1]
    subs r3, #0xc
    cmp r3, #1
    bls .L822502e_08224b48
    mov r1, r5
    add r0, sp, #0x2c
    bl ext_082232cc
    ldrsb.w fp, [sp, #0x2c]
    ldr r4, [sp, #0x30]
    ldr r1, [pc, #0xb8]
    ldr r0, [pc, #0x88]
    str r4, [sp]
    mov r3, fp
    movs r2, #2
    bl ext_08309260
    cmp.w fp, #-1
    bne .L82251d8_08224b48
    ldrb r3, [r5, #1]
    cmp r3, #6
    bne .L8225176_08224b48
    ldr r3, [r5, #0x34]
    cmp.w r3, #0x106
    bne .L8225176_08224b48
    ldr r4, [pc, #0x98]
    ldr r3, [r4, #8]
    cbz r3, .L8225176_08224b48
    ldr r1, [pc, #0x98]
    ldr r0, [pc, #0x60]
    movs r2, #0
    bl ext_08309260
    bl ext_08237460
    movs r0, #0xd
    bl ext_08227870
    ldr r0, [r4, #8]
    movs r3, #0
    ldr.w sb, [r0, #0x24]
    ldrsb.w r0, [r0]
    movs r2, #0xb
    movs r1, #3
    blx sb
    ldr r3, [r4, #8]
    ldr r1, [pc, #0x74]
    ldrsb.w r3, [r3]
    ldr r0, [pc, #0x34]
    str r5, [r4, #8]
    movs r2, #1
    strb.w r2, [r8, r3, lsl #3]
    add.w r8, r8, sl, lsl #3
    add.w r3, r8, #4
    str r3, [sp]
    movs r2, #2
    mov r3, r5
    bl ext_08309260
    b .L822502e_08224b48
.L8225176_08224b48:
    movs r3, #0
    ldr r4, [r5, #0x24]
    movs r2, #2
    mov r1, r3
.L822517e_08224b48:
    ldrsb.w r0, [r5]
    b .L8224fac_08224b48
    .word 0x14235008  @ pool +0x63c
    .word 0x14235210  @ pool +0x640
    .word 0x06089164  @ pool +0x644
    .word 0x08338908  @ pool +0x648
    .word 0x14235128  @ pool +0x64c
    .word 0x060891b3  @ pool +0x650
    .word 0x060891fc  @ pool +0x654
    .word 0x08311464  @ pool +0x658
    .word 0x14235218  @ pool +0x65c
    .word 0x142351e8  @ pool +0x660
    .word 0x0608924c  @ pool +0x664
    .word 0x06089285  @ pool +0x668
    .word 0x060892be  @ pool +0x66c
    .word 0x060892f6  @ pool +0x670
    .word 0x0608934a  @ pool +0x674
    .word 0x14235040  @ pool +0x678
    .word 0x060893a2  @ pool +0x67c
    .word 0x060893f0  @ pool +0x680
    .word 0x14235088  @ pool +0x684
    .word 0x14235050  @ pool +0x688
    .word 0x14235220  @ pool +0x68c
.L82251d8_08224b48:
    cmp.w fp, #1
    bne.w .L8224df6_08224b48
    lsls r2, r4, #0x1f
    bpl .L82251f6_08224b48
    ldr.w r8, [pc, #0x2e4]
    ldr.w r0, [r8]
    cbz r0, .L82251f2_08224b48
    bl ext_08223d5c
.L82251f2_08224b48:
    str.w r5, [r8]
.L82251f6_08224b48:
    lsls r3, r4, #0x1e
    bpl .L822520c_08224b48
    ldr.w r8, [pc, #0x2d0]
    ldr.w r0, [r8, #4]
    cbz r0, .L8225208_08224b48
    bl ext_08223d5c
.L8225208_08224b48:
    str.w r5, [r8, #4]
.L822520c_08224b48:
    lsls r0, r4, #0x1d
    bpl .L8225238_08224b48
    ldr.w r8, [pc, #0x2b8]
    ldr.w r0, [r8, #8]
    cbz r0, .L822521e_08224b48
    bl ext_08223d5c
.L822521e_08224b48:
    add.w sb, sb, sl, lsl #3
    add.w r3, sb, #4
    str.w r5, [r8, #8]
    ldr r1, [pc, #0x298]
    str r3, [sp]
    ldr r0, [pc, #0x298]
    mov r3, r5
    movs r2, #2
    bl ext_08309260
.L8225238_08224b48:
    lsls r1, r4, #0x1c
    bpl.w .L822502e_08224b48
    ldr r4, [pc, #0x28c]
    ldr r0, [r4, #0xc]
    cbz r0, .L8225248_08224b48
    bl ext_08223d5c
.L8225248_08224b48:
    str r5, [r4, #0xc]
    b .L822502e_08224b48
    ldrsb.w r3, [r4, #4]
    ldr r2, [pc, #0x27c]
    ldr r0, [pc, #0x274]
    add.w r1, r2, r3, lsl #3
    ldr r4, [r1, #4]
    str r4, [sp, #8]
    ldrb.w r2, [r2, r3, lsl #3]
    str r2, [sp, #4]
    ldr r2, [pc, #0x270]
    ldr r1, [pc, #0x270]
    ldrsb.w r2, [r2]
    str r2, [sp]
    movs r2, #4
    bl ext_08309260
    ldr r3, [pc, #0x268]
    movs r2, #0
    str r2, [r3]
    mov r0, r4
.L822527a_08224b48:
    bl ext_08223d5c
    bl ext_08222f38
    b .L8224df6_08224b48
    ldrsb.w r8, [r4, #4]
    ldr r4, [pc, #0x244]
    ldr r1, [pc, #0x254]
    ldr r0, [pc, #0x238]
    add.w r3, r4, r8, lsl #3
    movs r2, #4
    ldr r5, [r3, #4]
    str r5, [sp, #8]
    ldrb.w r3, [r4, r8, lsl #3]
    str r3, [sp, #4]
    ldr r3, [pc, #0x234]
    ldrsb.w r3, [r3]
    str r3, [sp]
    mov r3, r8
    bl ext_08309260
    ldrb.w r3, [r4, r8, lsl #3]
    cmp r3, #1
    beq.w .L8224df6_08224b48
    mov r0, r5
    b .L822527a_08224b48
    ldrsb.w r5, [r4, #4]
    ldr.w r8, [pc, #0x210]
    add.w r3, r8, r5, lsl #3
    lsl.w fp, r5, #3
    ldr r4, [r3, #4]
    ldrb.w r3, [r8, r5, lsl #3]
    cmp r3, #4
    mov sb, r8
    bne .L82252f2_08224b48
    ldr r0, [sp, #0x10]
    movs r3, #0x14
    str r3, [sp]
    movs r3, #0
    mov r2, r3
    ldr r0, [r0]
    movs r1, #3
    bl ext_08309850
    ldr r2, [pc, #0x1f8]
    movs r3, #0
    strh r3, [r2]
    ldr r2, [pc, #0x1f8]
    str r3, [r2]
.L82252f2_08224b48:
    str r4, [sp, #8]
    ldrb.w r3, [r8, r5, lsl #3]
    ldr.w sl, [pc, #0x1d8]
    str r3, [sp, #4]
    ldrsb.w r3, [sl]
    str r3, [sp]
    ldr r1, [pc, #0x1e4]
    ldr r0, [pc, #0x1c0]
    mov r3, r5
    movs r2, #4
    bl ext_08309260
    ldrb.w r3, [r8, r5, lsl #3]
    cmp r3, #1
    bls .L8225324_08224b48
    ldr r1, [pc, #0x1d4]
    ldr r0, [pc, #0x1ac]
    mov r3, r5
    movs r2, #1
    bl ext_08309260
.L8225324_08224b48:
    cmp r4, #0
    beq.w .L8224df6_08224b48
    add sb, fp
    movs r3, #0
    str.w r3, [sb, #4]
    ldr r3, [r4, #0x30]
    cbz r3, .L822533a_08224b48
    ldr r2, [r4, #0x2c]
    str r2, [r3, #0x2c]
.L822533a_08224b48:
    ldr r3, [r4, #0x2c]
    cbz r3, .L8225342_08224b48
    ldr r2, [r4, #0x30]
    str r2, [r3, #0x30]
.L8225342_08224b48:
    mov r0, r4
    bl ext_08309e90
    ldrsb.w r3, [sl]
    cmp r3, #1
    bne.w .L8224df6_08224b48
    ldr r4, [pc, #0x1a0]
    ldr r0, [r4]
    cmp r0, #0
    beq.w .L8224df6_08224b48
    bl ext_08309e90
    movs r3, #0
    str r3, [r4]
    b .L8224df6_08224b48
    ldrb r3, [r4, #0xb]
    cmp r3, #1
    beq .L8225394_08224b48
    subs r2, r3, #2
    cmp r2, #3
    bhi .L82253d8_08224b48
    ldrsb.w r3, [r4, #4]
    adds r3, #1
    bne .L82253ca_08224b48
.L822537a_08224b48:
    ldrb r3, [r4, #0xb]
    ldrb r0, [r4, #0x1d]
    cmp r3, #2
    beq .L82253e4_08224b48
    cmp r3, #3
    beq .L82253e8_08224b48
    cmp r3, #4
    ite eq
    moveq r1, #4
    movne r1, #8
.L822538e_08224b48:
    bl ext_081d7508
    b .L8224df6_08224b48
.L8225394_08224b48:
    ldrsb.w r2, [r4, #4]
    ldr r3, [pc, #0x140]
    adds r2, #1
    ldr r3, [r3]
    beq .L82253a6_08224b48
    cbz r3, .L82253a6_08224b48
    ldrb r2, [r4, #0x11]
    strb r2, [r3, #0xd]
.L82253a6_08224b48:
    ldrb r1, [r4, #0x11]
    cbz r3, .L82253b4_08224b48
    ldrb r3, [r3, #1]
    cmp r3, #2
    beq .L82253ba_08224b48
    cmp r3, #9
    beq .L82253ba_08224b48
.L82253b4_08224b48:
    ldrb r3, [r4, #5]
    cmp r3, #0xd
    bne .L82253c2_08224b48
.L82253ba_08224b48:
    movs r0, #0
    bl ext_081d764c
    b .L8224df6_08224b48
.L82253c2_08224b48:
    mov r0, r1
.L82253c4_08224b48:
    bl ext_081d7638
    b .L8224df6_08224b48
.L82253ca_08224b48:
    ldr r3, [pc, #0x110]
    ldr r3, [r3]
    cmp r3, #0
    beq .L822537a_08224b48
    ldrb r2, [r4, #0x1d]
    strb r2, [r3, #0x19]
    b .L822537a_08224b48
.L82253d8_08224b48:
    ldr r1, [pc, #0x11c]
    ldr r0, [pc, #0xec]
    movs r2, #1
    bl ext_08309260
    b .L8224df6_08224b48
.L82253e4_08224b48:
    movs r1, #1
    b .L822538e_08224b48
.L82253e8_08224b48:
    movs r1, #2
    b .L822538e_08224b48
    ldrb r0, [r4, #0xb]
    cmp r0, #2
    bne .L8225410_08224b48
    ldr r2, [r4, #0x18]
    ldr r4, [pc, #0xe4]
    ldr r3, [r4]
    movs r1, #1
    mov r0, r1
    str r2, [r3, #0x14]
    bl ext_081d7508
    ldr r3, [r4]
    ldr r0, [r3, #0x14]
    bl ext_081d7544
    movs r1, #1
    movs r0, #0
    b .L822538e_08224b48
.L8225410_08224b48:
    cmp r0, #1
    bne.w .L8224df6_08224b48
    ldr r2, [r4, #0xc]
    ldr r4, [pc, #0xc0]
    ldr r3, [r4]
    str r2, [r3, #8]
    bl ext_081d7638
    ldr r3, [r4]
    ldr r0, [r3, #0x14]
    bl ext_081d7664
    movs r0, #0
    b .L82253c4_08224b48
    ldrb.w sb, [r4, #4]
    ldr.w r8, [pc, #0x9c]
    ldr r5, [pc, #0xa4]
    ldrb.w r3, [r8, sb, lsl #3]
    cmp r3, #4
    mov.w r2, #0
    bne .L822547e_08224b48
    ldr r1, [pc, #0xb4]
    ldr r0, [pc, #0x80]
    ldr r4, [pc, #0x9c]
    bl ext_08309260
    ldr r0, [sp, #0x10]
    movs r3, #0x14
    str r3, [sp]
    movs r3, #0
    mov r2, r3
    movs r1, #3
    ldr r0, [r0]
    bl ext_08309850
    ldr r3, [pc, #0x80]
    ldr r0, [r4]
    str r0, [r5]
    mov.w sl, #0
    strh.w sl, [r3]
    bl ext_08223f6c
    movs r3, #2
    strb.w r3, [r8, sb, lsl #3]
    str.w sl, [r4]
    b .L8224df6_08224b48
.L822547e_08224b48:
    ldr r1, [pc, #0x80]
    ldr r0, [pc, #0x44]
    bl ext_08309260
    ldr r3, [r5]
    ldrb.w r3, [r3, #0x44]
    cmp r3, #2
    bne .L82254a6_08224b48
    ldrd.w r0, r1, [r4, #0x40]
    bl ext_081d7560
.L8225498_08224b48:
    mov r3, r0
    cbnz r0, .L82254b4_08224b48
    ldr r5, [r5]
    movs r2, #3
    ldr r4, [r5, #0x24]
    movs r1, #6
    b .L822517e_08224b48
.L82254a6_08224b48:
    cmp r3, #1
    bne .L82254b4_08224b48
    ldrd.w r0, r1, [r4, #0x40]
    bl ext_082374cc
    b .L8225498_08224b48
.L82254b4_08224b48:
    ldr r0, [r5]
    ldr r4, [r0, #0x24]
    movs r3, #0
    movs r2, #2
    movs r1, #6
.L82254be_08224b48:
    ldrsb.w r0, [r0]
    b .L8224fac_08224b48
    .word 0x06089442  @ pool +0x97c
    .word 0x08338908  @ pool +0x980
    .word 0x14235040  @ pool +0x984
    .word 0x14235088  @ pool +0x988
    .word 0x14235210  @ pool +0x98c
    .word 0x06089494  @ pool +0x990
    .word 0x14235220  @ pool +0x994
    .word 0x060894e3  @ pool +0x998
    .word 0x14235008  @ pool +0x99c
    .word 0x14235050  @ pool +0x9a0
    .word 0x06089537  @ pool +0x9a4
    .word 0x06089587  @ pool +0x9a8
    .word 0x14234ff4  @ pool +0x9ac
    .word 0x060895e2  @ pool +0x9b0
    .word 0x0608963a  @ pool +0x9b4
    .word 0x0608966e  @ pool +0x9b8
    ldrsb.w r5, [r4, #4]
    ldr r3, [pc, #0x284]
    add.w r3, r3, r5, lsl #3
    ldr.w r8, [r3, #4]
    ldrb r3, [r4, #0xb]
    cmp r3, #2
    bne .L822552e_08224b48
    ldr r0, [r4, #0x2c]
    bl ext_081d756a
.L822551e_08224b48:
    cbnz r0, .L822553a_08224b48
    ldr.w r4, [r8, #0x24]
    mov r3, r0
    movs r2, #3
.L8225528_08224b48:
    mov r1, r3
    mov r0, r5
    b .L8224fac_08224b48
.L822552e_08224b48:
    cmp r3, #1
    bne .L822553a_08224b48
    ldr r0, [r4, #0x2c]
    bl ext_082375a0
    b .L822551e_08224b48
.L822553a_08224b48:
    ldr.w r4, [r8, #0x24]
    movs r3, #0
    movs r2, #2
    b .L8225528_08224b48
    ldr.w r8, [pc, #0x268]
    ldr.w r0, [r8]
    cmp r0, #0
    beq.w .L8224df6_08224b48
    ldrb.w r5, [r4, #0x4e]
    ldr r3, [r0, #0x6c]
    ldr r4, [pc, #0x238]
    mov r1, r5
    blx r3
    sub.w r3, r5, #0x78
    cmp r3, #0xd
    bhi .L82255dc_08224b48
    tbb.w [pc, r3]
    .byte 0x07, 0x39, 0x3e, 0x39, 0x39, 0x39, 0x39, 0x39, 0x39, 0x4f, 0x5b, 0x39, 0x67, 0x70  @ jump table +0xa22
    ldr.w r0, [r8]
    ldr r3, [r0, #0x70]
    blx r3
    ldr.w r0, [r8]
    ldr r3, [pc, #0x210]
    movs r2, #3
    strb r2, [r3]
    ldr r3, [r0, #0x3c]
    blx r3
    ldr r3, [r4]
    ldr r0, [r3, #0x14]
    bl ext_081d7544
    ldr r3, [pc, #0x204]
    ldrb r3, [r3]
    cbnz r3, .L82255b6_08224b48
    strb.w r3, [sp, #0x2c]
    ldr r3, [r4]
    ldr r2, [r3, #0x14]
    strh.w r2, [sp, #0x2e]
    ldrb r3, [r3, #0x18]
    strb.w r3, [sp, #0x30]
    add r1, sp, #0x2c
    movs r0, #2
    bl ext_0822345c
.L82255b6_08224b48:
    ldr r0, [r4]
    movs r3, #0
    ldr.w r8, [r0, #0x24]
    ldrsb.w r0, [r0]
    movs r2, #0x1e
    movs r1, #4
    blx r8
    ldr r1, [pc, #0x1d4]
    ldr r0, [pc, #0x1d8]
    movs r2, #0
    bl ext_08309260
    ldr r1, [pc, #0x1d4]
    ldr r0, [pc, #0x1cc]
    movs r2, #0
    bl ext_08309260
.L82255dc_08224b48:
    ldr r0, [r4]
    movs r3, #0
    ldr r4, [r0, #0x24]
    mov r2, r5
    b .L8225634_08224b48
    ldr r2, [pc, #0x1c4]
    ldr r3, [r2]
    adds r3, #1
    str r3, [r2]
    cmp r3, #0
    beq .L82255dc_08224b48
    ldr r0, [r4]
    movs r3, #0
    ldr.w r8, [r0, #0x24]
    str r3, [r2]
    movs r2, #0x23
.L82255fe_08224b48:
    ldrsb.w r0, [r0]
    movs r1, #4
    blx r8
    b .L82255dc_08224b48
    bl ext_081da7f4
    ldr r4, [r4]
    mov r3, r0
    ldr r5, [r4, #0x24]
    ldrsb.w r0, [r4]
    movs r2, #0x24
    movs r1, #4
    blx r5
    b.w .L8224df6_08224b48
    bl ext_081d9c58
    str r0, [sp, #0x2c]
    bl ext_081d9c68
    str r0, [sp, #0x30]
    ldr r0, [r4]
    ldr r4, [r0, #0x24]
    add r3, sp, #0x2c
    movs r2, #0x66
.L8225634_08224b48:
    movs r1, #4
    b .L82254be_08224b48
    bl ext_081d92e0
    str r0, [sp, #0x2c]
    ldr r0, [r4]
    add r3, sp, #0x2c
    ldr.w r8, [r0, #0x24]
    movs r2, #0x67
    b .L82255fe_08224b48
    bl ext_081d92ec
    str r0, [sp, #0x2c]
    ldr r0, [r4]
    add r3, sp, #0x2c
    ldr r4, [r0, #0x24]
    movs r2, #0x68
    b .L8225634_08224b48
    ldr r3, [pc, #0x154]
    ldr r3, [r3]
    cmp r3, #0
    beq.w .L8224df6_08224b48
    ldrb.w r5, [r4, #0x39]
    cmp r5, #0x78
    bne .L8225670_08224b48
    bl ext_08223cd4
.L8225670_08224b48:
    ldr r3, [pc, #0x120]
    ldr r0, [r3]
    mov r2, r5
    ldr r4, [r0, #0x24]
    movs r3, #0
    movs r1, #9
    b .L82254be_08224b48
    mov r0, r4
    bl ext_08222fa0
    b.w .L8224df6_08224b48
    mov r0, r4
    bl ext_08223428
    b.w .L8224df6_08224b48
    ldr.w r8, [pc, #0x11c]
    ldr.w r0, [r8]
    cmp r0, #0
    beq.w .L8224df6_08224b48
    ldrb.w r5, [r4, #0x48]
    ldr r3, [r0, #0x6c]
    ldr r4, [pc, #0xec]
    mov r1, r5
    blx r3
    cmp r5, #0x83
    beq .L8225760_08224b48
    bhi .L82256c6_08224b48
    cmp r5, #0x78
    beq .L82256dc_08224b48
    cmp r5, #0x82
    beq .L8225740_08224b48
.L82256ba_08224b48:
    ldr r0, [r4]
    movs r3, #0
    ldr r4, [r0, #0x24]
    mov r2, r5
    movs r1, #0x1f
    b .L82254be_08224b48
.L82256c6_08224b48:
    cmp r5, #0x84
    bne .L82256ba_08224b48
    bl ext_081d92e0
    str r0, [sp, #0x2c]
    ldr r0, [r4]
    add r3, sp, #0x2c
    ldr.w r8, [r0, #0x24]
    movs r2, #0x67
    b .L8225756_08224b48
.L82256dc_08224b48:
    ldr.w r0, [r8]
    ldr r3, [r0, #0x70]
    blx r3
    ldr.w r0, [r8]
    ldr r3, [pc, #0xac]
    movs r2, #3
    strb r2, [r3]
    ldr r3, [r0, #0x3c]
    blx r3
    ldr r3, [r4]
    ldr r0, [r3, #0x14]
    bl ext_081d7544
    mov.w sb, #0
    ldr r3, [r4]
    strb.w sb, [sp, #0x2c]
    ldr r2, [r3, #0x14]
    strh.w r2, [sp, #0x2e]
    ldrb r3, [r3, #0x18]
    strb.w r3, [sp, #0x30]
    add r1, sp, #0x2c
    movs r0, #2
    bl ext_0822345c
    ldr r0, [r4]
    mov r3, sb
    ldr.w r8, [r0, #0x24]
    ldrsb.w r0, [r0]
    movs r2, #0x1e
    movs r1, #0x1f
    blx r8
    mov r2, sb
    ldr r1, [pc, #0x84]
    ldr r0, [pc, #0x74]
    bl ext_08309260
    ldr r1, [pc, #0x80]
    ldr r0, [pc, #0x6c]
    mov r2, sb
    bl ext_08309260
    b .L82256ba_08224b48
.L8225740_08224b48:
    bl ext_081d9c58
    str r0, [sp, #0x2c]
    bl ext_081d9c68
    str r0, [sp, #0x30]
    ldr r0, [r4]
    ldr.w r8, [r0, #0x24]
    add r3, sp, #0x2c
    movs r2, #0x66
.L8225756_08224b48:
    ldrsb.w r0, [r0]
    movs r1, #4
    blx r8
    b .L82256ba_08224b48
.L8225760_08224b48:
    ldr r0, [r4]
    movs r3, #0
    ldr r4, [r0, #0x24]
    movs r2, #0x69
    b .L8225634_08224b48
    bl ext_081d9d0c
    b.w .L8224df6_08224b48
    ldr r1, [pc, #0x48]
    ldr r0, [pc, #0x2c]
    movs r2, #0
    bl ext_08309260
    movs r3, #0
    mov.w r2, #0x10001
    mov r1, r3
    movs r0, #0x21
    bl ext_081d9428
    b.w .L8224df6_08224b48
    nop
    .word 0x14235088  @ pool +0xc48
    .word 0x14235220  @ pool +0xc4c
    .word 0x142351e8  @ pool +0xc50
    .word 0x14235000  @ pool +0xc54
    .word 0x060896a4  @ pool +0xc58
    .word 0x08338908  @ pool +0xc5c
    .word 0x060896cf  @ pool +0xc60
    .word 0x14234ff8  @ pool +0xc64
    .word 0x1423503c  @ pool +0xc68
    .word 0x06089701  @ pool +0xc6c
    .word 0x0608972c  @ pool +0xc70
    .word 0x0608975e  @ pool +0xc74
    ldrb r3, [r4, #5]
    ldr r1, [pc, #0x2d8]
    ldr r0, [pc, #0x2d8]
    ldr r5, [pc, #0x2dc]
    movs r2, #1
    bl ext_08309260
    ldrb r3, [r4, #5]
    subs r3, #1
    cmp r3, #9
    bhi .L8225856_08224b48
    tbb.w [pc, r3]
    .byte 0x05, 0x68, 0x3e, 0x3e, 0x05, 0x3e, 0x3e, 0x3e, 0x3e, 0x05  @ jump table +0xc92
    movw.w r3, #0x4044
    movs r2, #0x14
    movs r1, #0
    add r0, sp, #0x2c
    strh.w r3, [sp, #0x24]
    bl ext_082665c0
    bl ext_082357c0
    add r1, sp, #0x24
    movs r0, #2
    bl ext_082355bc
    mov r3, r0
    cbz r0, .L8225810_08224b48
    ldr r1, [pc, #0x2a0]
    ldr r0, [pc, #0x294]
    movs r2, #1
    bl ext_08309260
.L8225810_08224b48:
    ldr.w sb, [pc, #0x2d8]
    ldrh.w r3, [sb]
    strh.w r3, [sp, #0x2c]
    mov.w r8, #0
    ldr r3, [r5]
    strb.w r8, [sp, #0x3a]
    strb.w r8, [sp, #0x38]
    ldrb r0, [r3, #1]
    bl ext_08229a94
    add r1, sp, #0x2c
    bl ext_08229a98
    movs r3, #1
    strb.w r3, [sp, #0x3a]
    ldrh.w r3, [sb, #2]
    strh.w r3, [sp, #0x2c]
    ldr r3, [r5]
    strb.w r8, [sp, #0x38]
    ldrb r0, [r3, #1]
    bl ext_08229a94
    add r1, sp, #0x2c
    bl ext_08229a98
.L8225856_08224b48:
    ldrb r3, [r4, #5]
    cmp r3, #0xe
    beq .L8225868_08224b48
    movs r3, #0
    mov r2, r3
    mov r1, r3
    movs r0, #2
    bl ext_081d9428
.L8225868_08224b48:
    movs r3, #0
    mov r1, r3
    ldr r2, [pc, #0x23c]
    movs r0, #0x21
    bl ext_081d9428
    ldr r3, [r5]
    cmp r3, #0
    beq.w .L8224df6_08224b48
    movs r2, #1
    mov.w r8, #0
    strb r2, [r4, #0xb]
    strb.w r8, [r4, #0x11]
    ldrb r3, [r3, #0xc]
    strb r3, [r4, #0x10]
    mov r0, r4
    bl ext_08224794
    movs r3, #2
    strb r3, [r4, #0xb]
    ldr r3, [r5]
    strb.w r8, [r4, #0x1d]
    ldrb r3, [r3, #0x18]
    strb r3, [r4, #0x1c]
    mov r0, r4
    bl ext_08224794
    b.w .L8224df6_08224b48
    ldr r3, [r5]
    ldrb.w r3, [r3, #0x34]
    cmp r3, #1
    ite eq
    moveq r3, #0x4b
    movne r3, #0x4a
    strb.w r3, [sp, #0x2c]
    movs r3, #0x40
    strb.w r3, [sp, #0x2d]
    bl ext_082357c0
    add r1, sp, #0x2c
    movs r0, #3
    bl ext_082355bc
    mov r3, r0
    cmp r0, #0
    beq .L8225856_08224b48
    ldr r1, [pc, #0x1d8]
    ldr r0, [pc, #0x1c8]
    movs r2, #1
    bl ext_08309e10
    b .L8225856_08224b48
    mov r0, r4
    bl ext_08228fa4
    b.w .L8224df6_08224b48
    mov r0, r4
    bl ext_082295cc
    b.w .L8224df6_08224b48
    mov r0, r4
    bl ext_08229544
    b.w .L8224df6_08224b48
    ldr r1, [pc, #0x1b4]
    ldr r0, [pc, #0x19c]
    movs r2, #0
    bl ext_08309260
    bl ext_08223398
    b.w .L8224df6_08224b48
    ldr r5, [pc, #0x1a4]
    ldr r1, [pc, #0x1a8]
    ldr r0, [pc, #0x188]
    movs r2, #0
    bl ext_08309260
    ldr r3, [r5]
    lsls r2, r3, #0x1f
    bmi .L8225972_08224b48
    bl ext_08223b58
.L8225926_08224b48:
    bl ext_08228c1c
    cmp r0, #0
    bne .L82259a6_08224b48
.L822592e_08224b48:
    ldr r3, [r5]
    lsls r3, r3, #0x1b
    bpl.w .L8224df6_08224b48
    ldr r5, [pc, #0x188]
    cmp r4, #0
    bne .L82259b2_08224b48
    movs r0, #0xc4
    bl ext_08309830
    mov r4, r0
    cbnz r0, .L8225954_08224b48
    ldr r1, [pc, #0x17c]
    movw.w r2, #0x1ce6
    add.w r0, r1, #0x49
    bl ext_08267e20
.L8225954_08224b48:
    ldrb r3, [r5]
    strb.w r3, [r4, #0x58]
    mov r0, r4
    bl ext_08228fa4
    movs r1, #0
    movs r0, #0x10
    bl ext_0822628c
    mov r0, r4
    bl ext_08309e90
    b.w .L8224df6_08224b48
.L8225972_08224b48:
    ldr.w r8, [pc, #0x130]
    ldr.w r3, [r8]
    cbz r3, .L8225996_08224b48
    ldrb r3, [r3, #1]
    cmp r3, #2
    bne .L8225996_08224b48
    bl ext_08223b58
    ldr.w r3, [r8]
    ldr r1, [pc, #0x13c]
    ldrb r3, [r3, #1]
    ldr r0, [pc, #0x110]
    movs r2, #1
    bl ext_08309260
.L8225996_08224b48:
    bl ext_08223b58
    ldr r1, [pc, #0x130]
    ldr r0, [pc, #0x100]
    movs r2, #0
    bl ext_08309260
    b .L8225926_08224b48
.L82259a6_08224b48:
    bl ext_08228c1c
    cmp r0, #1
    bne.w .L8224df6_08224b48
    b .L822592e_08224b48
.L82259b2_08224b48:
    ldrb r3, [r5]
    strb.w r3, [r4, #0x58]
    mov r0, r4
    bl ext_08228fa4
    movs r1, #0
    movs r0, #0x10
    bl ext_0822628c
    b.w .L8224df6_08224b48
    ldr r1, [pc, #0x104]
    ldr r0, [pc, #0xd0]
    movs r2, #0
    bl ext_08309260
    bl ext_0822316c
    b.w .L8224df6_08224b48
    ldr r3, [pc, #0xf4]
    ldrb.w r2, [r3, #0x63]
    cmp r2, #2
    beq .L82259f4_08224b48
    cmp r2, #4
    bne .L8225a0e_08224b48
    ldrb.w r2, [r3, #0x70]
    subs r2, #0x10
    cmp r2, #0x50
    bhi .L8225a0e_08224b48
.L82259f4_08224b48:
    ldrb.w r3, [r3, #0x64]
    cmp r3, #3
    bne .L8225a0e_08224b48
    ldr r1, [pc, #0xd8]
    ldr r0, [pc, #0xa0]
    movs r2, #0
    bl ext_08309260
    bl ext_082239a0
    b.w .L8224df6_08224b48
.L8225a0e_08224b48:
    ldr r1, [pc, #0xcc]
    movs r2, #0
.L8225a12_08224b48:
    ldr r0, [pc, #0x8c]
    bl ext_08309260
    b.w .L8224df6_08224b48
    ldrsb.w r3, [r4, #4]
    adds r3, #1
    beq .L8225a46_08224b48
    ldr r3, [pc, #0x7c]
    ldr r2, [r3]
    cbnz r2, .L8225a2e_08224b48
    ldr r1, [pc, #0xb4]
    b .L8225a12_08224b48
.L8225a2e_08224b48:
    ldrb r3, [r4, #5]
    ldrb r2, [r2, #1]
    cmp r3, r2
    beq .L8225a46_08224b48
    str r2, [sp]
    ldr r1, [pc, #0xa8]
    ldr r0, [pc, #0x64]
    movs r2, #2
    bl ext_08309260
    b.w .L8224df6_08224b48
.L8225a46_08224b48:
    ldr r3, [r4, #0x54]
    ldr r1, [pc, #0x9c]
    ldr r0, [pc, #0x54]
    ldr.w fp, [pc, #0xa0]
    ldr r5, [pc, #0x4c]
    movs r2, #1
    bl ext_08309260
    ldr.w sb, [r4, #0x54]
    mov.w sl, #0
.L8225a60_08224b48:
    uxtb.w r3, sl
    mov.w r8, #1
    lsl.w r3, r8, r3
    and.w r3, r3, sb
    bic.w sb, sb, r3
    cmp r3, #0
    beq .L8225afa_08224b48
    cmp r3, #0x80
    beq.w .L8225c98_08224b48
    bhi .L8225b08_08224b48
    cmp r3, #8
    bhi .L8225af4_08224b48
    cmp r3, #0
    beq .L8225afa_08224b48
    subs r3, #1
    cmp r3, #7
    bhi .L8225afa_08224b48
    tbb.w [pc, r3]
    .byte 0x97, 0x70, 0x34, 0x9a, 0x34, 0x34, 0x34, 0xa2  @ jump table +0xf4a
    nop
    .word 0x06089798  @ pool +0xf54
    .word 0x08338908  @ pool +0xf58
    .word 0x14235220  @ pool +0xf5c
    .word 0x060897ec  @ pool +0xf60
    .word 0xffff0000  @ pool +0xf64
    .word 0x0608984e  @ pool +0xf68
    .word 0x060898b1  @ pool +0xf6c
    .word 0x14234ffc  @ pool +0xf70
    .word 0x060898ec  @ pool +0xf74
    .word 0x142352e0  @ pool +0xf78
    .word 0x060899d6  @ pool +0xf7c
    .word 0x06089926  @ pool +0xf80
    .word 0x0608997c  @ pool +0xf84
    .word 0x06089a5d  @ pool +0xf88
    .word 0x1420a09c  @ pool +0xf8c
    .word 0x06089a98  @ pool +0xf90
    .word 0x06089ad2  @ pool +0xf94
    .word 0x06089b34  @ pool +0xf98
    .word 0x06089b87  @ pool +0xf9c
    .word 0x06089be2  @ pool +0xfa0
    .word 0x142352f8  @ pool +0xfa4
    .word 0x06089ddc  @ pool +0xfa8
.L8225af4_08224b48:
    cmp r3, #0x10
    beq.w .L8225c5c_08224b48
.L8225afa_08224b48:
    add.w sl, sl, #1
    cmp.w sb, #0
    bne .L8225a60_08224b48
    b.w .L8224df6_08224b48
.L8225b08_08224b48:
    cmp.w r3, #0x8000
    beq.w .L8225d6a_08224b48
    bhi .L8225b50_08224b48
    cmp.w r3, #0x400
    beq.w .L8225d52_08224b48
    cmp.w r3, #0x2000
    bne .L8225afa_08224b48
    ldr r3, [r4, #0x58]
    cmp r3, #2
    beq.w .L8225d10_08224b48
    cmp r3, #3
    beq.w .L8225d32_08224b48
    cmp r3, #1
    bne.w .L8225d4c_08224b48
    ldr r3, [r4, #0x60]
    str r3, [sp]
    ldr r3, [r4, #0x5c]
    ldr r1, [pc, #0x298]
    movs r2, #2
    mov r0, r5
    bl ext_08309260
    ldr r2, [r4, #0x60]
    ldrh.w r1, [r4, #0x5c]
    movs r3, #1
    movs r0, #0x56
    b .L8225bd0_08224b48
.L8225b50_08224b48:
    cmp.w r3, #0x2000000
    bne .L8225afa_08224b48
    ldrh.w r3, [r4, #0x58]
    ldr r1, [pc, #0x27c]
    mov r2, r8
    mov r0, r5
    bl ext_08309260
    movs r3, #0
    ldrh.w r2, [r4, #0x58]
    mov r1, r3
    movw.w r0, #0x40a
    b .L8225bd0_08224b48
    add.w r1, r4, #0x58
    movs r0, #0
    bl ext_08229a98
    cmp r0, #0
    bne .L8225afa_08224b48
    ldrb.w r2, [r4, #0x59]
    ldrb.w r3, [r4, #0x66]
    cmp r2, #0xff
    beq .L8225b9a_08224b48
    cbnz r3, .L8225bac_08224b48
    ldrb.w r0, [r4, #0x58]
    ldr r1, [pc, #0x248]
    strb r0, [r1]
    cbz r0, .L8225b9a_08224b48
    strb r2, [r1, #1]
.L8225b9a_08224b48:
    ldrb.w r2, [r4, #0x65]
    str r2, [sp]
    ldr r1, [pc, #0x23c]
    movs r2, #2
    mov r0, r5
    bl ext_08309260
    b .L8225afa_08224b48
.L8225bac_08224b48:
    cmp r3, #1
    bne .L8225b9a_08224b48
    ldrb.w r0, [r4, #0x58]
    ldr r1, [pc, #0x224]
    strb r0, [r1, #2]
    cmp r0, #0
    beq .L8225b9a_08224b48
    strb r2, [r1, #3]
    b .L8225b9a_08224b48
    bl ext_0822a6c0
    b .L8225afa_08224b48
    movs r3, #0
    ldr r2, [r4, #0x58]
    mov r1, r3
    movw.w r0, #0x409
.L8225bd0_08224b48:
    bl ext_081d9428
    b .L8225afa_08224b48
    ldr r1, [pc, #0x20c]
    ldrh.w r3, [r4, #0x58]
    movs r2, #1
    mov r0, r5
    bl ext_08309260
    ldrh.w r1, [r4, #0x58]
    cmp r1, #1
    bne .L8225c04_08224b48
    movs r0, #0xe
    bl ext_08227870
    ldrh.w r1, [r4, #0x58]
    add.w r2, r4, #0x5c
.L8225bfa_08224b48:
    movs r0, #3
    bl ext_082fdc7c
    mov r8, r0
    b .L8225c1a_08224b48
.L8225c04_08224b48:
    cmp r1, #2
    bne .L8225c3c_08224b48
    add.w r2, r4, #0x5c
    movs r0, #3
    bl ext_082fdc7c
    mov r8, r0
    movs r0, #0xf
    bl ext_08227870
.L8225c1a_08224b48:
    ldrb.w r3, [r4, #0x65]
    str r3, [sp, #0xc]
    ldr r3, [r4, #0x68]
    str r3, [sp, #8]
    ldr r3, [r4, #0x60]
    str r3, [sp, #4]
    ldrb.w r3, [r4, #0x64]
    str r3, [sp]
    ldr r1, [pc, #0x1b8]
    mov r3, r8
    movs r2, #5
    mov r0, r5
    bl ext_08309260
    b .L8225afa_08224b48
.L8225c3c_08224b48:
    cmp r1, #4
    bne .L8225c46_08224b48
.L8225c40_08224b48:
    add.w r2, r4, #0x5c
    b .L8225bfa_08224b48
.L8225c46_08224b48:
    cmp r1, #8
    beq .L8225c40_08224b48
    cmp.w r1, #0x100
    beq .L8225c40_08224b48
    cmp.w r1, #0x200
    beq .L8225c40_08224b48
    mov.w r8, #0
    b .L8225c1a_08224b48
.L8225c5c_08224b48:
    ldrb.w r3, [r4, #0x58]
    cbnz r3, .L8225c7c_08224b48
    movs r0, #6
    bl ext_08227870
    ldr r3, [r4, #0x68]
    ldrb.w r0, [r4, #0x59]
    str r3, [sp]
    ldrd.w r2, r3, [r4, #0x60]
    ldr r1, [r4, #0x5c]
    bl ext_08235b1c
    b .L8225afa_08224b48
.L8225c7c_08224b48:
    cmp r3, #1
    bne .L8225c8c_08224b48
    bl ext_08235be4
    movs r0, #7
    bl ext_08227870
    b .L8225afa_08224b48
.L8225c8c_08224b48:
    ldr r1, [pc, #0x15c]
    movs r2, #0
.L8225c90_08224b48:
    mov r0, r5
    bl ext_08309260
    b .L8225afa_08224b48
.L8225c98_08224b48:
    ldrb.w r2, [r4, #0x58]
    cbnz r2, .L8225cf8_08224b48
    ldrb r3, [r7]
    strb.w r2, [sp, #0x2c]
    cbz r3, .L8225ce8_08224b48
    ldrb r0, [r7, #4]
    str r2, [sp, #0x1c]
    add r1, sp, #0x2c
    bl ext_081ce868
    ldr r2, [sp, #0x1c]
    cbnz r0, .L8225cd6_08224b48
    ldrb.w r3, [sp, #0x2c]
    cmp r3, #1
    ite eq
    ldrbeq r3, [r7, #2]
    ldrbne r3, [r7, #3]
.L8225cc0_08224b48:
    and.w r3, r3, #0xf
    cmp r3, #2
    beq .L8225cec_08224b48
    cmp r3, #3
    beq .L8225cf2_08224b48
    cmp r3, #1
    bne .L8225cde_08224b48
    movs r3, #0
    movs r2, #2
    b .L8225ce2_08224b48
.L8225cd6_08224b48:
    mov r1, fp
    mov r0, r5
    bl ext_08309260
.L8225cde_08224b48:
    movs r3, #0
    mov r2, r3
.L8225ce2_08224b48:
    mov r1, r3
    movs r0, #0x4b
    b .L8225bd0_08224b48
.L8225ce8_08224b48:
    ldrb r3, [r7, #1]
    b .L8225cc0_08224b48
.L8225cec_08224b48:
    movs r3, #0
    movs r2, #3
    b .L8225ce2_08224b48
.L8225cf2_08224b48:
    movs r3, #0
    movs r2, #8
    b .L8225ce2_08224b48
.L8225cf8_08224b48:
    cmp r2, #1
    bne .L8225d00_08224b48
.L8225cfc_08224b48:
    movs r3, #0
    b .L8225ce2_08224b48
.L8225d00_08224b48:
    cmp r2, #2
    beq .L8225cfc_08224b48
    cmp r2, #3
    beq .L8225cfc_08224b48
    cmp r2, #8
    bne.w .L8225afa_08224b48
    b .L8225cfc_08224b48
.L8225d10_08224b48:
    ldr r3, [r4, #0x60]
    ldr r1, [pc, #0xdc]
    mov r2, r8
    mov r0, r5
    bl ext_08309260
    mov r3, r8
    ldr r2, [r4, #0x60]
    ldrh.w r1, [r4, #0x5c]
    movs r0, #0x55
    bl ext_081d9428
    ldr r3, [pc, #0xc8]
    strb.w r8, [r3]
    b .L8225afa_08224b48
.L8225d32_08224b48:
    ldr r3, [r4, #0x60]
    str r3, [sp]
    mov r0, r5
    ldr r3, [r4, #0x5c]
    ldr r1, [pc, #0xbc]
    movs r2, #2
    bl ext_08309260
    ldrh.w r0, [r4, #0x5c]
    bl ext_08237728
    b .L8225afa_08224b48
.L8225d4c_08224b48:
    ldr r1, [pc, #0xac]
    movs r2, #0
    b .L8225c90_08224b48
.L8225d52_08224b48:
    bl ext_081d9aec
    movs r2, #0x10
    movs r1, #0
    mov r8, r0
    bl ext_082665c0
    movs r3, #0
    mov r2, r8
    mov r1, r3
    movs r0, #0x4e
    b .L8225bd0_08224b48
.L8225d6a_08224b48:
    ldr r2, [r4, #0x5c]
    ldrh.w r1, [r4, #0x58]
    movs r3, #0
    movs r0, #0x51
    b .L8225bd0_08224b48
    movs r0, #0
    bl ext_08227870
    b.w .L8224df6_08224b48
    ldrb r5, [r4, #5]
    cmp r5, #0xc
    bne.w .L8224df6_08224b48
    ldrb.w r2, [r4, #0x38]
    ldrb.w r3, [r4, #0x39]
    ldr r1, [pc, #0x6c]
    ldr r0, [pc, #0x70]
    add.w r3, r3, r2, lsl #8
    uxth r3, r3
    movs r2, #1
    strh.w r3, [sp, #0x2c]
    bl ext_08309260
    ldr r1, [r4, #0x3c]
    ldrh.w r0, [sp, #0x2c]
    add.w r2, r4, #0x40
    bl ext_08238800
    ldr.w r8, [r4, #0x28]
    ldrsb.w r0, [r4, #4]
    add r3, sp, #0x2c
    movs r2, #3
    mov r1, r5
    blx r8
    b.w .L8224df6_08224b48
.L8225dc6_08224b48:
    ldr r1, [pc, #0x40]
    ldr r0, [pc, #0x38]
    bl ext_08309260
    add sp, #0x44
    pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
    .word 0x06089e28  @ pool +0x128c
    .word 0x06089c93  @ pool +0x1290
    .word 0x142352f8  @ pool +0x1294
    .word 0x06089c33  @ pool +0x1298
    .word 0x06089ce9  @ pool +0x129c
    .word 0x06089d32  @ pool +0x12a0
    .word 0x06089db0  @ pool +0x12a4
    .word 0x06089e76  @ pool +0x12a8
    .word 0x14235725  @ pool +0x12ac
    .word 0x06089ec9  @ pool +0x12b0
    .word 0x06089f1d  @ pool +0x12b4
    .word 0x06089f5b  @ pool +0x12b8
    .word 0x08338908  @ pool +0x12bc
    .word 0x06089fbf  @ pool +0x12c0
    .size fn_08224b48, .-fn_08224b48

/*
 * fn_08227df0 — flash 0x08227DF0 (app+0x5DDF0), 1152 bytes (code + literal pool; census extent 970 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x081E63E0, 0x081E6474, 0x082279A8, 0x08227ADC, 0x08267E20, 0x08309260, 0x08309830, 0x08309E90. No pool strings.
 * Registers: saves {r4, r5, r6, r7, r8, sb, sl, fp, lr}; returns via {r4, r5, r6, r7, r8, sb, sl, fp, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y largest tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.app_fn_08227df0, "ax", %progbits
    .global fn_08227df0
    .type fn_08227df0, %function
fn_08227df0:
    .global app_fn_08227df0
    .type app_fn_08227df0, %function
app_fn_08227df0:
    push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
    mov r6, r0
    sub sp, #0x24
    mov r8, r1
    mov sb, r2
    cmp r2, #8
    bhi.w .L82281a4_08227df0
    tbh.w [pc, r2, lsl #1]
    .byte 0x09, 0x00, 0x71, 0x00, 0xc8, 0x00, 0x96, 0x00, 0x8e, 0x00, 0xd0, 0x00, 0xcf, 0x01, 0xd8, 0x00, 0x3c, 0x01  @ jump table +0x16
    movs r3, #0
    add r1, sp, #0x1c
    movw.w r0, #0xe081
    str r3, [sp, #0x1c]
    bl ext_081e6474
    ands.w r3, r0, #0xff
    ldr r0, [sp, #0x1c]
    bne .L8227e30_08227df0
    cbnz r0, .L8227e48_08227df0
.L8227e30_08227df0:
    ldr r1, [pc, #0x2ac]
    str r0, [sp]
    movs r2, #2
.L8227e36_08227df0:
    ldr r0, [pc, #0x2ac]
    bl ext_08309260
.L8227e3c_08227df0:
    movs r4, #0
.L8227e3e_08227df0:
    movw.w r5, #0xe010
    movw.w r3, #0xe020
    b .L8227ef6_08227df0
.L8227e48_08227df0:
    bl ext_08309830
    add r2, sp, #0x1c
    mov r1, r0
    mov r5, r0
    movw.w r0, #0xe081
    bl ext_081e63e0
    ands.w r3, r0, #0xff
    bne .L8227e62_08227df0
    cbnz r5, .L8227e7c_08227df0
.L8227e62_08227df0:
    ldr r1, [pc, #0x284]
    str r5, [sp]
    movs r2, #2
.L8227e68_08227df0:
    ldr r0, [pc, #0x278]
    bl ext_08309260
    cmp r5, #0
    beq.w .L8227f92_08227df0
    mov r0, r5
    bl ext_08309e90
    b .L8227e3c_08227df0
.L8227e7c_08227df0:
    ldrb.w sl, [r5]
    ldr r7, [pc, #0x268]
    ldrb.w fp, [r5, #1]
    add.w r4, sl, #-1
    sub.w r2, sl, #2
    uxtb r4, r4
    cmp r2, #0x63
    strb r4, [r7]
    bls .L8227ea4_08227df0
    ldr r1, [pc, #0x258]
    movw.w r2, #0x20f
    add.w r0, r1, #0x4f
    bl ext_08267e20
.L8227ea4_08227df0:
    ldr r3, [pc, #0x24c]
    strb.w fp, [r3]
    ldrb r3, [r7]
    cmp r3, fp
    bhs .L8227ebe_08227df0
    ldr r1, [pc, #0x244]
    movw.w r2, #0x213
    add.w r0, r1, #0x4f
    bl ext_08267e20
.L8227ebe_08227df0:
    cmp r6, sl
    blo .L8227ee4_08227df0
    ldr r1, [pc, #0x238]
    ldr r0, [pc, #0x21c]
    str.w sl, [sp]
    mov r3, r6
    movs r2, #2
    bl ext_08309260
.L8227ed2_08227df0:
    add.w r3, sl, #2
    add.w r3, r5, r3, lsl #1
    ldrb r4, [r3, r4]
.L8227edc_08227df0:
    mov r0, r5
    bl ext_08309e90
    b .L8227e3e_08227df0
.L8227ee4_08227df0:
    mov r4, r6
    b .L8227ed2_08227df0
    bl ext_082279a8
    movw.w r5, #0xe012
    mov r4, r0
    movw.w r3, #0xe022
.L8227ef6_08227df0:
    cmp.w r8, #1
    it ne
    movne r5, r3
    add r1, sp, #0x1c
    mov r0, r5
    bl ext_081e6474
    ands.w r3, r0, #0xff
    ldr r0, [sp, #0x1c]
    bne .L8227f14_08227df0
    cmp r0, #0
    bne.w .L82281ba_08227df0
.L8227f14_08227df0:
    str r0, [sp]
    ldr r1, [pc, #0x1e8]
    ldr r0, [pc, #0x1c8]
    movs r2, #2
    bl ext_08309260
    b .L82281b0_08227df0
    bl ext_082279a8
    movw.w r5, #0xe017
    mov r4, r0
    movw.w r3, #0xe027
    b .L8227ef6_08227df0
    movs r3, #0
    add r1, sp, #0x1c
    movw.w r0, #0xe082
    str r3, [sp, #0x1c]
    bl ext_081e6474
    ands.w r3, r0, #0xff
    ldr r0, [sp, #0x1c]
    bne .L8227f4a_08227df0
    cbnz r0, .L8227f52_08227df0
.L8227f4a_08227df0:
    ldr r1, [pc, #0x1b8]
    str r0, [sp]
    movs r2, #2
    b .L8227e36_08227df0
.L8227f52_08227df0:
    bl ext_08309830
    add r2, sp, #0x1c
    mov r1, r0
    mov r5, r0
    movw.w r0, #0xe082
    bl ext_081e63e0
    ands.w r3, r0, #0xff
    bne .L8227f6c_08227df0
    cbnz r5, .L8227f74_08227df0
.L8227f6c_08227df0:
    ldr r1, [pc, #0x198]
    str r5, [sp]
    movs r2, #2
    b .L8227e68_08227df0
.L8227f74_08227df0:
    ldrb r4, [r5]
    cmp r6, r4
    blo .L8227f8e_08227df0
    ldr r1, [pc, #0x190]
    ldr r0, [pc, #0x164]
    mov r2, r3
    bl ext_08309260
    subs r4, #1
    uxtb r4, r4
.L8227f88_08227df0:
    add r4, r5
    ldrb r4, [r4, #4]
    b .L8227edc_08227df0
.L8227f8e_08227df0:
    mov r4, r6
    b .L8227f88_08227df0
.L8227f92_08227df0:
    mov r4, r5
    b .L8227e3e_08227df0
    bl ext_08227adc
    movw.w r5, #0xe015
    mov r4, r0
    movw.w r3, #0xe025
    b .L8227ef6_08227df0
    bl ext_08227adc
    movw.w r5, #0xe014
    mov r4, r0
    movw.w r3, #0xe024
    b .L8227ef6_08227df0
    movs r3, #0
    add r1, sp, #0x1c
    movw.w r0, #0xe085
    str r3, [sp, #0x1c]
    bl ext_081e6474
    ands.w r3, r0, #0xff
    ldr r0, [sp, #0x1c]
    bne .L8227fce_08227df0
    cbnz r0, .L8227fe6_08227df0
.L8227fce_08227df0:
    str r0, [sp]
    ldr r1, [pc, #0x13c]
    ldr r0, [pc, #0x110]
    movs r2, #2
    bl ext_08309260
.L8227fda_08227df0:
    movs r4, #0
.L8227fdc_08227df0:
    movw.w r5, #0xe011
    movw.w r3, #0xe021
    b .L8227ef6_08227df0
.L8227fe6_08227df0:
    bl ext_08309830
    add r2, sp, #0x1c
    mov r1, r0
    mov r5, r0
    movw.w r0, #0xe085
    bl ext_081e63e0
    ands.w r3, r0, #0xff
    bne .L8228000_08227df0
    cbnz r5, .L8228016_08227df0
.L8228000_08227df0:
    ldr r1, [pc, #0x110]
    ldr r0, [pc, #0xe0]
    str r5, [sp]
    movs r2, #2
    bl ext_08309260
    cbz r5, .L822807a_08227df0
    mov r0, r5
    bl ext_08309e90
    b .L8227fda_08227df0
.L8228016_08227df0:
    ldrb.w sl, [r5]
    ldr r4, [pc, #0xfc]
    ldrb.w fp, [r5, #1]
    add.w r3, sl, #-1
    sub.w r2, sl, #2
    uxtb r7, r3
    cmp r2, #0x63
    strb r7, [r4]
    bls .L822803e_08227df0
    ldr r1, [pc, #0xe8]
    movw.w r2, #0x36b
    add.w r0, r1, #0x4f
    bl ext_08267e20
.L822803e_08227df0:
    ldr r3, [pc, #0xe0]
    strb.w fp, [r3]
    ldrb r3, [r4]
    cmp r3, fp
    bhs .L8228058_08227df0
    ldr r1, [pc, #0xd8]
    movw.w r2, #0x36f
    add.w r0, r1, #0x4f
    bl ext_08267e20
.L8228058_08227df0:
    cmp r6, sl
    blo .L8228076_08227df0
    ldr r1, [pc, #0xc8]
    ldr r0, [pc, #0x84]
    movs r2, #0
    bl ext_08309260
.L8228066_08227df0:
    add.w r3, r5, sl
    add r3, r7
    mov r0, r5
    ldrb r4, [r3, #4]
    bl ext_08309e90
    b .L8227fdc_08227df0
.L8228076_08227df0:
    mov r7, r6
    b .L8228066_08227df0
.L822807a_08227df0:
    mov r4, r5
    b .L8227fdc_08227df0
    movs r3, #0
    add r1, sp, #0x1c
    movw.w r0, #0xe086
    str r3, [sp, #0x1c]
    bl ext_081e6474
    ands.w r3, r0, #0xff
    ldr r0, [sp, #0x1c]
    bne .L8228096_08227df0
    cbnz r0, .L82280ae_08227df0
.L8228096_08227df0:
    str r0, [sp]
    ldr r1, [pc, #0x90]
    ldr r0, [pc, #0x48]
    movs r2, #2
    bl ext_08309260
.L82280a2_08227df0:
    movs r4, #0
.L82280a4_08227df0:
    movw.w r5, #0xe018
    movw.w r3, #0xe028
    b .L8227ef6_08227df0
.L82280ae_08227df0:
    bl ext_08309830
    add r2, sp, #0x1c
    mov r1, r0
    mov r5, r0
    movw.w r0, #0xe086
    bl ext_081e63e0
    ands.w r3, r0, #0xff
    bne .L82280c8_08227df0
    cbnz r5, .L8228134_08227df0
.L82280c8_08227df0:
    ldr r1, [pc, #0x64]
    ldr r0, [pc, #0x18]
    str r5, [sp]
    movs r2, #2
    bl ext_08309260
    cmp r5, #0
    beq .L82281a0_08227df0
    mov r0, r5
    bl ext_08309e90
    b .L82280a2_08227df0
    .word 0x0608cdc9  @ pool +0x2f0
    .word 0x08338908  @ pool +0x2f4
    .word 0x0608ce28  @ pool +0x2f8
    .word 0x142352b5  @ pool +0x2fc
    .word 0x0608ce94  @ pool +0x300
    .word 0x142352b4  @ pool +0x304
    .word 0x0608cf3d  @ pool +0x308
    .word 0x0608cfe4  @ pool +0x30c
    .word 0x0608d6d3  @ pool +0x310
    .word 0x0608d04a  @ pool +0x314
    .word 0x0608d0a8  @ pool +0x318
    .word 0x0608d112  @ pool +0x31c
    .word 0x0608d167  @ pool +0x320
    .word 0x0608d1c8  @ pool +0x324
    .word 0x142352b7  @ pool +0x328
    .word 0x0608d235  @ pool +0x32c
    .word 0x142352b6  @ pool +0x330
    .word 0x0608d2e0  @ pool +0x334
    .word 0x0608d389  @ pool +0x338
    .word 0x0608d3e1  @ pool +0x33c
    .word 0x0608d445  @ pool +0x340
.L8228134_08227df0:
    ldrb.w sl, [r5]
    ldr r7, [pc, #0x110]
    ldrb.w fp, [r5, #1]
    add.w r4, sl, #-1
    sub.w r2, sl, #2
    uxtb r4, r4
    cmp r2, #0x63
    strb r4, [r7]
    bls .L822815c_08227df0
    ldr r1, [pc, #0x100]
    movw.w r2, #0x245
    add.w r0, r1, #0x4f
    bl ext_08267e20
.L822815c_08227df0:
    ldr r3, [pc, #0xf4]
    strb.w fp, [r3]
    ldrb r3, [r7]
    cmp r3, fp
    bhs .L8228176_08227df0
    ldr r1, [pc, #0xec]
    movw.w r2, #0x249
    add.w r0, r1, #0x4f
    bl ext_08267e20
.L8228176_08227df0:
    cmp r6, sl
    blo .L822819c_08227df0
    ldr r1, [pc, #0xe0]
    ldr r0, [pc, #0xe0]
    str.w sl, [sp]
    mov r3, r6
    movs r2, #2
    bl ext_08309260
.L822818a_08227df0:
    add.w r3, sl, #2
    add.w r3, r5, r3, lsl #1
    mov r0, r5
    ldrb r4, [r3, r4]
    bl ext_08309e90
    b .L82280a4_08227df0
.L822819c_08227df0:
    mov r4, r6
    b .L822818a_08227df0
.L82281a0_08227df0:
    mov r4, r5
    b .L82280a4_08227df0
.L82281a4_08227df0:
    mov r3, r2
    ldr r1, [pc, #0xbc]
    ldr r0, [pc, #0xb4]
    movs r2, #1
    bl ext_08309260
.L82281b0_08227df0:
    movs r5, #0
.L82281b2_08227df0:
    mov r0, r5
    add sp, #0x24
    pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
.L82281ba_08227df0:
    bl ext_08309830
    add r2, sp, #0x1c
    mov r1, r0
    mov r7, r0
    mov r0, r5
    bl ext_081e63e0
    ands.w r3, r0, #0xff
    bne .L82281d2_08227df0
    cbnz r7, .L82281e8_08227df0
.L82281d2_08227df0:
    ldr r1, [pc, #0x94]
    ldr r0, [pc, #0x88]
    str r7, [sp]
    movs r2, #2
    bl ext_08309260
    cbz r7, .L8228248_08227df0
    mov r0, r7
    bl ext_08309e90
    b .L82281b0_08227df0
.L82281e8_08227df0:
    ldrb r3, [r7, #1]
    ldrb r2, [r7]
    orr.w r2, r2, r3, lsl #8
    mul.w r3, r4, r2
    movs r1, #0x64
    sdiv.w r3, r3, r1
    uxth r3, r3
    cmp r2, r3
    itt eq
    addeq.w r3, r3, #-1
    uxtheq r3, r3
    cmp.w r8, #1
    bne .L822823c_08227df0
    lsls r2, r3, #1
    adds r2, #2
    adds r1, r7, r2
    ldrb r5, [r7, r2]
    ldrb r1, [r1, #1]
    orr.w r5, r5, r1, lsl #8
    sxth r5, r5
    movs r2, #0x44
.L822821e_08227df0:
    strd.w r2, r5, [sp, #0xc]
    strd.w r4, r3, [sp, #4]
    ldr r1, [pc, #0x44]
    ldr r0, [pc, #0x34]
    str r6, [sp]
    mov r3, sb
    movs r2, #6
    bl ext_08309260
    mov r0, r7
    bl ext_08309e90
    b .L82281b2_08227df0
.L822823c_08227df0:
    add.w r2, r7, r3, lsl #2
    ldr.w r5, [r2, #2]
    movs r2, #0x41
    b .L822821e_08227df0
.L8228248_08227df0:
    mov r5, r7
    b .L82281b2_08227df0
    .word 0x142352b9  @ pool +0x45c
    .word 0x0608d4ba  @ pool +0x460
    .word 0x142352b8  @ pool +0x464
    .word 0x0608d568  @ pool +0x468
    .word 0x0608d614  @ pool +0x46c
    .word 0x08338908  @ pool +0x470
    .word 0x0608d67f  @ pool +0x474
    .word 0x0608d72d  @ pool +0x478
    .word 0x0608d792  @ pool +0x47c
    .size fn_08227df0, .-fn_08227df0
