/*
 * fn_0825985c — S605 CM4 image, flash 0x0825985C, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r1, [r5, #7]
 *   mov r0, r4
 *   bl ext_08258f68
 *   b ext_08259434
 */
#include <stdint.h>
#include <stddef.h>
uint32_t ext_08258f68(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0825985c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    a0 = r4;
    a1 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 0x7);
    a0 = ext_08258f68(a0, a1, a2, a3);
    return ext_08259434(a0, a1, a2, a3);
}
