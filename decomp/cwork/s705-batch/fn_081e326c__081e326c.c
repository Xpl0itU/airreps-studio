/*
 * fn_081e326c — S705 CM4 image, flash 0x081e326c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081cbcdc
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #9
 *   moveq r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cbcdc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e326c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081cbcdc(a0, a1, a2, a3);
    if (r0 != 0)
        r0 = 9;
    else
        r0 = 0;
    return r0;
}
