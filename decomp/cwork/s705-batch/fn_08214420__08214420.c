/*
 * fn_08214420 — S705 CM4 image, flash 0x08214420, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r0
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #8]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .word 0x06077530  @ pool +0xc
 *   .word 0x0833122c  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08214420(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r1 = 0x06077530;
    uint32_t r0 = 0x0833122c;
    (void)a1;
    (void)a2;
    (void)a3;
    return ext_08302348(r0, r1, 1, r3);
}
