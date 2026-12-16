/*
 * fn_082b9cfe — S705 CM4 image, flash 0x082b9cfe, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #0
 *   movs r3, #2
 *   str r2, [sp]
 *   movs r1, #0xb
 *   mov r0, r5
 *   bl ext_082cf38c
 *   movs r3, #0x12
 *   strb r3, [r5]
 *   movs r4, #3
 *   b ext_082b9a8e
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082b9a8e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf38c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b9cfe(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4;
    uint32_t r5;
    uint32_t sp0;

    r2 = 0;
    r3 = 2;
    sp0 = r2;
    r1 = 0xb;
    r0 = r5;
    r0 = ext_082cf38c(r0, r1, r2, r3);
    r3 = 0x12;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5) = (uint8_t)r3;
    r4 = 3;
    return ext_082b9a8e(r0, r1, r2, r3);
}
