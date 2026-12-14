/*
 * fn_08364cc4 — S865 CM4 image, flash 0x08364cc4, 8 bytes.
 * Module: bt/lc [bt/lc]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb r1, [r0, #6]
 *   subs r1, #1
 *   strb r1, [r0, #5]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08364cc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;

    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 6) = (uint8_t)r1;
    r1 = r1 - 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 5) = (uint8_t)r1;
    return a0;
}
