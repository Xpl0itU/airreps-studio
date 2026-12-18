/*
 * fn_082e751e — S705 CM4 image, flash 0x082E751E, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [sp, #4]
 *   ldr r3, [r3]
 *   str.w r3, [r4, #0x7f8]
 *   b ext_082e7474
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082e7474(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e751e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r4 = 0;
    uintptr_t sp = 0;

    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)sp + 4);
    r3 = *(uint32_t *)(uintptr_t)r3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x7f8) = r3;
    return ext_082e7474(a0, a1, a2, r3);
}
