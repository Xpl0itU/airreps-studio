/*
 * fn_082d013c — S705 CM4 image, flash 0x082d013c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldr r0, [r0]
 *   bl ext_082d00dc
 *   ldr r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_082ccaa8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ccaa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d00dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d013c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    r0 = ext_082d00dc(r0, a1, a2, a3);
    r0 = *(uint32_t *)(uintptr_t)r4;
    return ext_082ccaa8(r0, a1, a2, a3);
}
