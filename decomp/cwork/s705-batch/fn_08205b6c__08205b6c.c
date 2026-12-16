/*
 * fn_08205b6c — S705 CM4 image, flash 0x08205b6c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldrb r2, [r3]
 *   cbnz r2, .L8205b7a_08205b6c
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   b.w ext_08302348
 * .L8205b7a_08205b6c:
 *   movs r0, #1
 *   b.w ext_08204ac4
 *   .word 0x142328a5  @ pool +0x14
 *   .word 0x0606606d  @ pool +0x18
 *   .word 0x08330a14  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08204ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08205b6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142328a5;
    uint8_t r2 = *(uint8_t *)(uintptr_t)r3;
    if (r2 != 0)
        goto L8205b7a_08205b6c;
    return ext_08302348(0x08330a14, 0x0606606d, r2, r3);
L8205b7a_08205b6c:
    return ext_08204ac4(1, a1, r2, r3);
}
