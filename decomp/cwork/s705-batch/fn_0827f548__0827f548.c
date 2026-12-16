/*
 * fn_0827f548 — S705 CM4 image, flash 0x0827f548, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x14]
 *   ldr r3, [r4]
 *   cbnz r3, .L827f556_0827f548
 *   bl ext_081fc600
 *   str r0, [r4]
 * .L827f556_0827f548:
 *   ldr r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_081fc606
 *   .word 0x142413dc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc600(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc606(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f548(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142413dc;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    if (r3 != 0) {
        goto L827f556_0827f548;
    }
    *(uint32_t *)(uintptr_t)r4 = ext_081fc600(a0, a1, a2, a3);
L827f556_0827f548: ;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r4;
    return ext_081fc606(r0, a1, a2, a3);
}
