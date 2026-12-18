/*
 * fn_081fe4f8 — S605 CM4 image, flash 0x081FE4F8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldrb.w r3, [r2, #0x70]
 *   cbz r3, .L81fe504_081fe4f8
 *   ldr r3, [r2, #0x74]
 *   bx r3
 * .L81fe504_081fe4f8:
 *   mov r0, r3
 *   bx lr
 *   .word 0x14232120
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_3f66dcf9(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081fe4f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14232120;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x70);
    if (r3 == 0) {
        return r3;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x74);
    return ext_3f66dcf9(a0, a1, r2, r3);
}
