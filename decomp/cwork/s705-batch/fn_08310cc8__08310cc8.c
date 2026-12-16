/*
 * fn_08310cc8 — S705 CM4 image, flash 0x08310cc8, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, r5, r6, r7, lr}
 *   ldrh r0, [r7, #0x1e]
 *   pop {r0, r1, r3, r4, r5, r6, r7, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08310cc8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r7 = 0;
    uint32_t r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r7 + 0x1e);
    (void)r0;
    r0 = a0;
    return r0;
}
