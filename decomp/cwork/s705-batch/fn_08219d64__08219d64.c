/*
 * fn_08219d64 — S705 CM4 image, flash 0x08219d64, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r0, [r3, #0xa]
 *   ldrb r3, [r3, #0xb]
 *   cmp r3, r0
 *   beq .L8219d72_08219d64
 *   b.w ext_08219ccc
 * .L8219d72_08219d64:
 *   bx lr
 *   .word 0x14233500  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08219ccc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08219d64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14233500;
    (void)a0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xa);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xb);
    if (r3 == r0) {
        goto L8219d72_08219d64;
    }
    return ext_08219ccc(r0, a1, a2, r3);
L8219d72_08219d64:
    return r0;
}
