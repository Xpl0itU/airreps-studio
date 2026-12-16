/*
 * fn_082b9b72 — S705 CM4 image, flash 0x082b9b72, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [r7]
 *   ldrb r3, [r3, #5]
 *   str r3, [sp]
 *   movs r2, #0
 *   movs r3, #1
 *   mov r1, r5
 *   mov r0, r8
 *   bl ext_082cf440
 *   movs r3, #4
 *   strb r3, [r5]
 *   movs r4, #1
 *   b ext_082b9a8e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b9a8e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf440(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9b72(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5, r7, r8;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r7;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    uint32_t sp0 = r3;
    uint32_t r2 = 0;
    r3 = 1;
    uint32_t r1 = r5;
    uint32_t r0 = r8;
    r0 = ext_082cf440(r0, r1, r2, r3);
    r3 = 4;
    *(uint8_t *)(uintptr_t)r5 = (uint8_t)r3;
    uint32_t r4 = 1;
    return ext_082b9a8e(r0, r1, r2, r3);
}
