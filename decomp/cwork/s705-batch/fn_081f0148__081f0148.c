/*
 * fn_081f0148 — S705 CM4 image, flash 0x081F0148, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r3, [r4]
 *   cbz r3, .L81f0160_081f0148
 *   bl ext_081f0132
 *   cbnz r0, .L81f015a_081f0148
 *   ldr r3, [r4]
 *   strb r0, [r3, #3]
 * .L81f015a_081f0148:
 *   ldr r3, [r4]
 *   ldrb r0, [r3, #3]
 * .L81f015e_081f0148:
 *   pop {r4, pc}
 * .L81f0160_081f0148:
 *   movs r0, #0xc
 *   b .L81f015e_081f0148
 *   .word 0x142311d8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0132(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f0148(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142311d8;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    if (r3 == 0) {
        return 0xc;
    }
    uint32_t r0 = ext_081f0132(a0, a1, a2, r3);
    if (r0 == 0) {
        r3 = *(uint32_t *)(uintptr_t)r4;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 3) = (uint8_t)r0;
    }
    r3 = *(uint32_t *)(uintptr_t)r4;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 3);
    return r0;
}
