/*
 * fn_082cf1f8 — S705 CM4 image, flash 0x082CF1F8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1, #4]
 *   cmp r1, r3
 *   beq .L82cf20e_082cf1f8
 *   ldr r2, [r3, #0x1c]
 *   cmp r2, r0
 *   bne .L82cf20a_082cf1f8
 *   add.w r0, r3, #8
 *   bx lr
 *   ldr r3, [r3, #4]
 *   b .L82cf1fa_082cf1f8
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cf1f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2, r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    for (;;) {
        if (a1 == r3) {
            a0 = 0;
            return a0;
        }
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x1c);
        if (r2 != a0) {
            r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
            continue;
        }
        a0 = r3 + 8;
        return a0;
    }
}
