/*
 * fn_081f4774 — S705 CM4 image, flash 0x081f4774, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r3, [r3]
 *   cbz r3, .L81f477e_081f4774
 *   ldrh r0, [r3, #6]
 *   bx lr
 *   .L81f477e_081f4774:
 *   movw.w r0, #0xffff
 *   bx lr
 *   .word 0x14231640  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f4774(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14231640;
    if (r3 != 0) {
        return *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 6);
    }
    return 0xffff;
}
