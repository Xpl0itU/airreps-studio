/*
 * func_08263b0c — flash 0x08263B0C (app+0xA6B0C) in the S865 CM4 image,
 * 70 bytes of code + 2 bytes pad + 16 bytes literal pool (span 88).
 *
 * Behaviour: the stock Apple-mode gate getter for NVKEY 0xFC04.
 * A RAM cache byte at 0x142082F0 (pool word 0) starts at 0xFF
 * (unread). On the first call the function reads NVKEY 0xFC04 via
 * the NVKEY reader at 0x081E63E0 (destination = the cache byte,
 * length 1 at [sp,#4]) and logs through 0x08309260. In this build
 * every path returns 0 and leaves the cache byte 0 — the cached
 * fast path (cache != 0xFF) also stores 0 and returns 0 — so the
 * gate never passes: its only caller, popup_is_enabled at
 * 0x0825CDB4, bails out immediately. This is the behaviour the
 * ULTRA gate unlock replaces (see src/ultra/865/native/).
 * Registers: in: none used. out: r0 = 0 on every path.
 * Clobbers: r0-r6, lr (callee-saved restored).
 * Naming: descriptive name apple_mode_gate from the upstream ULTRA
 * builder records and docs/ultra-delta-catalogue.md §3.1
 * [confidence: evidence]. This file keeps the pipeline's
 * func_<addr> name; the descriptive name is the alias below.
 *
 * Promotion candidate (Task R): non-leaf with external calls and a
 * literal pool, so it is verified by the VMA-linked byte-compare in
 * decomp/tools/verify_ultra_native.py, not by the batch
 * pipeline's object-only path. This file counts only while that
 * byte-compare passes. See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.func_08263b0c, "ax", %progbits
    .global func_08263b0c
    .type func_08263b0c, %function
    .global apple_mode_gate__08263b0c
func_08263b0c:
apple_mode_gate__08263b0c:
    push {r0, r1, r4, r5, r6, lr}
    ldr r4, [pc, #0x44]         @ r4 = &gate_cache (pool word 0)
    ldrb r3, [r4]
    cmp r3, #0xff
    beq .Lread_key
    movs r3, #0                 @ cached path: cache = 0, return 0
    strb r3, [r4]
.Lreturn_zero:
    movs r0, #0
    add sp, #8
    pop {r4, r5, r6, pc}
.Lread_key:
    movs r6, #1
    add r2, sp, #4              @ length out-slot
    mov r1, r4                  @ read destination = cache byte
    movw r0, #0xfc04            @ NVKEY 0xFC04 (Apple mode)
    str r6, [sp, #4]            @ length = 1
    bl nvkey_read__081e63e0
    mov r5, r0
    cbnz r0, .Lread_failed
    ldrb r3, [r4]
    ldr r1, [pc, #0x20]         @ pool word 1 (log argument)
    ldr r0, [pc, #0x20]         @ pool word 2 (log argument)
    mov r2, r6
    bl log_print__08309260
    strb r5, [r4]               @ cache = reader status (0)
    b .Lreturn_zero
.Lread_failed:
    movs r2, #0
    ldr r1, [pc, #0x18]         @ pool word 3
    ldr r0, [pc, #0x10]         @ pool word 2
    strb r2, [r4]               @ cache = 0
    bl log_print__08309260
    b .Lreturn_zero
    nop
    @ Literal pool (verbatim; word 0 is the cache-byte address,
    @ the rest are log-call arguments outside the app segment)
    .word 0x142082f0
    .word 0x060c02d2
    .word 0x08338c18
    .word 0x060c0307
    .size func_08263b0c, .-func_08263b0c
