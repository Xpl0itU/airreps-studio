/*
 * func_0825fd84 — flash 0x0825FD84 in the S705 CM4 image,
 * 72 bytes of code + 16 bytes literal pool (span 88). (The decomp
 * ledger/census covers the S865 image; this S705 form is verified
 * by the same VMA-linked byte-compare against the S705 image.)
 *
 * Behaviour: the stock Apple-mode gate getter for NVKEY 0xFC04 —
 * the S705 counterpart of func_08263b0c, and unlike that build this
 * one is a working getter. A RAM cache byte at 0x14208680 (pool
 * word 0) starts at 0xFF (unread). Cached: return (cache != 0).
 * Unread: read NVKEY 0xFC04 via the NVKEY reader at 0x081E63D8
 * into the cache byte, log via 0x08302348, return (cache != 0) —
 * so a bud whose 0xFC04 holds the expected 0x7A passes the gate,
 * and one where the key is absent (reader reports nonzero; the
 * fallback caches 0) or wiped (e.g. by a Mover-2 NVDM rebuild,
 * which omits 0xFC04) is locked out. ULTRA replaces the entry with
 * an unconditional return-1 stub (src/ultra/705/native/);
 * docs/ultra-delta-catalogue.md §3.1.
 * Registers: out: r0 = 0/1. Clobbers: r0-r5, lr.
 * Naming: [confidence: evidence] — upstream ULTRA builder records
 * and the catalogue.
 *
 * Promotion candidate (Task R): verified by the VMA-linked
 * byte-compare in decomp/tools/verify_ultra_native.py.
 * See decomp/STYLE.md.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
    .section .text.func_0825fd84, "ax", %progbits
    .global func_0825fd84
    .type func_0825fd84, %function
    .global apple_mode_gate__0825fd84
func_0825fd84:
apple_mode_gate__0825fd84:
    push {r0, r1, r2, r4, r5, lr}
    ldr r5, [pc, #0x44]         @ r5 = &gate_cache (pool word 0)
.Lcached:
    ldrb r0, [r5]
    cmp r0, #0xff
    beq .Lread_key
.Lto_bool:
    subs r0, r0, #0
    it ne
    movne r0, #1                @ return (cache != 0)
.Lreturn:
    add sp, #0xc
    pop {r4, r5, pc}
.Lread_key:
    movs r4, #1
    add r2, sp, #4
    mov r1, r5                  @ read destination = cache byte
    movw r0, #0xfc04            @ NVKEY 0xFC04 (Apple mode)
    str r4, [sp, #4]            @ length = 1
    bl nvkey_read__081e63d8
    cbnz r0, .Lread_failed
    ldr r0, [pc, #0x24]         @ pool word 1 (log argument)
    ldrb r3, [r5]
    ldr r1, [pc, #0x24]         @ pool word 2 (log argument)
    mov r2, r4
    bl log_print__08302348
    ldrb r0, [r5]
    b .Lto_bool
.Lread_failed:
    movs r4, #0
    ldr r0, [pc, #0x10]         @ pool word 1 (log argument)
    ldr r1, [pc, #0x18]         @ pool word 3 (log argument)
    strb r4, [r5]               @ cache = 0
    mov r2, r4
    bl log_print__08302348
    mov r0, r4
    b .Lreturn
    @ Literal pool (verbatim; word 0 is the cache-byte address,
    @ the rest are log-call arguments outside the app segment)
    .word 0x14208680
    .word 0x083309c0
    .word 0x060bf432
    .word 0x060bf467
    .size func_0825fd84, .-func_0825fd84
