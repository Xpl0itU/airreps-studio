/*
 * popup_is_enabled__0825b864 — flash 0x0825B864 (app+0x9B864) in the
 * S605 CM4 image, 98 bytes of code + 2 bytes pad + 16 bytes literal
 * pool (span 116).
 *
 * Behaviour: popup_is_enabled — should the connection popup be
 * shown? First asks apple_mode_gate (0x08261EE0); a 0 from the
 * gate returns 0 at once. Otherwise consults the popup-mode cache
 * byte at 0x14207CA6 (pool word 0; shared with
 * popup_mode_is_conditional at 0x0825B8D8):
 *   cache == 0xFF (unread): read NVKEY 0xFB03 via the NVKEY reader
 *     at 0x081E6418 into the cache byte, log via 0x08305298, then
 *     re-test the cached mode. If the reader reports the key absent
 *     (nonzero status), our fallback caches 0 (ON) and returns 1 —
 *     the stock fallback cached 1 and returned 0, so a bud whose
 *     NVDM lacks the key (fresh, reset, or rebuilt) never showed
 *     the popup at all.
 *   cache == 0: return 1 (ON). cache == 2 (conditional): return the
 *     boolean from popup_conditional_query (0x082588D4).
 *   anything else: return 0.
 * Registers: out: r0 = 0/1. Clobbers: r0-r6, lr.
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
    .section .text.popup_is_enabled__0825b864, "ax", %progbits
    .global popup_is_enabled__0825b864
    .type popup_is_enabled__0825b864, %function
popup_is_enabled__0825b864:
    push {r0, r1, r4, r5, r6, lr}
    bl apple_mode_gate__08261ee0
    cbz r0, .Lreturn
    ldr r5, [pc, #0x58]         @ r5 = &popup_mode_cache (pool word 0)
    ldrb r3, [r5]
    cmp r3, #0xff
    beq .Lread_key
    cbz r3, .Lreturn_one
    movs r0, #0
.Lmode_test:
    cmp r3, #2
    bne .Lreturn
    bl popup_conditional_query__082588d4
    subs r0, #0
    it ne
    movne r0, #1
.Lreturn:
    add sp, #8
    pop {r4, r5, r6, pc}
.Lread_key:
    movs r6, #1
    add r2, sp, #4
    mov r1, r5
    movw r0, #0xfb03            @ NVKEY 0xFB03 (popup mode)
    str r6, [sp, #4]            @ length = 1
    bl nvkey_read__081e6418
    mov r4, r0
    cbnz r0, .Lkey_absent
    ldrb r3, [r5]
    ldr r1, [pc, #0x28]         @ pool word 1 (log argument)
    ldr r0, [pc, #0x2c]         @ pool word 2 (log argument)
    mov r2, r6
    bl log_print__08305298
    ldrb r3, [r5]
    cbz r3, .Lreturn_one
    mov r0, r4
    b .Lmode_test
.Lkey_absent:
    ldr r0, [pc, #0x1c]         @ pool word 2 (log argument)
    ldr r1, [pc, #0x1c]         @ pool word 3 (log argument)
    movs r2, #0
    strb r2, [r5]               @ our fallback: cache 0 (ON)
    bl log_print__08305298
    movs r0, #1                 @ our fallback: popup enabled
    b .Lreturn
.Lreturn_one:
    movs r0, #1
    b .Lreturn
    nop
    @ Literal pool (verbatim; word 0 is the cache-byte address,
    @ the rest are log-call arguments outside the app segment)
    .word 0x14207ca6
    .word 0x060ba440
    .word 0x08334f30
    .word 0x060ba47d
    .size popup_is_enabled__0825b864, .-popup_is_enabled__0825b864
