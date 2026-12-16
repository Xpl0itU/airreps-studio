/*
 * fn_08262c64 — S705 CM4 image, flash 0x08262c64, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [pc, #0x14]
 *   .L8262c68_08262c64:
 *   cmp r3, r2
 *   bne .L8262c6e_08262c64
 *   bx lr
 *   .L8262c6e_08262c64:
 *   ldrb.w r1, [r3], #1
 *   strb.w r1, [r0], #1
 *   b .L8262c68_08262c64
 *   .word 0xa20a0720  @ pool +0x14
 *   .word 0xa20a0730  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08262c64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa20a0720;
    uint32_t r2 = 0xa20a0730;
    uint32_t r0 = a0;
    uint32_t r1;

L8262c68_08262c64:
    if (r3 != r2) {
        r1 = *(uint8_t *)(uintptr_t)r3;
        r3 = r3 + 1;
        *(uint8_t *)(uintptr_t)r0 = (uint8_t)r1;
        r0 = r0 + 1;
        goto L8262c68_08262c64;
    }
    return r0;
}
