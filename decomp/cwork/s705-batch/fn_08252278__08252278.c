/*
 * fn_08252278 — S705 CM4 image, flash 0x08252278, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * ldrb r3, [r0]
 * cmp r3, #0x53
 * bne .L825228a_08252278
 * ldr r3, [r0, #0x10]
 * ldr r3, [r3]
 * str r3, [r1]
 * ldr r3, [r0, #0x10]
 * ldr r3, [r3, #4]
 * str r3, [r2]
 * .L825228a_08252278:
 * bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08252278(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)a0;
    if (r3 == 0x53) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
        r3 = *(uint32_t *)(uintptr_t)r3;
        *(uint32_t *)(uintptr_t)a1 = r3;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x10);
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
        *(uint32_t *)(uintptr_t)a2 = r3;
    }
    return a0;
}
