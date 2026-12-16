/*
 * fn_082981b6 — S705 CM4 image, flash 0x082981b6, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   ldrh r2, [r0]
 *   adds r4, r0, r2
 *   movs r5, #0x27
 *   strb r5, [r0, r2]
 *   strb r1, [r4, #1]
 *   pop {r4, r5}
 *   movs r1, #0
 *   b.w ext_082cd418
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cd418(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082981b6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint16_t *)(uintptr_t)a0;
    uint32_t r4 = a0 + r2;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r2) = 0x27;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 1) = (uint8_t)a1;
    return ext_082cd418(a0, 0, r2, a3);
}
