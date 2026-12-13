/*
 * func_08261ee0 — flash 0x08261EE0 (app+0xA4EE0) in the S605 CM4 image,
 * 72 bytes of code + 16 bytes literal pool (span 88).
 *
 * Behaviour: the stock Apple-mode gate getter for NVKEY 0xFC04.
 * A RAM cache byte at 0x14208080 (pool word 0) starts at 0xFF
 * (unread). On the first call the function reads NVKEY 0xFC04 via
 * the NVKEY reader at 0x081E6418 (destination = the cache byte,
 * length 1 at [sp,#4]) and logs through 0x08305298. Unlike the
 * S865 build of this getter, whose every path returns 0, this one
 * returns the cached value as a boolean (cache != 0) — so on this
 * model the gate does pass when the key says so, and the ULTRA
 * unlock (src/ultra/605/native/) replaces a real check, not a
 * permanently-closed one. If the reader reports the key absent
 * the fallback caches 0 (gate closed) and returns 0. The
 * read-success path rejoins the cached path's boolean conversion.
 * Registers: in: none used. out: r0 = (cached FC04 value != 0).
 * Clobbers: r0-r5, lr (callee-saved restored).
 * Naming: descriptive name apple_mode_gate from the upstream ULTRA
 * builder records and docs/ultra-delta-catalogue.md §12
 * [confidence: evidence]. This file keeps the pipeline's
 * func_<addr> name; the descriptive name is the alias below.
 *
 * Promotion candidate (Task BJ): non-leaf with external calls and
 * a literal pool, so it is verified by the VMA-linked byte-compare
 * in decomp/tools/verify_ultra_native.py, not by the batch
 * pipeline's object-only path. This file counts only while that
 * byte-compare passes. See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.func_08261ee0, "ax", %progbits
    .global func_08261ee0
    .type func_08261ee0, %function
    .global apple_mode_gate__08261ee0
func_08261ee0:
apple_mode_gate__08261ee0:
    push {r0, r1, r2, r4, r5, lr}
    ldr r5, [pc, #0x44]         @ r5 = &gate_cache (pool word 0)
    ldrb r0, [r5]
    cmp r0, #0xff
    beq .Lread_key
.Lcached_test:
    subs r0, #0                 @ return (cache != 0)
    it ne
    movne r0, #1
.Lreturn:
    add sp, #12
    pop {r4, r5, pc}
.Lread_key:
    movs r4, #1
    add r2, sp, #4              @ length out-slot
    mov r1, r5                  @ read destination = cache byte
    movw r0, #0xfc04            @ NVKEY 0xFC04 (Apple mode)
    str r4, [sp, #4]            @ length = 1
    bl nvkey_read__081e6418
    cbnz r0, .Lread_failed
    ldr r0, [pc, #0x24]         @ pool word 1 (log argument)
    ldrb r3, [r5]
    ldr r1, [pc, #0x24]         @ pool word 2 (log argument)
    mov r2, r4
    bl log_print__08305298
    ldrb r0, [r5]
    b .Lcached_test
.Lread_failed:
    movs r4, #0
    ldr r0, [pc, #0x10]         @ pool word 1 (log argument)
    ldr r1, [pc, #0x18]         @ pool word 3 (log argument)
    strb r4, [r5]               @ cache = 0 (gate closed)
    mov r2, r4
    bl log_print__08305298
    mov r0, r4
    b .Lreturn
    @ Literal pool (verbatim; word 0 is the cache-byte address,
    @ the rest are log-call arguments outside the app segment)
    .word 0x14208080
    .word 0x08334b40
    .word 0x060c1660
    .word 0x060c1695
    .size func_08261ee0, .-func_08261ee0
