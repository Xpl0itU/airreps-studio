/*
 * fn_081fdb6e — S705 CM4 image, flash 0x081fdb6e, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fe0e0
 *   cmp r0, #0
 *   ite eq
 *   moveq r0, #0x40
 *   movne r0, #0x60
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe0e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdb6e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fe0e0(a0, a1, a2, a3);
    if (r0 == 0) {
        r0 = 0x40;
    } else {
        r0 = 0x60;
    }
    return r0;
}
