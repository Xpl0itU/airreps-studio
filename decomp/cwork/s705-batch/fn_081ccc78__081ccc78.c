/*
 * fn_081ccc78 — S705 CM4 image, flash 0x081ccc78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   bhi .L81ccc90_081ccc78
 *   ldr r3, [pc, #0x18]
 *   ldr.w r3, [r3, r0, lsl #2]
 *   movs r0, #0
 *   str r0, [r3, #8]
 *   ldr r2, [r3, #0x28]
 *   ldrb r1, [r3, #5]
 *   lsls r2, r1
 *   str r2, [r3, #0x50]
 *   bx lr
 * .L81ccc90_081ccc78:
 *   mvn.w r0, #1
 *   bx lr
 *   .word 0x083044ec  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccc78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 > 0x15u) {
        return 0xfffffffeu;
    }
    uint32_t r3 = 0x083044ecu;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
    uint32_t r0 = 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = r0;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x28);
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    uint32_t sh = r1 & 0xffu;
    r2 = (sh >= 32u) ? 0u : (r2 << sh);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = r2;
    return r0;
}
