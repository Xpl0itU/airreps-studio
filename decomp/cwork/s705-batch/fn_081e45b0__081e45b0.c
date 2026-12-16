/*
 * fn_081e45b0 — S705 CM4 image, flash 0x081e45b0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   cbnz r0, .L81e45c8_081e45b0
 *   ldr r3, [r1, #8]
 *   cbz r3, .L81e45c8_081e45b0
 *   ldr r0, [pc, #0x10]
 *   bl ext_081e303c
 *   bl ext_081e459c
 *   mov r0, r4
 *   .L81e45c6_081e45b0:
 *   pop {r4, pc}
 *   .L81e45c8_081e45b0:
 *   movs r0, #2
 *   b .L81e45c6_081e45b0
 *   .word 0x0428f270  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e303c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e459c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e45b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    if (a0 != 0)
        goto L81e45c8_081e45b0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    if (r3 == 0)
        goto L81e45c8_081e45b0;
    uint32_t r0 = 0x0428f270;
    r0 = ext_081e303c(r0, a1, a2, r3);
    r0 = ext_081e459c(r0, a1, a2, r3);
    r0 = r4;
L81e45c6_081e45b0:
    return r0;
L81e45c8_081e45b0:
    r0 = 2;
    goto L81e45c6_081e45b0;
}
