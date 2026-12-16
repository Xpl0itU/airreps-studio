/*
 * fn_0820c1dc — S705 CM4 image, flash 0x0820c1dc, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r3, r0
 *   cbz r0, .L820c1ec_0820c1dc
 *   cbz r2, .L820c1ec_0820c1dc
 *   ldr.w r4, [sp], #4
 *   b.w ext_08262838
 * .L820c1ec_0820c1dc:
 *   mov r0, r3
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08262838(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c1dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    if (a0 != 0 && a2 != 0)
        return ext_08262838(a0, a1, a2, r3);
    return r3;
}
