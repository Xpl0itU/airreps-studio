/*
 * fn_08283ef6 — S705 CM4 image, flash 0x08283ef6, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbz r0, .L8283f00_08283ef6
 *   movs r3, #0
 *   strh r3, [r0, #0xc]
 *   strh r3, [r0, #0x10]
 *   strb r3, [r0, #0x1c]
 * .L8283f00_08283ef6:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08283ef6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    if (a0 == 0)
        goto L8283f00_08283ef6;
    r3 = 0;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0xc) = (uint16_t)r3;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x10) = (uint16_t)r3;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1c) = (uint8_t)r3;
L8283f00_08283ef6:
    return a0;
}
