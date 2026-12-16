/*
 * fn_0826cc3c — S705 CM4 image, flash 0x0826cc3c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0826c93c
 *   cmp r0, #0
 *   ite ne
 *   movne r0, #0xc
 *   moveq r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0826c93c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826cc3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_0826c93c(a0, a1, a2, a3);

    if (r0 != 0)
        r0 = 0xc;
    else
        r0 = 0;
    return r0;
}
