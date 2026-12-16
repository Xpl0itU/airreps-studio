/*
 * fn_082b3ea8 — S705 CM4 image, flash 0x082b3ea8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrd.w r2, r4, [r0, #0x1c]
 *   ldrb r3, [r0, #9]
 *   subs r1, r2, r1
 *   ldrb r2, [r0]
 *   ldr r0, [r0, #0x24]
 *   subs r3, #1
 *   mla.w r3, r4, r3, r1
 *   subs r2, #1
 *   mla.w r0, r0, r2, r3
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b3ea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x1c);
    uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 9);
    uint32_t r1 = r2 - a1;
    r2 = *(uint8_t *)(uintptr_t)a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x24);
    r3 = r3 - 1;
    r3 = r4 * r3 + r1;
    r2 = r2 - 1;
    r0 = r0 * r2 + r3;
    return r0;
}
