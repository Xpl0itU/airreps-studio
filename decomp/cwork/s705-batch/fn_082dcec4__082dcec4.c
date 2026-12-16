/*
 * fn_082dcec4 — S705 CM4 image, flash 0x082dcec4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   movw.w r1, #0x15bc
 *   movs r2, #0
 *   str r2, [r3, r1]
 *   add.w r3, r3, #0x15c0
 *   str r2, [r3]
 *   b.w ext_082d1560
 *   .word 0x04026c30  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d1560(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082dcec4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1, r2, r3;

    r3 = 0x04026c30u;
    r1 = 0x15bcu;
    r2 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r1) = r2;
    r3 = r3 + 0x15c0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0) = r2;
    return ext_082d1560(r0, r1, r2, r3);
}
