/*
 * fn_0828aa38 — S705 CM4 image, flash 0x0828aa38, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #8]
 *   cmp r3, #7
 *   bhi .L828aa48_0828aa38
 *   cmp r3, #0x3f
 *   beq .L828aa48_0828aa38
 *   ldrb r0, [r0, r3]
 *   lsrs r0, r0, #2
 *   bx lr
 * .L828aa48_0828aa38:
 *   movs r0, #0x3f
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828aa38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 8);
    if (r3 > 7)
        return 0x3f;
    if (r3 == 0x3f)
        return 0x3f;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    return r0 >> 2;
}
