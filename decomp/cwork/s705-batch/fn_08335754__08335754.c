/*
 * fn_08335754 — S705 CM4 image, flash 0x08335754, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r0, .L833575a_08335754
 *   ldr r3, [pc, #8]
 *   ldr r0, [r3]
 *   .L833575a_08335754:
 *   ldr r0, [r0, #0x30]
 *   bx lr
 *   .word 0x1420b498  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08335754(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    (void)a1;
    (void)a2;
    (void)a3;
    if (r0 == 0) {
        uint32_t r3 = 0x1420b498;
        r0 = *(uint32_t *)(uintptr_t)r3;
    }
    r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x30);
    return r0;
}
