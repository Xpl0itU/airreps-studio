/*
 * fn_08289ad8 — S705 CM4 image, flash 0x08289ad8, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0828a5dc
 *   cbnz r0, .L8289aee_08289ad8
 *   bl ext_0828a618
 *   cmp r0, #0
 *   ite eq
 *   moveq r0, #0xff
 *   movne r0, #0
 * .L8289aec_08289ad8:
 *   pop {r3, pc}
 * .L8289aee_08289ad8:
 *   movs r0, #1
 *   b .L8289aec_08289ad8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828a5dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828a618(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289ad8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0828a5dc(a0, a1, a2, a3);
    if (r0 != 0)
        return 1;
    r0 = ext_0828a618(r0, a1, a2, a3);
    if (r0 == 0)
        r0 = 0xff;
    else
        r0 = 0;
    return r0;
}
