/*
 * fn_082cf518 — S705 CM4 image, flash 0x082CF518, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1, #4]
 *   .L82cf51a_082cf518:
 *   cmp r1, r3
 *   beq .L82cf52e_082cf518
 *   ldr r2, [r3, #8]
 *   cmp r2, r0
 *   bne .L82cf52a_082cf518
 *   add.w r0, r3, #8
 *   bx lr
 *   .L82cf52a_082cf518:
 *   ldr r3, [r3, #4]
 *   b .L82cf51a_082cf518
 *   .L82cf52e_082cf518:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082cf518(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    while (r3 != a1) {
        uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
        if (r2 == a0) {
            return r3 + 8;
        }
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    }
    return 0;
}
