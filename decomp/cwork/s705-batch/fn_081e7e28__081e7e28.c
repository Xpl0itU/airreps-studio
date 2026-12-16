/*
 * fn_081e7e28 — S705 CM4 image, flash 0x081e7e28, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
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
 *   bl ext_081e8bec
 *   b ext_081e7df4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e7df4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e8bec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e7e28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t sp14 = 0;
    uint32_t r3 = sp14;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 4);
    r2 = r2 - 0xc;
    r2 = r2 - r7;
    r2 = r2 - r6;
    uint32_t r1 = r4;
    uint32_t r0 = r5;
    (void)ext_081e8bec(r0, r1, r2, r3);
    return ext_081e7df4(r0, r1, r2, r3);
}
