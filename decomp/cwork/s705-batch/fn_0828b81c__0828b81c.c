/*
 * fn_0828b81c — S705 CM4 image, flash 0x0828b81c, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r2, #3
 *   strb.w r1, [r0, #0x2d]
 *   movs r1, #1
 *   strh r2, [r0, #0x2a]
 *   str r0, [r0, #0x24]
 *   strb.w r1, [r0, #0x29]
 *   movs r2, #0
 *   b.w ext_0828b698
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828b698(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828b81c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    (void)a2;
    r2 = 3;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x2d) = (uint8_t)r1;
    r1 = 1;
    *(uint16_t *)((uint8_t *)(uintptr_t)r0 + 0x2a) = (uint16_t)r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 0x24) = r0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 0x29) = (uint8_t)r1;
    r2 = 0;
    return ext_0828b698(r0, r1, r2, a3);
}
