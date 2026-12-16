/*
 * fn_0827e11c — S705 CM4 image, flash 0x0827e11c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L827e12a_0827e11c
 *   .L827e120_0827e11c:
 *   mov r3, r0
 *   ldr r0, [r0]
 *   cmp r0, #0
 *   bne .L827e120_0827e11c
 *   mov r0, r3
 *   .L827e12a_0827e11c:
 *   ldr r3, [r0]
 *   str r3, [r1]
 *   str r1, [r0]
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0827e11c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3;
    (void)a3;
    if (r2 == 1) {
        do {
            r3 = r0;
            r0 = *(uint32_t *)(uintptr_t)r0;
        } while (r0 != 0);
        r0 = r3;
    }
    r3 = *(uint32_t *)(uintptr_t)r0;
    *(uint32_t *)(uintptr_t)r1 = r3;
    *(uint32_t *)(uintptr_t)r0 = r1;
    return r0;
}
