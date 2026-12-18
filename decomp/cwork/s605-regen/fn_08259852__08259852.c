/*
 * fn_08259852 — S605 CM4 image, flash 0x08259852, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrb r1, [r5, #7]
 *   mov r0, r4
 *   bl ext_08258f28
 *   b ext_08259434
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_08258f28(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_08259434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t r1 = 0;
uint32_t r2 = 0;
uint32_t r3 = 0;
uint32_t r4 = 0;
uint32_t r5 = 0;
uint32_t fn_08259852(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r5 + 7);
    a0 = r4;
    a0 = ext_08258f28(a0, r1, r2, r3);
    return ext_08259434(a0, r1, r2, r3);
}
