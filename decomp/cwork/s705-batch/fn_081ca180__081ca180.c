/*
 * fn_081ca180 — S705 CM4 image, flash 0x081ca180, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   .L81ca180_081ca180:
 *   cmp r2, r3
 *   ittt lo
 *   ldrlo.w r0, [r1], #4
 *   strlo.w r0, [r2], #4
 *   blo .L81ca180_081ca180
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ca180(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2;
    while (r2 < a3) {
        r0 = *(uint32_t *)(uintptr_t)r1;
        r1 += 4;
        *(uint32_t *)(uintptr_t)r2 = r0;
        r2 += 4;
    }
    return r0;
}
