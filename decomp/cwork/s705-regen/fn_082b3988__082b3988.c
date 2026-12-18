/*
 * fn_082b3988 — S705 CM4 image, flash 0x082B3988, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * movs r4, #0
 * str.w r4, [r7, #0x1b8]
 * movs r2, #0x28
 * mov r1, r4
 * add.w r0, r7, #0x140
 * bl ext_08262838
 * b ext_082b389c
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);
extern uint32_t ext_082b389c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082b3988(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r7 = 0;
    *(uint32_t *)((uint8_t *)(uintptr_t)r7 + 0x1b8) = r4;
    uint32_t r2 = 0x28;
    uint32_t r1 = r4;
    uint32_t r0 = r7 + 0x140;
    r0 = ext_08262838(r0, r1, r2, a3);
    return ext_082b389c(r0, r1, r2, a3);
}
