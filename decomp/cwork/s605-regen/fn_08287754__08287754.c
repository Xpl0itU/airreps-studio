/*
 * fn_08287754 — S605 CM4 image, flash 0x08287754, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   strb r1, [r6, r4]
 *   b ext_082876d0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082876d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08287754(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r6 = 0;

    *(uint8_t *)((uintptr_t)r6 + r4) = (uint8_t)a1;
    return ext_082876d0(a0, a1, a2, a3);
}
