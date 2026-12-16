/*
 * fn_082b9d14 — S705 CM4 image, flash 0x082b9d14, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r3, [r6, #5]
 *   str r3, [sp]
 *   movs r2, #1
 *   movs r3, #0x2e
 *   mov r1, r5
 *   mov r0, r8
 *   bl ext_082cf440
 *   movs r3, #0x13
 *   b ext_082b9b86
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b9b86(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf440(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9d14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r5;
    uint32_t r6;
    uint32_t r8;
    uint32_t sp0;

    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 5);
    sp0 = r3;
    r2 = 1;
    r3 = 0x2e;
    r1 = r5;
    r0 = r8;
    r0 = ext_082cf440(r0, r1, r2, r3);
    r3 = 0x13;
    return ext_082b9b86(r0, r1, r2, r3);
}
