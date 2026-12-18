/*
 * fn_082b51da — S605 CM4 image, flash 0x082B51DA, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r4
 *   bl ext_082d11f0
 *   mov r2, r6
 *   vmov.w r1, s16
 *   bl ext_0829b500
 *   ldr r2, [r6, #0x58]
 *   ldrb r3, [r2]
 *   orr.w r3, r3, #8
 *   strb r3, [r2]
 *   movs r3, #5
 *   b ext_082b4fee
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0829b500(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b4fee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11f0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b51da(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    uint32_t s16 = 0;

    r0 = r4;
    r0 = ext_082d11f0(r0, r1, r2, r3);
    r2 = r6;
    r1 = s16;
    r0 = ext_0829b500(r0, r1, r2, r3);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r6 + 0x58);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2);
    r3 = r3 | 8;
    *(uint8_t *)((uint8_t *)(uintptr_t)r2) = (uint8_t)r3;
    r3 = 5;
    return ext_082b4fee(r0, r1, r2, r3);
}
