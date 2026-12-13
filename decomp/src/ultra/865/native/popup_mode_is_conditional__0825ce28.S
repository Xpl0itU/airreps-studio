/*
 * popup_mode_is_conditional__0825ce28 — flash 0x0825CE28 (app+0x93E28) in the S865 CM4 image,
 * 72 bytes of code (incl. pad) + 16 bytes literal pool (span 88;
 * the census size of 88 covers code and pool together).
 *
 * Behaviour: popup_mode_is_conditional — returns 1 iff the popup
 * mode is 2 (conditional), else 0. Consults the same popup-mode
 * cache byte at 0x14207D1D (pool word 0) as popup_is_enabled
 * (func_0825cdb4). Cache == 0xFF (unread): read NVKEY 0xFB03 via
 * the NVKEY reader at 0x081E63E0, log via 0x08309260, re-test. If
 * the reader reports the key absent, our fallback caches 0 (ON)
 * — the same default popup_is_enabled uses — and returns 0; only
 * the cached default differs from stock (which cached 1/OFF),
 * the return value stays 0 on this call.
 * The cached test is an unsigned trick: (mode - 2) borrow yields
 * exactly mode == 2.
 * Registers: out: r0 = 0/1. Clobbers: r0-r5, lr.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * and docs/ultra-delta-catalogue.md §3.2.
 *
 * NATIVE ULTRA FORM (Task R): this is the function as it exists
 * in our own source system, with the ULTRA behaviour written in
 * (the .Lkey_absent / re-route blocks below); the stock form in
 * src/ is the byte-verified base it derives from, and the patch
 * layer in the verification oracle (decomp/tools/
 * verify_ultra_oracle.py) is the specification. Byte proof:
 * assembling this file at its flash address reproduces the shipped
 * ULTRA image over the whole span — verified by
 * decomp/tools/verify_ultra_native.py. See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.popup_mode_is_conditional__0825ce28, "ax", %progbits
    .global popup_mode_is_conditional__0825ce28
    .type popup_mode_is_conditional__0825ce28, %function
popup_mode_is_conditional__0825ce28:
    push {r0, r1, r2, r4, r5, lr}
    ldr r4, [pc, #0x44]         @ r4 = &popup_mode_cache (pool word 0)
    ldrb r0, [r4]
    cmp r0, #0xff
    beq .Lread_key
.Ltest:
    subs r3, r0, #2
    rsbs r0, r3, #0
    adcs r0, r3                 @ r0 = (mode == 2)
.Lreturn:
    add sp, #0xc
    pop {r4, r5, pc}
.Lread_key:
    movs r5, #1
    add r2, sp, #4
    mov r1, r4
    movw r0, #0xfb03            @ NVKEY 0xFB03 (popup mode)
    str r5, [sp, #4]            @ length = 1
    bl nvkey_read__081e63e0
    cbnz r0, .Lkey_absent
    ldr r0, [pc, #0x24]         @ pool word 1 (log argument)
    ldrb r3, [r4]
    ldr r1, [pc, #0x24]         @ pool word 2 (log argument)
    mov r2, r5
    bl log_print__08309260
    ldrb r0, [r4]
    b .Ltest
.Lkey_absent:                   @ NVKEY 0xFB03 absent: cache the ON default
    ldr r0, [pc, #0x14]         @ pool word 1 (log argument)
    ldr r1, [pc, #0x18]         @ pool word 3 (log argument)
    movs r2, #0
    strb r2, [r4]               @ cache = 0 (ON); this call still returns 0
    bl log_print__08309260
    movs r0, #0
    b .Lreturn
    nop
    @ Literal pool (verbatim; word 0 is the shared cache-byte address)
    .word 0x14207d1d
    .word 0x08339008
    .word 0x060b899d
    .word 0x060b89da
    .size popup_mode_is_conditional__0825ce28, .-popup_mode_is_conditional__0825ce28
