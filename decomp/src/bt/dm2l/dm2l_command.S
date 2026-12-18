/*
 * DM2L command layer (src/DM2L/DM2L_Command) — module file (decomp/src/bt/dm2l/dm2l_command.S).
 *
 * Each function keeps its own .text.func_<addr> section;
 * tools/pipeline.py byte-compares every section against
 * the original image. See decomp/MODULES.md, STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16

/*
 * fn_0829c030 — flash 0x0829C030 (app+0xD2030), 824 bytes (code + literal pool; census extent 804 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x081FD370, 0x0829B5B2, 0x082AEB40, 0x082B02F0, 0x082B1394, 0x082B2B10, 0x082B2C50, 0x082B2CC0. No pool strings.
 * Registers: saves {r4, r5, r6, r7, r8, sb, sl, fp, lr}; returns via {r4, r5, r6, r7, r8, sb, sl, fp, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y largest tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.dm2l_cmd_fn_0829c030, "ax", %progbits
    .global fn_0829c030
    .type fn_0829c030, %function
fn_0829c030:
    .global dm2l_cmd_fn_0829c030
    .type dm2l_cmd_fn_0829c030, %function
dm2l_cmd_fn_0829c030:
    push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
    sub sp, #0x1c
    mov r6, r0
    str r0, [sp, #0x10]
    movs r3, #0
.L829c03c_0829c030:
    adds r2, r3, #1
    cbnz r6, .L829c062_0829c030
    uxtb r3, r3
    subs r3, #1
    add.w r3, r3, r3, lsl #2
    lsls r2, r3, #4
    adds r2, #0x54
    uxth r2, r2
    movs r1, #3
    movs r0, #0xff
    bl ext_0829b5b2
    mov sb, r0
    cbnz r0, .L829c06a_0829c030
.L829c05a_0829c030:
    movs r0, #0
.L829c05c_0829c030:
    add sp, #0x1c
    pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
.L829c062_0829c030:
    subs r3, r6, #1
    ands r6, r3
    mov r3, r2
    b .L829c03c_0829c030
.L829c06a_0829c030:
    ldrh r3, [r0]
    ldr r1, [pc, #0x2e4]
    ldr r5, [pc, #0x2e8]
    ldr r7, [pc, #0x2e8]
    adds r3, r0, r3
    mov r2, r3
    str r3, [sp, #0xc]
    adds r4, r3, #4
    ldr r3, [sp, #0x10]
    strb r3, [r2, #1]
    mov r0, r6
    mov r2, r6
    bl ext_081fd370
    mov sl, r5
.L829c088_0829c030:
    cmp r6, #5
    bne .L829c0a4_0829c030
    movs r1, #0
    mov r0, sb
    bl ext_082d11a0
    ldr r3, [pc, #0x2c0]
    movs r1, #3
    ldr.w r0, [r3, #0x7ec]
    bl ext_082b2b10
    movs r0, #1
    b .L829c05c_0829c030
.L829c0a4_0829c030:
    ldr r2, [sp, #0x10]
    movs r3, #1
    lsls r3, r6
    tst r3, r2
    beq.w .L829c322_0829c030
    ldr.w r3, [r5, #0x100]
    str r3, [sp, #4]
    ldr.w r3, [r5, #0x104]
    str r3, [sp, #8]
    ldr r3, [sp, #4]
    cmp r3, #0
    beq .L829c05a_0829c030
    ldr r3, [sp, #8]
    cmp r3, #0
    beq .L829c05a_0829c030
    movs r3, #0x54
    mla.w r3, r3, r6, sl
    add.w fp, r5, #0xd3
    ldrb.w r2, [r3, #0xcc]
    lsls r1, r2, #0x1f
    add.w r8, r3, #0xc8
    bmi .L829c130_0829c030
    ldrh.w r2, [r7, #0x9b]
    str.w r2, [r3, #0xe6]
    ldrh.w r2, [r7, #0x9d]
    str.w r2, [r3, #0xea]
    ldrb.w r0, [r7, #0x9f]
    add.w r1, r5, #0xe4
    bl ext_082aeb40
    ldrb.w r3, [r7, #0xa0]
    strb.w r3, [r5, #0xd1]
    ldr r1, [pc, #0x25c]
    ldrb.w r3, [r7, #0xa1]
    strb.w r3, [r5, #0xd2]
    movs r2, #6
    mov r0, fp
    bl ext_08309de0
    ldrb.w r3, [r7, #0xa8]
    strb.w r3, [r5, #0xd0]
    ldrb.w r3, [r7, #0xa9]
    strb.w r3, [r5, #0xd9]
    ldrb.w r3, [r8, #4]
    orr.w r3, r3, #1
    strb.w r3, [r8, #4]
.L829c130_0829c030:
    ldrb.w r3, [r7, #0x7d]
    ldrb.w r0, [r5, #0xd2]
    cmp r3, #0
    beq.w .L829c328_0829c030
    cmp r0, #1
    bne.w .L829c328_0829c030
    ldrb.w r3, [r5, #0xd8]
    lsrs r3, r3, #6
    cmp r3, #1
    bne.w .L829c328_0829c030
    mov r0, fp
    bl ext_082b2c50
.L829c156_0829c030:
    movs r2, #0x54
    mla.w r2, r2, r6, sl
    mov r3, r0
    ldrb.w r8, [r2, #0xcc]
    ands.w r8, r8, #0x20
    beq.w .L829c330_0829c030
.L829c16a_0829c030:
    ldr r1, [sp, #0xc]
    movs r2, #0
    strb r2, [r1]
    ldr r2, [sp, #4]
    ldr r1, [sp, #4]
    ldr r2, [r2, #8]
    str r2, [r4, #0x40]
    ldr r2, [sp, #8]
    ldr r2, [r2, #8]
    str r2, [r4, #0x44]
    movs r2, #3
    strb r2, [r1]
    ldr r1, [sp, #8]
    strb r2, [r1]
    strb r6, [r4]
    ldrh.w r2, [r5, #0xe4]
    strb r2, [r4, #1]
    movs r2, #0x54
    mla.w r2, r2, r6, sl
    ldrb.w r2, [r2, #0xe4]
    lsls r2, r2, #0x1d
    bpl .L829c1ac_0829c030
    movs r2, #6
    mov r1, fp
    add.w r0, r4, #0x32
    str r3, [sp, #4]
    bl ext_08309de0
    ldr r3, [sp, #4]
.L829c1ac_0829c030:
    ldrb r2, [r4, #1]
    cmp r2, #0x1d
    ittet ne
    movne r2, #0x54
    mlane.w r2, r2, r6, sl
    moveq r2, #6
    ldrne.w r2, [r2, #0xe6]
    it ne
    uxthne r2, r2
    strh r2, [r4, #0x14]
    ldrb.w r2, [r5, #0xd0]
    strb r2, [r4, #2]
    ldrb.w r2, [r5, #0xd9]
    strb r2, [r4, #3]
    ldr.w r2, [r5, #0x108]
    str r2, [r4, #0x4c]
    ldrb.w r2, [r7, #0x7d]
    strb r2, [r4, #4]
    ldrb.w r2, [r5, #0xd1]
    strb r2, [r4, #7]
    ldrb.w r2, [r5, #0xd1]
    cmp r2, #1
    bls.w .L829c348_0829c030
    cmp r3, #7
    bhi.w .L829c34c_0829c030
    movs r2, #0x19
    mla.w r2, r2, r3, sl
    ldrb.w r2, [r2, #0x72a]
    ubfx.w r2, r2, #1, #1
    eor.w r2, r2, #1
    uxtb r2, r2
.L829c206_0829c030:
    strb r2, [r4, #6]
    ldrb.w r2, [r5, #0xd1]
    subs r2, #2
    cmp r2, #1
    bhi.w .L829c350_0829c030
    cmp r3, #0xff
    beq.w .L829c350_0829c030
    movs r2, #0x19
    mla.w r2, r2, r3, sl
    ldrb.w r2, [r2, #0x72a]
    mvns r2, r2
    and.w r2, r2, #1
.L829c22a_0829c030:
    uxtb r2, r2
    cmp r3, #0xff
    strb r2, [r4, #8]
    strb r3, [r4, #5]
    beq .L829c242_0829c030
    cbz r2, .L829c242_0829c030
    add.w r2, r4, #0x38
    movs r1, #1
    mov r0, r3
    bl ext_08309f40
.L829c242_0829c030:
    ldrsh.w r3, [r7, #0x82]
    movs r2, #0xa
    sdiv.w r3, r3, r2
    ldrb.w r2, [r5, #0xda]
    add r3, r2
    strb r3, [r4, #9]
    ldrsb.w r0, [r5, #0xda]
    bl ext_082b98bc
    strb r0, [r4, #0xa]
    ldrsb.w r0, [r5, #0xdb]
    bl ext_082b98bc
    mov.w fp, #0
    strb r0, [r4, #0xb]
    strb.w fp, [r4, #0xc]
    ldrb.w r3, [r5, #0xdd]
    strb r3, [r4, #0xd]
    ldrb.w r3, [r5, #0xde]
    subs r3, #1
    it ne
    movne r3, #1
    strb r3, [r4, #0xe]
    ldrb.w r3, [r5, #0xdf]
    strb r3, [r4, #0xf]
    ldrb.w r3, [r5, #0xe0]
    strb r3, [r4, #0x10]
    ldrb.w r3, [r5, #0xe1]
    strb r3, [r4, #0x11]
    ldrh.w r3, [r5, #0xe2]
    strh r3, [r4, #0x12]
    ldr r3, [pc, #0xbc]
    mov.w r8, #0x54
    mla.w r8, r8, r6, r3
    movs r2, #6
    ldr.w r3, [r8, #0xe6]
    str r3, [r4, #0x18]
    ldr.w r3, [r8, #0xea]
    str r3, [r4, #0x1c]
    ldr.w r1, [r5, #0x11c]
    add.w r0, r4, #0x2c
    bl ext_08309de0
    ldrb.w r3, [r8, #0xcc]
    bfi.w r3, fp, #4, #1
    strb.w r3, [r8, #0xcc]
    ubfx.w r2, r3, #3, #1
    lsls r3, r3, #0x1c
    strb.w r2, [r4, #0x22]
    bpl .L829c320_0829c030
    ldrb.w r3, [r5, #0xcd]
    ldr r0, [pc, #0x7c]
    add.w r2, r0, r3, lsl #4
    movs r1, #3
    ldr.w r2, [r2, #0x27c]
    adds r3, #0x1a
    strb r1, [r2]
    ldrb.w r1, [r5, #0xcd]
    strb.w r1, [r4, #0x21]
    add.w r3, r0, r3, lsl #4
    ldrh.w r1, [r3, #0xd8]
    strb.w r1, [r4, #0x20]
    ldrh.w r1, [r3, #0xd6]
    strh r1, [r4, #0x26]
    ldrh.w r3, [r3, #0xd4]
    strh r3, [r4, #0x24]
    ldr r3, [r2, #8]
    str r3, [r4, #0x48]
    bl ext_082b1394
    ldr r3, [pc, #0x50]
    str r0, [r4, #0x28]
    ldrb r3, [r3, #4]
    ubfx.w r3, r3, #4, #1
    strb.w r3, [r4, #0x23]
.L829c320_0829c030:
    adds r4, #0x50
.L829c322_0829c030:
    adds r6, #1
    adds r5, #0x54
    b .L829c088_0829c030
.L829c328_0829c030:
    mov r1, fp
    bl ext_082b2cc0
    b .L829c156_0829c030
.L829c330_0829c030:
    mov r1, r6
    str r0, [sp, #0x14]
    bl ext_082b02f0
    ldr r3, [sp, #0x14]
    cmp r0, #0
    beq.w .L829c16a_0829c030
    mov r0, sb
    bl ext_08309150
    b .L829c05a_0829c030
.L829c348_0829c030:
    movs r2, #0
    b .L829c206_0829c030
.L829c34c_0829c030:
    movs r2, #1
    b .L829c206_0829c030
.L829c350_0829c030:
    movs r2, #0
    b .L829c22a_0829c030
    .word 0x0605d798  @ pool +0x324
    .word 0x14242404  @ pool +0x328
    .word 0x142422a4  @ pool +0x32c
    .word 0x14242346  @ pool +0x330
    .word 0x142423c4  @ pool +0x334
    .size fn_0829c030, .-fn_0829c030

/*
 * fn_0829c930 — flash 0x0829C930 (app+0xD2930), 676 bytes (code + literal pool; census extent 654 B), non-leaf.
 *
 * Behaviour: Non-leaf function promoted asm-exact; identity not yet established. Calls/branches to 0x081FD344, 0x082665C0, 0x0829B5B2, 0x0829C820, 0x0829C8F0, 0x082D11A0. No pool strings.
 * Registers: saves {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}; returns via {r4, r5, r6, r7, r8, sb, sl, pc}; other clobbers per the body.
 * Naming: identity not yet established (STYLE.md); signature/callees per the body [confidence: unresolved]
 *
 * Task Y largest tranche promotion by the VMA-linked route (tools/tranche_vma.py over tools/gen_asm_vma.py, extent capped at the next known function start);
 * verified byte-identical over the full span by
 * tools/pipeline.py. See decomp/STYLE.md.
 */
    .section .text.func_0829c930, "ax", %progbits
    .global fn_0829c930
    .type fn_0829c930, %function
