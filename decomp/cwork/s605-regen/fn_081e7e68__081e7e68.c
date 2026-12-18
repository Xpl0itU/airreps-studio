/*
 * fn_081e7e68 — S605 CM4 image, flash 0x081E7E68, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [sp, #0x14]
 *   ldr r2, [r3, #4]
 *   subs r2, #0xc
 *   subs r2, r2, r7
 *   subs r2, r2, r6
 *   mov r1, r4
 *   mov r0, r5
 *   bl ext_081e8c2c
 *   b ext_081e7e34
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_081e7e34(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_081e8c2c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e7e68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uintptr_t sp = 0;
    uint32_t r2;
    uint32_t r3;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0x14);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 -= 0xc;
    r2 -= r7;
    r2 -= r6;
    a1 = r4;
    a0 = r5;
    a0 = ext_081e8c2c(a0, a1, r2, r3);
    return ext_081e7e34(a0, a1, r2, r3);
}
