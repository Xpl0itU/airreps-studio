/*
 * fn_082e72e0 — S705 CM4 image, flash 0x082e72e0, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r1
 *   str r3, [sp]
 *   mov r1, r2
 *   mov r3, r4
 *   mov.w r2, #0x140
 *   bl ext_082e72a8
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e72a8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e72e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a1;
    uint32_t sp0 = a3;
    (void)sp0;
    uint32_t r1 = a2;
    uint32_t r3 = r4;
    uint32_t r2 = 0x140;
    return ext_082e72a8(a0, r1, r2, r3);
}
