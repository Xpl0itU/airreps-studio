/*
 * fn_08258fa4 — S705 CM4 image, flash 0x08258fa4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldr r3, [r3]
 *   ldr r3, [r3, #0x18]
 *   cbz r3, .L8258fae_08258fa4
 *   bx r3
 *   .L8258fae_08258fa4:
 *   bx lr
 *   .word 0x1423ae24  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08258fa4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    r3 = *(uint32_t *)(uintptr_t)0x1423ae24;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    if (r3 == 0) return a0;
    return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(a0, a1, a2, a3);
}