fn_0829c930:
    .global func_0829c930
    .type func_0829c930, %function
func_0829c930:
    push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}
    mov r8, r0
    mov r6, r1
    movs r2, #0x1a
    movs r1, #2
    movs r0, #0xff
    bl ext_0829b5b2
    mov.w sb, #0
    mov r7, r0
    cmp r0, #0
    beq .L829ca00_0829c930
    ldrh r3, [r0]
    ldr r5, [pc, #0x270]
    mov.w sl, #1
    movs r2, #3
    strb.w sl, [r5, #0x6d8]
    adds r4, r0, r3
    strb r2, [r0, r3]
    cmp.w r8, #0
    beq .L829c96a_0829c930
    cmp.w r8, #0x81
    bne .L829ca1e_0829c930
.L829c96a_0829c930:
    movs r2, #0x10
    movs r1, #0
    adds r0, r4, #2
    bl ext_082665c0
    movs r2, #0
    cmp.w r8, #0x81
    strb r2, [r4, #1]
    bne .L829ca18_0829c930
    ldrb.w r3, [r5, #0x6e8]
    strb r3, [r4, #2]
    ldrb.w r3, [r5, #0x6e1]
    strb r3, [r4, #7]
    ldrb.w r3, [r5, #0x6df]
    strb r3, [r4, #6]
    ldrb.w r3, [r5, #0x6ec]
    strb r3, [r4, #0xa]
    ldrb.w r1, [r5, #0x6ee]
    strb r1, [r4, #0xb]
    ldrb.w r1, [r5, #0x6ec]
    cbz r1, .L829c9a8_0829c930
    movs r1, #4
    strb r1, [r4, #5]
    strb r2, [r4, #8]
.L829c9a8_0829c930:
    ldr.w r2, [r5, #0x6e4]
    str.w r2, [r4, #0xe]
    ldrb.w r2, [r5, #0x6ec]
    subs r2, #2
    cmp r2, #1
    bhi .L829c9da_0829c930
    ldrb.w r1, [r5, #0x6ed]
    strb r1, [r4, #8]
    ldrb.w r2, [r5, #0x6ec]
    cmp r2, #2
    bne .L829c9da_0829c930
    movs r2, #1
    cmp r1, #3
    bhi .L829c9da_0829c930
    tbb.w [pc, r1]
    .byte 0x02, 0x1a, 0x1d, 0x21  @ jump table +0xa2
    strb r2, [r4, #5]
.L829c9d8_0829c930:
    strb r2, [r4, #6]
.L829c9da_0829c930:
    ldrb r2, [r4, #6]
    str r2, [sp, #8]
    ldrb r2, [r4, #5]
    str r2, [sp, #4]
    ldrb r2, [r4, #8]
    str r2, [sp]
    ldr r1, [pc, #0x1dc]
    movs r2, #4
    movs r0, #0
    bl ext_081fd344
.L829c9f0_0829c930:
    movs r3, #0
    strb r3, [r4, #3]
.L829c9f4_0829c930:
    strb r3, [r4, #4]
.L829c9f6_0829c930:
    mov r0, r7
    movs r1, #0
    bl ext_082d11a0
    movs r0, #1
.L829ca00_0829c930:
    add sp, #0x10
    pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
    movs r1, #2
    strb r1, [r4, #5]
    b .L829c9d8_0829c930
    movs r2, #3
.L829ca0e_0829c930:
    strb r2, [r4, #5]
    movs r2, #2
    b .L829c9d8_0829c930
    movs r2, #5
    b .L829ca0e_0829c930
.L829ca18_0829c930:
    ldrb r3, [r6]
    strb r3, [r4, #2]
    b .L829c9f0_0829c930
.L829ca1e_0829c930:
    cmp.w r8, #1
    bne .L829ca44_0829c930
    mov r1, sb
    movs r2, #0x10
    adds r0, r4, #2
    bl ext_082665c0
    strb.w sb, [r4, #1]
    ldrb r3, [r6]
    strb r3, [r4, #2]
    ldrb r3, [r6, #1]
    subs r1, r3, #2
    rsbs r3, r1, #0
    adcs r3, r1
    strb r3, [r4, #3]
    ldrb r3, [r6, #2]
    b .L829c9f4_0829c930
.L829ca44_0829c930:
    cmp.w r8, #2
    beq .L829ca52_0829c930
    cmp.w r8, #0x80
    bne.w .L829cb70_0829c930
.L829ca52_0829c930:
    movs r2, #0x18
    movs r1, #0
    adds r0, r4, #2
    bl ext_082665c0
    movs r3, #1
    cmp.w r8, #0x80
    strb r3, [r4, #1]
    bne .L829cb5a_0829c930
    ldrb.w r3, [r5, #0x6e8]
    strb r3, [r4, #2]
    ldrb.w r3, [r5, #0x6e9]
    strb r3, [r4, #0xc]
    ldrh.w r3, [r5, #0x6dc]
    strh r3, [r4, #4]
    ldrb.w r3, [r5, #0x6de]
    strb r3, [r4, #0x16]
    ldrb.w r3, [r5, #0x6e0]
    strb r3, [r4, #0xa]
    ldrb.w r3, [r5, #0x6df]
    strb r3, [r4, #9]
    ldrh.w r3, [r5, #0x6f0]
    strh r3, [r4, #6]
    ldrh.w r3, [r5, #0x6ea]
    strh r3, [r4, #0x10]
    ldrb.w r3, [r5, #0x6ec]
    strb r3, [r4, #0xd]
    ldrb.w r3, [r5, #0x6ee]
    strb r3, [r4, #0xe]
    ldr.w r3, [r5, #0x6e4]
    str.w r3, [r4, #0x12]
    ldrb.w r3, [r5, #0x6ec]
    cbz r3, .L829cab4_0829c930
    movs r3, #4
    strb r3, [r4, #8]
.L829cab4_0829c930:
    ldrb.w r3, [r5, #0x6ec]
    subs r3, #2
    cmp r3, #1
    bhi .L829cb66_0829c930
    ldrb.w r2, [r5, #0x6ed]
    strb r2, [r4, #0xb]
    ldrb.w r3, [r5, #0x6ec]
    cmp r3, #2
    bne .L829cade_0829c930
    movs r3, #1
    cmp r2, #3
    bhi .L829cade_0829c930
    tbb.w [pc, r2]
    .byte 0x02, 0x39, 0x3c, 0x40  @ jump table +0x1a6
    strb r3, [r4, #8]
.L829cadc_0829c930:
    strb r3, [r4, #9]
.L829cade_0829c930:
    mov r1, r4
    ldr.w ip, [r4, #2]
    ldr.w r0, [r1, #0x12]!
    ldr.w r6, [r4, #6]
    ldr r1, [r1, #4]
    ldr.w r3, [r4, #0xe]
    ldr.w r2, [r4, #0xa]
    mov r5, sp
    stm r5!, {r0, r1}
    mov r0, ip
    mov r1, r6
    bl ext_0829c820
    movs r3, #1
    mov sb, r0
.L829cb06_0829c930:
    movs r2, #0
    strb r2, [r4, #0x17]
    strb r2, [r4, #0x18]
    ldrh r2, [r4, #4]
    cbnz r3, .L829cb6a_0829c930
    lsls r3, r2, #3
    addw.w r3, r3, #0x3b9
    movw.w r1, #0x271
    sdiv.w r3, r3, r1
    strb r3, [r4, #0x19]
.L829cb20_0829c930:
    ldrb r3, [r4, #0x19]
    ldr r1, [pc, #0xa4]
    str r2, [sp]
    movs r0, #0
    movs r2, #2
    bl ext_081fd344
    ldrb r2, [r4, #9]
    ldrb r3, [r4, #0xd]
    str r2, [sp, #8]
    ldrb r2, [r4, #8]
    str r2, [sp, #4]
    ldrb r2, [r4, #0xb]
    ldr r1, [pc, #0x90]
    str r2, [sp]
    movs r0, #0
    movs r2, #4
.L829cb42_0829c930:
    bl ext_081fd344
    b .L829c9f6_0829c930
    movs r2, #2
    strb r2, [r4, #8]
    b .L829cadc_0829c930
    movs r3, #3
.L829cb50_0829c930:
    strb r3, [r4, #8]
    movs r3, #2
    b .L829cadc_0829c930
    movs r3, #5
    b .L829cb50_0829c930
.L829cb5a_0829c930:
    ldrb r3, [r6]
    strb r3, [r4, #2]
    ldrb r3, [r6, #1]
    strh r3, [r4, #4]
    ldrb r3, [r6, #2]
    strb r3, [r4, #0x16]
.L829cb66_0829c930:
    movs r3, #0
    b .L829cb06_0829c930
.L829cb6a_0829c930:
    strb.w sb, [r4, #0x19]
    b .L829cb20_0829c930
.L829cb70_0829c930:
    cmp.w r8, #3
    bne.w .L829c9f6_0829c930
    movs r2, #0x18
    mov r1, sb
    adds r0, r4, #2
    bl ext_082665c0
    strb.w sl, [r4, #1]
    ldrb r3, [r6]
    strb r3, [r4, #2]
    ldrb r0, [r6, #1]
    strh r0, [r4, #4]
    ldrb r3, [r6, #2]
    strb r3, [r4, #0x16]
    ldrb r3, [r6, #3]
    strb.w sb, [r4, #0x18]
    subs r2, r3, #2
    rsbs r3, r2, #0
    adcs r3, r2
    strb r3, [r4, #0x17]
    ldrb r1, [r6, #3]
    bl ext_0829c8f0
    ldrb r2, [r4, #9]
    strb r0, [r4, #0x19]
    ldrb r3, [r4, #0xd]
    str r2, [sp, #8]
    ldrb r2, [r4, #8]
    str r2, [sp, #4]
    ldrb r2, [r4, #0xb]
    str r2, [sp]
    ldr r1, [pc, #0x18]
    movs r2, #4
    mov r0, sb
    b .L829cb42_0829c930
    nop
    .word 0x14242404  @ pool +0x290
    .word 0x060c328e  @ pool +0x294
    .word 0x060c32ec  @ pool +0x298
    .word 0x060c333a  @ pool +0x29c
    .word 0x060c3398  @ pool +0x2a0
    .size fn_0829c930, .-fn_0829c930
