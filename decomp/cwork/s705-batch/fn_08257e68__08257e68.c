/*
 * fn_08257e68 — S705 CM4 image, flash 0x08257e68, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08258e94
 *   subs r3, r0, #2
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08258e94(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08257e68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3, carry;
    r0 = ext_08258e94(r0, r1, r2, r3);
    r3 = r0 - 2;
    carry = (r3 == 0) ? 1u : 0u;
    r0 = (0u - r3) + r3 + carry;
    return r0;
}
