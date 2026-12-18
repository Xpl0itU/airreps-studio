/*
 * fn_0821ed80 — S705 CM4 image, flash 0x0821ED80, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #6
 *   mov r1, r5
 *   mov r0, r4
 *   bl ext_08301508
 *   movs r2, #0x10
 *   add.w r1, r5, #8
 *   adds r0, r4, #6
 *   bl ext_08301508
 *   ldrb r3, [r5, #7]
 *   strb r3, [r4, #0x16]
 *   b ext_0821ed4c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821ed4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821ed80(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;

    r2 = 6;
    r1 = r5;
    r0 = r4;
    r0 = ext_08301508(r0, r1, r2, r3);
    r2 = 0x10;
    r1 = r5 + 8;
    r0 = r4 + 6;
    r0 = ext_08301508(r0, r1, r2, r3);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 7);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x16) = (uint8_t)r3;
    return ext_0821ed4c(r0, r1, r2, r3);
}
