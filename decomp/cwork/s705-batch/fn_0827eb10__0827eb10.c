/*
 * fn_0827eb10 — S705 CM4 image, flash 0x0827eb10, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   orrs r3, r0
 *   ldr r0, [r1, #4]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0xffeedd00  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827eb10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xffeedd00u;
    uint32_t r0;
    r3 = r3 | a0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    r3 = r0 - r3;
    r0 = (uint32_t)(0u - r3);
    r0 = r0 + r3 + (r3 == 0 ? 1u : 0u);
    (void)a2;
    (void)a3;
    return r0;
}
