/*
 * fn_0835ca28 — S705 CM4 image, flash 0x0835ca28, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movs r2, #1
 *   str.w r2, [r3, #0x244]
 *   .L835ca30_0835ca28:
 *   ldr.w r2, [r3, #0x24c]
 *   lsls r2, r2, #0x1e
 *   bmi .L835ca30_0835ca28
 *   bx lr
 *   .word 0xb0010000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835ca28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint32_t *)((uint8_t *)(uintptr_t)0xb0010000 + 0x244) = 1;
    uint32_t r2;
    do {
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)0xb0010000 + 0x24c);
        r2 <<= 0x1e;
    } while ((int32_t)r2 < 0);
    return a0;
}
