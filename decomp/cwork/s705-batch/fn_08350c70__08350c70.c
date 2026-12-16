/*
 * fn_08350c70 — S705 CM4 image, flash 0x08350c70, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x18]
 *   ldr r3, [r2]
 *   and.w r0, r0, #0x7f
 *   bic.w r3, r3, #0x7f
 *   orrs r3, r0
 *   str r3, [r2]
 *   ldr r3, [r2, #0x38]
 *   bic.w r3, r3, #0x7f
 *   orrs r0, r3
 *   str r0, [r2, #0x38]
 *   bx lr
 *   .word 0xb100020c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08350c70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    a2 = 0xb100020c;
    a3 = *(uint32_t *)(uintptr_t)a2;
    a0 = a0 & 0x7f;
    a3 = a3 & ~(uint32_t)0x7f;
    a3 = a3 | a0;
    *(uint32_t *)(uintptr_t)a2 = a3;
    a3 = *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x38);
    a3 = a3 & ~(uint32_t)0x7f;
    a0 = a0 | a3;
    *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 0x38) = a0;
    return a0;
}
