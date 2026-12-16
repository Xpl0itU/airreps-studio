/*
 * fn_081fb0ac — S705 CM4 image, flash 0x081fb0ac, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r1, #4]
 *   cmp r3, #0x40
 *   beq .L81fb0ba_081fb0ac
 *   ldr r3, [r1, #0xc]
 *   cbz r3, .L81fb0be_081fb0ac
 *   ldrb r3, [r1, #0x10]
 *   cbz r3, .L81fb0be_081fb0ac
 * .L81fb0ba_081fb0ac:
 *   b.w ext_081fa8b8
 * .L81fb0be_081fb0ac:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa8b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fb0ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 4);
    if (r3 == 0x40) {
        return ext_081fa8b8(a0, a1, a2, r3);
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0xc);
    if (r3 == 0) {
        return a0;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0x10);
    if (r3 == 0) {
        return a0;
    }
    return ext_081fa8b8(a0, a1, a2, r3);
}
