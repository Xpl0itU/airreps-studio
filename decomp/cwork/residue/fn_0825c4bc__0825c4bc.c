/*
 * fn_0825c4bc — S865 CM4 image, flash 0x0825c4bc, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   orrs.w r3, r0, r1
 *   beq .L825c4d0_0825c4bc
 *   cbz r0, .L825c4cc_0825c4bc
 *   clz.w r0, r1
 *   lsrs r0, r0, #5
 *   bx lr
 * .L825c4cc_0825c4bc:
 *   movs r0, #2
 *   bx lr
 * .L825c4d0_0825c4bc:
 *   movs r0, #3
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825c4bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if ((a0 | a1) == 0) {
        goto L825c4d0_0825c4bc;
    }
    if (a0 == 0) {
        goto L825c4cc_0825c4bc;
    }
    r0 = (uint32_t)__builtin_clz(a1);
    r0 = r0 >> 5;
    return r0;
L825c4cc_0825c4bc:
    r0 = 2;
    return r0;
L825c4d0_0825c4bc:
    r0 = 3;
    return r0;
}
