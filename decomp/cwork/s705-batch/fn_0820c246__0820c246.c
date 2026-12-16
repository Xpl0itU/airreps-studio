/*
 * fn_0820c246 — S705 CM4 image, flash 0x0820c246, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L820c254_0820c246
 *   0c24a_0820c246:
 *   mov r3, r0
 *   ldr r0, [r0]
 *   cmp r0, #0
 *   bne .L820c24a_0820c246
 *   mov r0, r3
 *   0c254_0820c246:
 *   ldr r3, [r0]
 *   str r3, [r1]
 *   str r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0820c246(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3;
    if (r2 != 1) goto L820c254_0820c246;
L820c24a_0820c246:
    r3 = r0;
    r0 = *(uint32_t *)(uintptr_t)r0;
    if (r0 != 0) goto L820c24a_0820c246;
    r0 = r3;
L820c254_0820c246:
    r3 = *(uint32_t *)(uintptr_t)r0;
    *(uint32_t *)(uintptr_t)r1 = r3;
    *(uint32_t *)(uintptr_t)r0 = r1;
    return r0;
}
