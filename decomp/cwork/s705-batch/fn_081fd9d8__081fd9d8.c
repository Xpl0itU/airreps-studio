/*
 * fn_081fd9d8 — S705 CM4 image, flash 0x081fd9d8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0xc]
 *   ldrb.w r3, [r2, #0x70]
 *   cbz r3, .L81fd9e4_081fd9d8
 *   ldr r3, [r2, #0x74]
 *   bx r3
 * .L81fd9e4_081fd9d8:
 *   mov r0, r3
 *   bx lr
 *   .word 0x1423219c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081fd9d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1423219cu;
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 0x70);
    if (r3 == 0) {
        return 0;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x74);
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(a0, a1, r2, r3);
}
