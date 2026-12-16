/*
 * fn_08288736 — S705 CM4 image, flash 0x08288736, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movw.w r3, #0xffff
 *   strh r3, [r4, #0x24]
 *   str r0, [sp, #4]
 *   ldr r3, [r4, #0x28]
 *   add r2, sp, #4
 *   movs r1, #9
 *   b ext_08288720
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08288720(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08288736(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    uint32_t slot = a0;

    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x24) = (uint16_t)0xffff;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28);
    uint32_t r2 = (uint32_t)(uintptr_t)&slot;
    return ext_08288720(a0, 9, r2, r3);
}
