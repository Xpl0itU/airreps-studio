/*
 * fn_082a35e4 — S865 CM4 image, flash 0x082a35e4, 22 bytes.
 * Task DM hand candidate from the listing (the Ghidra/AE2
 * candidate hid the r0 behaviour behind a void signature; the
 * listing bumps r0 by 3 at entry and never restores it).
 *
 * Original disassembly:
 *   movs r3, #1
 *   adds r0, #3
 *   cmp r3, #0x29
 *   bne loop
 *   bx lr
 * loop:
 *   ldrsb r2, [r1, r3]
 *   cmp r2, #0x7f
 *   strbne r2, [r0, r3]
 *   adds r3, #1
 *   b cmp
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082a35e4(uint32_t a0, uint32_t a1)
{
    uint32_t out = a0 + 3;
    for (uint32_t i = 1; i != 0x29; i++) {
        int8_t c = *(int8_t *)(uintptr_t)(a1 + i);
        if (c != 0x7f) {
            *(uint8_t *)(uintptr_t)(out + i) = (uint8_t)c;
        }
    }
    return out;
}
