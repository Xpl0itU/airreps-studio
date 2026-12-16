/*
 * fn_0823bcb0 — S705 CM4 image, flash 0x0823bcb0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4}
 *   cbz r0, .L823bcc4_0823bcb0
 *   ldr r4, [r0]
 *   cbz r4, .L823bcc4_0823bcb0
 *   ldr r3, [r0, #8]
 *   cbz r3, .L823bcc4_0823bcb0
 *   ldr.w r4, [sp], #4
 *   b.w ext_0823bba0
 * .L823bcc4_0823bcb0:
 *   ldr r0, [pc, #4]
 *   ldr.w r4, [sp], #4
 *   bx lr
 *   .word 0xffffaf00  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0823bba0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823bcb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = 0;
    uint32_t r4 = 0;
    if (r0 == 0) {
        goto L823bcc4_0823bcb0;
    }
    r4 = *(uint32_t *)(uintptr_t)r0;
    if (r4 == 0) {
        goto L823bcc4_0823bcb0;
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    if (r3 == 0) {
        goto L823bcc4_0823bcb0;
    }
    return ext_0823bba0(r0, a1, a2, r3);
L823bcc4_0823bcb0:
    r0 = 0xffffaf00;
    return r0;
}
