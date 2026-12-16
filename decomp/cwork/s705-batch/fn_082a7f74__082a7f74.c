/*
 * fn_082a7f74 — S705 CM4 image, flash 0x082a7f74, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #1
 *   movw.w r0, #0xc03
 *   bl ext_082a802a
 *   cbz r0, .L82a7f8a_082a7f74
 *   pop.w {r3, lr}
 *   b.w ext_082a7ea4
 *   .L82a7f8a_082a7f74:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082a7ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082a802a(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082a7f74(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 1;
    uint32_t r0 = 0xc03;
    r0 = ext_082a802a(r0, r1, a2, a3);
    if (r0 != 0) {
        return ext_082a7ea4(r0, r1, a2, a3);
    }
    return r0;
}
