/*
 * fn_082cf04e — S605 CM4 image, flash 0x082CF04E, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r4, [r4, #4]
 *   b ext_082cf03a
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf03a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf04e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4;
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    return ext_082cf03a(a0, a1, a2, a3);
}
