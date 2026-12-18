/*
 * fn_0824a02a — S605 CM4 image, flash 0x0824A02A, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r0, #0
 *   strd.w r0, r0, [sp, #8]
 *   strd.w r0, r0, [sp]
 *   movs r3, #8
 *   movs r2, #1
 *   movs r1, #4
 *   bl ext_08242048
 *   b ext_08249e5a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242048(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08249e5a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824a02a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp[4];

    a0 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 8) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 12) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0) = a0;
    *(uint32_t *)((uint8_t *)(uintptr_t)sp + 4) = a0;
    a3 = 8;
    a2 = 1;
    a1 = 4;
    a0 = ext_08242048(a0, a1, a2, a3);
    return ext_08249e5a(a0, a1, a2, a3);
}
