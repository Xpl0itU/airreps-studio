/*
 * fn_0826a7c4 — S705 CM4 image, flash 0x0826a7c4, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0826cc14
 *   cbnz r0, .L826a7d2_0826a7c4
 * .L826a7ce_0826a7c4:
 *   movs r0, #0
 * .L826a7d0_0826a7c4:
 *   pop {r4, pc}
 * .L826a7d2_0826a7c4:
 *   mov r0, r4
 *   bl ext_0826cba8
 *   cmp r0, #0
 *   beq .L826a7ce_0826a7c4
 *   adds r0, #0x44
 *   b .L826a7d0_0826a7c4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826cba8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826cc14(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826a7c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_0826cc14(a0, a1, a2, a3);

    if (r0 != 0) {
        r0 = ext_0826cba8(r4, a1, a2, a3);
        if (r0 == 0)
            return 0;
        r0 = r0 + 0x44;
    } else {
        return 0;
    }
    return r0;
}
