/*
 * popup_mode_is_conditional__0825b8d8 — flash 0x0825B8D8
 * (app+0x9B8D8) in the S605 CM4 image, 70 bytes of code + 2 bytes
 * pad + 16 bytes literal pool (span 88).
 *
 * Behaviour: popup_mode_is_conditional — is the popup mode the
 * "conditional" mode (2)? Consults the popup-mode cache byte at
 * 0x14207CA6 (pool word 0; shared with popup_is_enabled at
 * 0x0825B864):
 *   cache == 0xFF (unread): read NVKEY 0xFB03 via the NVKEY reader
 *     at 0x081E6418 into the cache byte, log via 0x08305298, then
 *     re-test. If the reader reports the key absent (nonzero
 *     status), our fallback caches 0 — the stock fallback cached
 *     1, which also poisoned the shared cache for
 *     popup_is_enabled on a bud whose NVDM lacks the key.
 *   otherwise: the cached byte goes through the subs/negs/adcs
 *     equality idiom, which over the mode byte's 0/1/2 domain
 *     returns 1 exactly for mode 2.
 * Registers: out: r0 = 0/1. Clobbers: r0-r5, lr.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * and docs/ultra-delta-catalogue.md §12.
 *
 * NATIVE ULTRA FORM (Task BJ): this is the function as it exists
 * in our own source system, with the ULTRA behaviour written in
 * (the .Lkey_absent block below); the stock form in
 * src/ultra/605/stock/ is the byte-verified base it derives from,
 * and the patch layer in the verification oracle
 * (decomp/tools/oracle_upstream/build_airpods4_605_ultra.py,
 * patch_popup_default_on) is the specification. Byte proof:
 * assembling this file at its flash address reproduces the shipped
 * ULTRA image over the whole span — verified by
 * decomp/tools/verify_ultra_native.py. See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.popup_mode_is_conditional__0825b8d8, "ax", %progbits
    .global popup_mode_is_conditional__0825b8d8
    .type popup_mode_is_conditional__0825b8d8, %function
popup_mode_is_conditional__0825b8d8:
    push {r0, r1, r2, r4, r5, lr}
    ldr r4, [pc, #0x44]         @ r4 = &popup_mode_cache (pool word 0)
    ldrb r0, [r4]
    cmp r0, #0xff
    beq .Lread_key
.Lcached_bool:
    subs r3, r0, #2             @ (mode == 2) over the 0/1/2 domain,
    negs r0, r3                 @ via the subs/negs/adcs idiom
    adcs r0, r3
.Lreturn:
    add sp, #12
    pop {r4, r5, pc}
.Lread_key:
    movs r5, #1
    add r2, sp, #4
    mov r1, r4
    movw r0, #0xfb03            @ NVKEY 0xFB03 (popup mode)
    str r5, [sp, #4]            @ length = 1
    bl nvkey_read__081e6418
    cbnz r0, .Lkey_absent
    ldr r0, [pc, #0x24]         @ pool word 1 (log argument)
    ldrb r3, [r4]
    ldr r1, [pc, #0x24]         @ pool word 2 (log argument)
    mov r2, r5
    bl log_print__08305298
    ldrb r0, [r4]
    b .Lcached_bool
.Lkey_absent:
    ldr r0, [pc, #0x14]         @ pool word 1 (log argument)
    ldr r1, [pc, #0x18]         @ pool word 3 (log argument)
    movs r2, #0
    strb r2, [r4]               @ our fallback: cache 0 (ON)
    bl log_print__08305298
    movs r0, #0
    b .Lreturn
    nop
    @ Literal pool (verbatim; word 0 is the cache-byte address,
    @ the rest are log-call arguments outside the app segment)
    .word 0x14207ca6
    .word 0x08334f30
    .word 0x060ba4d1
    .word 0x060ba50e
    .size popup_mode_is_conditional__0825b8d8, .-popup_mode_is_conditional__0825b8d8
