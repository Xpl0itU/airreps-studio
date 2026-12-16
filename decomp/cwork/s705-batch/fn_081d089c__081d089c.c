/*
 * fn_081d089c — S705 CM4 image, flash 0x081d089c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   cbz r1, .L81d08aa_081d089c
 *   movs r2, #3
 *   str r2, [r3, #0x50]
 *   movs r2, #1
 *   strb r2, [r3, #0x16]
 *   bx lr
 * .L81d08aa_081d089c:
 *   str r1, [r3, #0x50]
 *   strb r1, [r3, #0x16]
 *   bx lr
 *   .word 0xa21e0000  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081d089c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa21e0000u;
    if (a1 == 0) {
        *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = a1;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x16) = (uint8_t)a1;
        return a0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = 3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x16) = 1;
    return a0;
}
