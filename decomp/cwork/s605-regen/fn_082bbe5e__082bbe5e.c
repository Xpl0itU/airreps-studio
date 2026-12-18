/*
 * fn_082bbe5e — S605 CM4 image, flash 0x082BBE5E, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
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
 *   bl ext_082d14ec
 *   movs r3, #0x12
 *   strb r3, [r5]
 *   movs r4, #3
 *   b ext_082bbbee
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bbbee(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d14ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082bbe5e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t stack_slot = 0;
    uintptr_t sp = (uintptr_t)&stack_slot;

    a2 = 0;
    a3 = 2;
    *(uint32_t *)((uint8_t *)sp) = a2;
    a1 = 0xb;
    a0 = r5;
    a0 = ext_082d14ec(a0, a1, a2, a3);
    a3 = 0x12;
    *(uint8_t *)((uint8_t *)(uintptr_t)r5) = (uint8_t)a3;
    r4 = 3;
    return ext_082bbbee(a0, a1, a2, a3);
}
