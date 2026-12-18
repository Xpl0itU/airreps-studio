/*
 * fn_0830f7b6 — S705 CM4 image, flash 0x0830F7B6, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   adds r5, #0
 *   adds r4, #0x32
 *   subs r1, #0x38
 *   adds r2, #0x31
 *   b ext_0830f7c2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830f7c2(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0830f7b6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    r5 = r5 + 0;
    r4 = r4 + 0x32;
    a1 = a1 - 0x38;
    a2 = a2 + 0x31;
    return ext_0830f7c2(a0, a1, a2, a3);
}
