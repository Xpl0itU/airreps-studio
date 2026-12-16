/*
 * fn_08235d1c — S705 CM4 image, flash 0x08235d1c, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr.w r3, [r0, #0xc4]
 *   cmp r3, #0xc
 *   itte ls
 *   ldrls r2, [pc, #8]
 *   ldrls.w r0, [r2, r3, lsl #2]
 *   movwhi.w r0, #0xbb80
 *   bx lr
 *   .word 0x1420744c  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08235d1c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc4);
    if (r3 <= 0xc) {
        uint32_t r2 = 0x1420744c;
        return *(uint32_t *)((uint8_t *)(uintptr_t)r2 + (r3 << 2));
    } else {
        return 0xbb80;
    }
}
