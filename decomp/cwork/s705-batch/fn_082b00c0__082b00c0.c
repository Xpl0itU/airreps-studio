/*
 * fn_082b00c0 — S705 CM4 image, flash 0x082b00c0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrh r3, [r1]
 *   add r1, r3
 *   movs r2, #5
 *   adds r1, #1
 *   adds r0, #0x56
 *   b.w ext_08301508
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b00c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    uint32_t r1 = a1 + r3;
    uint32_t r2 = 5;
    r1 = r1 + 1;
    uint32_t r0 = a0 + 0x56;
    return ext_08301508(r0, r1, r2, a3);
}
