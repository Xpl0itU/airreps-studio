/*
 * fn_08330110 — S605 CM4 image, flash 0x08330110, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r3, r4, r5, r6, lr}
 *   ldrh r7, [r4, r7]
 *   strb r5, [r3, #0x1c]
 *   ldrh r5, [r3, #8]
 *   adr r0, #0x2bc
 *   ldm r1!, {r0, r2, r3, r5}
 *   ldrh r5, [r5, #0x34]
 *   lsls r3, r7, #1
 *   b ext_0832fe36
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0832fe36(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08330110(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;

    r7 = *(uint16_t *)((uint8_t *)(uintptr_t)r4 + r7);
    *(uint8_t *)((uint8_t *)(uintptr_t)a3 + 0x1c) = (uint8_t)r5;
    r5 = *(uint16_t *)((uint8_t *)(uintptr_t)a3 + 8);
    a0 = 0x083303d8u;
    a0 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0);
    a2 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    r5 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 12);
    a1 = a1 + 16;
    r5 = *(uint16_t *)((uint8_t *)(uintptr_t)r5 + 0x34);
    a3 = r7 << 1;
    return ext_0832fe36(a0, a1, a2, a3);
}
