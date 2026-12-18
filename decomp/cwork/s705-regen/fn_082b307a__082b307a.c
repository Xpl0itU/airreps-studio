/*
 * fn_082b307a — S705 CM4 image, flash 0x082B307A, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r0, r4
 *   bl ext_082cf090
 *   mov r2, r6
 *   vmov.w r1, s16
 *   bl ext_082993a0
 *   ldr r2, [r6, #0x58]
 *   ldrb r3, [r2]
 *   orr.w r3, r3, #8
 *   strb r3, [r2]
 *   movs r3, #5
 *   b ext_082b2e8e
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_082993a0(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082b2e8e(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082cf090(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b307a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    uint32_t s16 = 0;

    r0 = r4;
    r0 = ext_082cf090(r0, r1, r2, r3);
    r2 = r6;
    r1 = s16;
    r0 = ext_082993a0(r0, r1, r2, r3);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r6 + 0x58);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2);
    r3 = r3 | 8u;
    *(uint8_t *)((uint8_t *)(uintptr_t)r2) = (uint8_t)r3;
    r3 = 5u;
    return ext_082b2e8e(r0, r1, r2, r3);
}
