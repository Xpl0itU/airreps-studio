/*
 * fn_081fc7dc — S705 CM4 image, flash 0x081fc7dc, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r4, r0
 *   mov r0, r1
 *   mov r1, r2
 *   mov r2, r3
 *   cbnz r4, .L81fc7f0_081fc7dc
 *   ldr.w r4, [sp], #4
 *   b.w ext_08264098
 * .L81fc7f0_081fc7dc:
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fc7dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a1;
    uint32_t r1 = a2;
    uint32_t r2 = a3;
    if (a0 == 0) {
        return ext_08264098(r0, r1, r2, a3);
    }
    return r0;
}
