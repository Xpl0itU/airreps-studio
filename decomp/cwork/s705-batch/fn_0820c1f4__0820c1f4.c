/*
 * fn_0820c1f4 — S705 CM4 image, flash 0x0820c1f4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   cbz r0, .L820c204_0820c1f4
 *   cbz r1, .L820c204_0820c1f4
 *   cbz r2, .L820c204_0820c1f4
 *   ldr.w r4, [sp], #4
 *   b.w ext_082fda30
 * .L820c204_0820c1f4:
 *   mov.w r0, #-1
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082fda30(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c1f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 != 0 && a1 != 0 && a2 != 0)
        return ext_082fda30(a0, a1, a2, a3);
    return 0xffffffff;
}
