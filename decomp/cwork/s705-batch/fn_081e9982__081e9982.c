/*
 * fn_081e9982 — S705 CM4 image, flash 0x081e9982, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r0, #8]
 *   movs r0, #0
 * .L81e9986_081e9982:
 *   cbnz r3, .L81e998a_081e9982
 *   bx lr
 * .L81e998a_081e9982:
 *   ldr r3, [r3, #8]
 *   adds r0, #1
 *   b .L81e9986_081e9982
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e9982(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 8);
    uint32_t r0 = 0;
    while (r3 != 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
        r0 += 1;
    }
    return r0;
}
