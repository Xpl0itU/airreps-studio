/*
 * fn_08281a84 — S705 CM4 image, flash 0x08281a84, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08281a80
 *   ldr r3, [pc, #8]
 *   cmp r0, #0
 *   it eq
 *   moveq r0, r3
 *   pop {r3, pc}
 *   .word 0x08325148  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281a80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08281a84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08281a80(a0, a1, a2, a3);
    uint32_t r3 = 0x08325148;
    if (r0 == 0)
        r0 = r3;
    return r0;
}
