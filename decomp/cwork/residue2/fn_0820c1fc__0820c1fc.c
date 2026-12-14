/*
 * fn_0820c1fc — S865 CM4 image, flash 0x0820c1fc, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   mov r3, r0
 *   cbz r0, .L820c20c_0820c1fc
 *   cbz r2, .L820c20c_0820c1fc
 *   ldr.w r4, [sp], #4
 *   b.w ext_082665c0
 * .L820c20c_0820c1fc:
 *   mov r0, r3
 *   ldr.w r4, [sp], #4
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820c1fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;

    if (a0 == 0) {
        goto L820c20c_0820c1fc;
    }
    if (a2 == 0) {
        goto L820c20c_0820c1fc;
    }
    /* ldr.w r4, [sp], #4 restores r4 */
    return ext_082665c0(a0, a1, a2, a3);

L820c20c_0820c1fc:
    /* ldr.w r4, [sp], #4 restores r4 */
    return r3;
}
