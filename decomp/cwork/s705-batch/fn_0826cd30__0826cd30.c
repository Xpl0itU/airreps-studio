/*
 * fn_0826cd30 — S705 CM4 image, flash 0x0826cd30, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08271534
 *   cbz r0, .L826cd3a_0826cd30
 *   ldrh r0, [r0, #0x16]
 * .L826cd3a_0826cd30:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08271534(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826cd30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08271534(a0, a1, a2, a3);

    if (r0 != 0)
        r0 = *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x16);
    return r0;
}
