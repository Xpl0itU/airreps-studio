/*
 * fn_0820c266 — S865 CM4 image, flash 0x0820c266, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L820c274_0820c266
 * .L820c26a_0820c266:
 *   mov r3, r0
 *   ldr r0, [r0]
 *   cmp r0, #0
 *   bne .L820c26a_0820c266
 *   mov r0, r3
 * .L820c274_0820c266:
 *   ldr r3, [r0]
 *   str r3, [r1]
 *   str r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0820c266(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;

    if (a2 != 1) {
        goto L820c274_0820c266;
    }

L820c26a_0820c266:
    r3 = r0;
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0);
    if (r0 != 0) {
        goto L820c26a_0820c266;
    }
    r0 = r3;

L820c274_0820c266:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0);
    *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0) = r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0) = a1;
    return r0;
}
