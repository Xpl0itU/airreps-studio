/*
 * fn_0827c834 — S865 CM4 image, flash 0x0827c834, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r0, #6]
 *   add r3, r0
 *   ldrh r0, [r3, #2]
 *   subs r0, #8
 *   cmp r0, #1
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827c834(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 6);
    uint32_t r0;

    r3 = r3 + a0;
    r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 2);
    r0 = r0 - 8;
    if (r0 > 1) {
        r0 = 0;
    } else {
        r0 = 1;
    }
    return r0;
}
