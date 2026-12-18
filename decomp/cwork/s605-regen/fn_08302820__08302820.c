/*
 * fn_08302820 — S605 CM4 image, flash 0x08302820, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r2
 *   mov r2, r1
 *   mov r1, r0
 *   ldr r0, [pc, #8]
 *   ldr r0, [r0]
 *   b.w ext_08302728
 *   .word 0x14208bcc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302728(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08302820(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r0;
    r3 = a2;
    r2 = a1;
    r1 = a0;
    r0 = *(uint32_t *)(uintptr_t)0x08302830;
    r0 = *(uint32_t *)(uintptr_t)0x14208bcc;
    return ext_08302728(r0, r1, r2, r3);
}
