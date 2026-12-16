/*
 * fn_0823641c — S705 CM4 image, flash 0x0823641c, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #3
 *   str.w r3, [r4, #0xc4]
 *   ldrb.w r0, [r4, #0xc4]
 *   bl ext_081d7418
 *   movs r0, #0
 *   b ext_082363d8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d7418(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082363d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0823641c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r3 = 3;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0xc4) = r3;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 0xc4);
    (void)ext_081d7418(r0, a1, a2, r3);
    return ext_082363d8(0, a1, a2, r3);
}
