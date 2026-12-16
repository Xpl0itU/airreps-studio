/*
 * fn_081cfde8 — S705 CM4 image, flash 0x081cfde8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   cbnz r0, .L81cfdf2_081cfde8
 *   ldr r2, [pc, #0xc]
 *   str r2, [r3, #0x10]
 *   bx lr
 *   .L81cfdf2_081cfde8:
 *   ldr r2, [pc, #0xc]
 *   str r2, [r3, #0x40]
 *   bx lr
 *   .word 0xa2090000  @ pool +0x10
 *   .word 0x156789ab  @ pool +0x14
 *   .word 0x456789ab  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cfde8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2090000u;
    uint32_t r2;
    uint32_t r0 = a0;
    if (r0 != 0) {
        goto L81cfdf2_081cfde8;
    }
    r2 = 0x156789abu;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x10) = r2;
    return r0;
L81cfdf2_081cfde8:
    r2 = 0x456789abu;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x40) = r2;
    return r0;
}
