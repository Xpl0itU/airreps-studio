/*
 * fn_0828a9b2 — S705 CM4 image, flash 0x0828a9b2, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #0
 * .L828a9b4_0828a9b2:
 *   adds r3, #1
 *   cmp r3, r1
 *   bhs .L828a9bc_0828a9b2
 *   cbnz r0, .L828a9be_0828a9b2
 * .L828a9bc_0828a9b2:
 *   bx lr
 * .L828a9be_0828a9b2:
 *   ldr r0, [r0]
 *   b .L828a9b4_0828a9b2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828a9b2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3 = 0;
L828a9b4_0828a9b2:
    r3 += 1;
    if (r3 >= r1)
        return r0;
    if (r0 == 0)
        return r0;
    r0 = *(uint32_t *)(uintptr_t)r0;
    goto L828a9b4_0828a9b2;
}
