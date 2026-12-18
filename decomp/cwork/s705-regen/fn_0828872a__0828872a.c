/*
 * fn_0828872a — S705 CM4 image, flash 0x0828872A, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r2]
 *   strh r3, [r4, #0x24]
 *   movs r2, #0
 *   ldr r3, [r4, #0x28]
 *   movs r1, #8
 *   b ext_08288720
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08288720(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828872a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r3 = *(uint16_t *)(uintptr_t)a2;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x24) = (uint16_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28);
    return ext_08288720(a0, 8, 0, r3);
}
