/*
 * fn_082b3938 — S705 CM4 image, flash 0x082b3938, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   strb.w r3, [r7, #0xe8]
 *   ldrb r3, [r7, #5]
 *   str r3, [sp]
 *   vmov.w r0, s16
 *   movs r3, #0x21
 *   movs r2, #2
 *   mov r1, r6
 *   bl ext_082cf440
 *   movs r3, #2
 *   strb r3, [r6]
 *   b ext_082b38a0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b38a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf440(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b3938(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6, r7, s16;
    uint32_t r3 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r7 + 0xe8) = (uint8_t)r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r7 + 5);
    uint32_t sp0 = r3;
    uint32_t r0 = s16;
    r3 = 0x21;
    uint32_t r2 = 2;
    uint32_t r1 = r6;
    r0 = ext_082cf440(r0, r1, r2, r3);
    r3 = 2;
    *(uint8_t *)(uintptr_t)r6 = (uint8_t)r3;
    return ext_082b38a0(r0, r1, r2, r3);
}
