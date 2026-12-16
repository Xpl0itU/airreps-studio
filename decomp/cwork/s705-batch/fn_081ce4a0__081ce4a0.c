/*
 * fn_081ce4a0 — S705 CM4 image, flash 0x081ce4a0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r1, [r3]
 *   cbz r1, .L81ce4b8_081ce4a0
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r3, #0x18]
 *   bfi.w r2, r1, #0x10, #9
 *   str r2, [r3, #0x18]
 *   ldr r2, [r3, #0x18]
 *   orr.w r2, r2, #1
 *   str r2, [r3, #0x18]
 * .L81ce4b8_081ce4a0:
 *   bx lr
 *   .word 0x1420983c  @ pool +0x1c
 *   .word 0xa2060000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ce4a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    uint32_t r3 = 0x1420983cu;
    uint32_t r1 = *(uint32_t *)(uintptr_t)r3;
    if (r1 != 0u) {
        r3 = 0xa2060000u;
        uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
        r2 = (r2 & ~(0x1ffu << 16)) | ((r1 & 0x1ffu) << 16);
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = r2;
        r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
        r2 = r2 | 1u;
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = r2;
    }
    return a0;
}
