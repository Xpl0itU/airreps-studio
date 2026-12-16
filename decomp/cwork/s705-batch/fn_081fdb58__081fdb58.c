/*
 * fn_081fdb58 — S705 CM4 image, flash 0x081fdb58, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081fe0e0
 *   cbz r0, .L81fdb6c_081fdb58
 *   cmp r0, #1
 *   beq .L81fdb6c_081fdb58
 *   cmp r0, #2
 *   ite ne
 *   movne r0, #0
 *   moveq r0, #2
 * .L81fdb6c_081fdb58:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fe0e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fdb58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081fe0e0(a0, a1, a2, a3);
    if (r0 != 0 && r0 != 1) {
        if (r0 != 2) {
            r0 = 0;
        } else {
            r0 = 2;
        }
    }
    return r0;
}
