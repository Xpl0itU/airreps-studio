/*
 * fn_08336954 — S705 CM4 image, flash 0x08336954, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r2
 *   mov r2, r1
 *   mov r1, r0
 *   ldr r0, [pc, #4]
 *   b.w ext_0833676c
 *   .word 0x142056c9  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833676c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08336954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    return ext_0833676c(0x142056c9, a0, a1, a2);
}
