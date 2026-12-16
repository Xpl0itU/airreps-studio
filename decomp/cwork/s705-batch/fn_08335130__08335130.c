/*
 * fn_08335130 — S705 CM4 image, flash 0x08335130, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   cbz r2, .L833513e_08335130
 *   ldr r1, [r3]
 *   ldr r2, [r1, #0x48]
 *   adds r2, #1
 *   str r2, [r1, #0x48]
 *   .L833513e_08335130:
 *   ldr r0, [r3]
 *   bx lr
 *   .word 0x1420b498  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08335130(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1420b498;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    if (r2 != 0) {
        uint32_t r1 = *(uint32_t *)(uintptr_t)r3;
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0x48);
        r2 = r2 + 1;
        *(uint32_t *)((uint8_t *)(uintptr_t)r1 + 0x48) = r2;
    }
    return *(uint32_t *)(uintptr_t)r3;
}
