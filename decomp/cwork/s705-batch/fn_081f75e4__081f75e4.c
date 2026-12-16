/*
 * fn_081f75e4 — S705 CM4 image, flash 0x081f75e4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldrb r0, [r4, #2]
 *   bl ext_081f4d10
 *   cbz r0, .L81f75f4_081f75e4
 *   ldrb r0, [r4, #2]
 * .L81f75f2_081f75e4:
 *   pop {r4, pc}
 * .L81f75f4_081f75e4:
 *   strb r0, [r4, #2]
 *   b .L81f75f2_081f75e4
 *   .word 0x142316d0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4d10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f75e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142316d0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    r0 = ext_081f4d10(r0, a1, a2, a3);
    if (r0 == 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint8_t)r0;
        return r0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    return r0;
}
