/*
 * fn_08244428 — S865 CM4 image, flash 0x08244428, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb r3, [r1]
 *   ldrb r4, [r0, r3]
 *   add r0, r3
 *   adds r3, #2
 *   ldrb r0, [r0, #1]
 *   strb r3, [r1]
 *   add.w r0, r0, r4, lsl #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08244428(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0);
    uint32_t r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    uint32_t r0 = a0 + r3;

    r3 = r3 + 2;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 0) = (uint8_t)r3;
    return r0 + (r4 << 8);
}
