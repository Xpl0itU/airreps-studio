/*
 * fn_082855f4 — S705 CM4 image, flash 0x082855F4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb r1, [r6, r4]
 *   b ext_08285570
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08285570(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082855f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r6 = 0;
    *(uint8_t *)((uint8_t *)(uintptr_t)r6 + r4) = (uint8_t)a1;
    return ext_08285570(a0, a1, a2, a3);
}
