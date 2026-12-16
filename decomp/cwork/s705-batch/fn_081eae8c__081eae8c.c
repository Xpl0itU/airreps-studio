/*
 * fn_081eae8c — S705 CM4 image, flash 0x081eae8c, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cbz r2, .L81eae98_081eae8c
 *   ldr r3, [r3, #4]
 *   cbz r3, .L81eae98_081eae8c
 *   bx r3
 * .L81eae98_081eae8c:
 *   bx lr
 *   .word 0x1423115c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081eae8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t *r3 = (uint8_t *)(uintptr_t)0x1423115c;
    uint32_t r2 = *(uint8_t *)r3;
    if (r2 != 0) {
        uint32_t target = *(uint32_t *)(r3 + 4);
        if (target != 0) {
            return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)target)(a0, a1, r2, target);
        }
    }
    return a0;
}
