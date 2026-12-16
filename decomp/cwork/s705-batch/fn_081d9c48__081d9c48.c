/*
 * fn_081d9c48 — S705 CM4 image, flash 0x081d9c48, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 *   ldr r2, [pc, #8]
 *   mov r1, r3
 *   movs r0, #1
 *   b.w ext_081d9428
 *   .word 0x04258328  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d9428(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d9c48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r3 = 0;
    r2 = 0x04258328;
    r1 = r3;
    r0 = 1;
    return ext_081d9428(r0, r1, r2, r3);
}
