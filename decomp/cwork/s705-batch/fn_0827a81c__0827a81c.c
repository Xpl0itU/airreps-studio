/*
 * fn_0827a81c — S705 CM4 image, flash 0x0827a81c, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r3, [r0, #0x56]
 *   cmp r3, #1
 *   beq .L827a82e_0827a81c
 *   cmp r3, #2
 *   beq .L827a832_0827a81c
 *   cbnz r3, .L827a836_0827a81c
 *   b.w ext_0827a318
 * .L827a82e_0827a81c:
 *   b.w ext_0827a604
 * .L827a832_0827a81c:
 *   b.w ext_0827a4d8
 * .L827a836_0827a81c:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827a318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a4d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a604(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827a81c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x56);
    if (r3 == 1) {
        return ext_0827a604(a0, a1, a2, a3);
    }
    if (r3 == 2) {
        return ext_0827a4d8(a0, a1, a2, a3);
    }
    if (r3 != 0) {
        return 0;
    }
    return ext_0827a318(a0, a1, a2, a3);
}
