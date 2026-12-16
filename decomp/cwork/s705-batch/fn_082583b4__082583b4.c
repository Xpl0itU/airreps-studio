/*
 * fn_082583b4 — S705 CM4 image, flash 0x082583b4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082597c8
 *   eor.w r0, r0, #1
 *   uxtb r0, r0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082597c8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082583b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082597c8(a0, a1, a2, a3);
    r0 = r0 ^ 1;
    r0 = r0 & 0xff;
    return r0;
}
