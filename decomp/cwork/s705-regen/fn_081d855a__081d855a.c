/*
 * fn_081d855a — S705 CM4 image, flash 0x081D855A, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb.w r2, [r5, #0x66]
 *   movs r3, #1
 *   lsls r3, r2
 *   str r3, [r1, #0x48]
 *   mov.w r3, #0x1000
 *   b ext_081d8550
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d8550(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d855a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = 0;
    uint8_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x66);
    uint32_t r3 = 1;
    r3 = r3 << r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x48) = r3;
    r3 = 0x1000;
    return ext_081d8550(a0, a1, (uint32_t)r2, r3);
}
