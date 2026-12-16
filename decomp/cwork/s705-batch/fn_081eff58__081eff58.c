/*
 * fn_081eff58 — S705 CM4 image, flash 0x081EFF58, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r0, [r4]
 *   cbz r0, .L81eff6c_081eff58
 *   ldrb r0, [r0, #8]
 *   bl ext_081f4d10
 *   ldr r3, [r4]
 *   cbz r0, .L81eff6e_081eff58
 *   ldrb r0, [r3, #8]
 * .L81eff6c_081eff58:
 *   pop {r4, pc}
 * .L81eff6e_081eff58:
 *   strb r0, [r3, #8]
 *   b .L81eff6c_081eff58
 *   .word 0x142311d8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4d10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081eff58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142311d8;
    uint32_t r0 = *(uint32_t *)(uintptr_t)r4;
    if (r0 == 0) {
        return r0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = ext_081f4d10(r0, a1, a2, a3);
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    if (r0 != 0) {
        r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8);
    } else {
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 8) = (uint8_t)r0;
    }
    return r0;
}
