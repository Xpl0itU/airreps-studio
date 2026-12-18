/*
 * fn_0821f8a0 — S605 CM4 image, flash 0x0821F8A0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #6
 *   mov r1, r5
 *   mov r0, r4
 *   bl ext_08305718
 *   movs r2, #0x10
 *   add.w r1, r5, #8
 *   adds r0, r4, #6
 *   bl ext_08305718
 *   ldrb r3, [r5, #7]
 *   strb r3, [r4, #0x16]
 *   b ext_0821f86c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f86c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821f8a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;

    a2 = 6;
    a1 = r5;
    a0 = r4;
    a0 = ext_08305718(a0, a1, a2, a3);

    a2 = 0x10;
    a1 = r5 + 8;
    a0 = r4 + 6;
    a0 = ext_08305718(a0, a1, a2, a3);

    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 7);
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0x16) = (uint8_t)a3;

    return ext_0821f86c(a0, a1, a2, a3);
}
