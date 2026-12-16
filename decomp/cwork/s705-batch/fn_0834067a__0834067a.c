/*
 * fn_0834067a — S705 CM4 image, flash 0x0834067a, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08340194
 *   cbz r0, .L834068a_0834067a
 *   pop.w {r3, lr}
 *   b.w ext_083404fc
 * .L834068a_0834067a:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08340194(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083404fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834067a(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08340194(a0, a1, a2, a3);
    if (r0 != 0) {
        return ext_083404fc(r0, a1, a2, a3);
    }
    return r0;
}
