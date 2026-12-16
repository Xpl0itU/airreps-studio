/*
 * fn_082c82e4 — S705 CM4 image, flash 0x082c82e4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r1]
 *   cbz r3, .L82c82f6_082c82e4
 *   ldr r3, [r3, #4]
 *   subs r0, #7
 *   lsr.w r0, r3, r0
 *   and.w r0, r0, #1
 *   bx lr
 *   .L82c82f6_082c82e4:
 *   mov r0, r3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082c82e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)a1;
    uint32_t r0;
    if (r3 == 0) {
        return r3;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r0 = a0 - 7;
    r0 = (r0 < 32u) ? (r3 >> r0) : 0u;
    r0 = r0 & 1u;
    return r0;
}
