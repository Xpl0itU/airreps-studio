/*
 * fn_082b9d14 — S705 CM4 image, flash 0x082B9D14, 20 bytes.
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
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r8 = 0;
    uint32_t sp_storage[1];
    uintptr_t sp = (uintptr_t)sp_storage;

    a3 = *(uint8_t *)((uint8_t *)(uintptr_t)r6 + 5);
    *(uint32_t *)(uintptr_t)sp = a3;
    a2 = 1;
    a3 = 0x2e;
    a1 = r5;
    a0 = r8;
    a0 = ext_082cf440(a0, a1, a2, a3);
    a3 = 0x13;
    return ext_082b9b86(a0, a1, a2, a3);
}
