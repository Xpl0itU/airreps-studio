/*
 * fn_081ed0e8 — S705 CM4 image, flash 0x081ed0e8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_083023d8
 *   cmp r0, r4
 *   bls .L81ed0fe_081ed0e8
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08301578
 * .L81ed0fe_081ed0e8:
 *   movs r0, #0
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083023d8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ed0e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_083023d8(a0, a1, a2, a3);
    if (r0 <= r4) {
        return 0;
    }
    return ext_08301578(r4, a1, a2, a3);
}
