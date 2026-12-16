/*
 * fn_081e0f48 — S705 CM4 image, flash 0x081E0F48, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #4]
 *   ldrd.w r0, r1, [r3]
 *   bx lr
 *   .word 0x1420b100  @ pool +0x8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e0f48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x1420b100;
    uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)0x1420b100 + 4);
    (void)r1;
    return r0;
}
