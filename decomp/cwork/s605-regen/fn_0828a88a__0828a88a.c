/*
 * fn_0828a88a — S605 CM4 image, flash 0x0828A88A, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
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
 *   b ext_0828a880
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828a880(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828a88a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t r4 = 0;
    r3 = *(uint16_t *)(uintptr_t)r2;
    *(uint16_t *)((uint8_t *)(uintptr_t)r4 + 0x24) = (uint16_t)r3;
    r2 = 0;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x28);
    r1 = 8;
    return ext_0828a880(r0, r1, r2, r3);
}
