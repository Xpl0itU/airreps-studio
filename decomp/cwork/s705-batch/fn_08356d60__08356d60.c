/*
 * fn_08356d60 — S705 CM4 image, flash 0x08356d60, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb.w r2, [r3, #0x1d4]
 *   lsls r2, r2, #0x1d
 *   ittt ne
 *   ldrbne.w r2, [r3, #0x1d4]
 *   andne.w r2, r2, #7
 *   strbne.w r2, [r3, #0x1d4]
 *   bx lr
 *   .word 0xb0010000  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08356d60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000u;
    uint32_t r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1d4);
    if ((r2 << 0x1d) != 0) {
        r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1d4);
        r2 &= 7;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x1d4) = (uint8_t)r2;
    }
    return a0;
}
