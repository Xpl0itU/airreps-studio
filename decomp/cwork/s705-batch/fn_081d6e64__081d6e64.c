/*
 * fn_081d6e64 — S705 CM4 image, flash 0x081d6e64, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r2, [r3, #0x1a]
 *   ldr r1, [r3, #4]
 *   ldrb.w r3, [r3, #0x24]
 *   ldrb r0, [r1, r2]
 *   cmp r3, #7
 *   beq .L81d6e7a_081d6e64
 *   cmp r0, r3
 *   it lo
 *   movlo r0, r3
 *   .L81d6e7a_081d6e64:
 *   bx lr
 *   .word 0x040243d4  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d6e64(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x040243d4;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1a);
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x24);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r1 + r2);
    if (r3 != 7) {
        if (r0 < r3) {
            r0 = r3;
        }
    }
    return r0;
}
