/*
 * fn_081fd196 — S705 CM4 image, flash 0x081fd196, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   movs r4, #0
 *   add r1, sp, #4
 *   movs r0, #1
 *   str r4, [sp, #4]
 *   bl ext_08301ad8
 *   cmp r0, r4
 *   ite ge
 *   ldrge r0, [sp, #4]
 *   movlt r0, r4
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301ad8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd196(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot = 0;
    uint32_t r0 = ext_08301ad8(1, (uint32_t)(uintptr_t)&slot, a2, a3);
    if ((int32_t)r0 >= 0) {
        r0 = slot;
    } else {
        r0 = 0;
    }
    return r0;
}
