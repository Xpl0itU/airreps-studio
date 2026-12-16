/*
 * fn_0833b262 — S705 CM4 image, flash 0x0833b262, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0x20
 *   ldr r3, [r2, #0x20]
 *   ldr r2, [r2, #0x1c]
 *   subs r3, r3, r2
 *   str r3, [r1]
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b262(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x20;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x20);
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x1c);
    r3 = r3 - r2;
    *(uint32_t *)(uintptr_t)a1 = r3;
    r0 = 0;
    return r0;
}
