/*
 * fn_0827ec98 — S705 CM4 image, flash 0x0827ec98, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   ldrb.w r0, [r3, #0x173]
 *   cbnz r0, .L827eca6_0827ec98
 *   b.w ext_0827eb24
 *   .L827eca6_0827ec98:
 *   movs r0, #0
 *   bx lr
 *   .word 0x14241218  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827eb24(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827ec98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241218u;
    uint32_t r0;
    r3 = *(uint32_t *)(uintptr_t)r3;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x173);
    if (r0 != 0) {
        return 0;
    }
    return ext_0827eb24(r0, a1, a2, r3);
}
