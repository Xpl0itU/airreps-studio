/*
 * fn_0830dbd0 — S705 CM4 image, flash 0x0830DBD0, 6 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r2, r3, r4, lr}
 *   lsls r6, r6, #0x1a
 *   b ext_0830d522
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830d522(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0830dbd0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r6 = 0;

    r6 = r6 << 0x1a;
    return ext_0830d522(a0, a1, a2, a3);
}
