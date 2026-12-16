/*
 * fn_081dbae0 — S705 CM4 image, flash 0x081dbae0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   ldr r3, [r2, #4]
 *   bic.w r3, r3, #0x3000000
 *   orr.w r0, r3, r0, lsl #24
 *   str r0, [r2, #4]
 *   bx lr
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dbae0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14206d88;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4);
    r3 = r3 & ~0x3000000u;
    uint32_t r0 = r3 | (a0 << 24);
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 4) = r0;
    return r0;
}
