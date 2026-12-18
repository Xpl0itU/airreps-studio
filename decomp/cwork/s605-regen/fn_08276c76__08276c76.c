/*
 * fn_08276c76 — S605 CM4 image, flash 0x08276C76, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r1, [sp, #0xc]
 *   movs r2, #6
 *   adds r1, #0x23
 *   mov r0, r4
 *   bl ext_08281b70
 *   movs r3, #0x38
 *   strb r3, [r4, #6]
 *   b ext_08276bba
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_08276bba(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_08281b70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08276c76(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t sp = 0;
    a1 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 0xc);
    a2 = 6;
    a1 = a1 + 0x23;
    a0 = r4;
    a0 = ext_08281b70(a0, a1, a2, a3);
    a3 = 0x38;
    *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 6) = (uint8_t)a3;
    return ext_08276bba(a0, a1, a2, a3);
}
