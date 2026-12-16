/*
 * fn_0827736c — S705 CM4 image, flash 0x0827736c, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r1, #2
 *   subs r0, #0x38
 *   bl ext_0827731c
 *   ldr r2, [pc, #0xc]
 *   ldr r3, [pc, #0xc]
 *   cmp r0, r2
 *   ite eq
 *   moveq r0, r3
 *   movne r0, #0
 *   pop {r3, pc}
 *   .word 0x03fffff2  @ pool +0x18
 *   .word 0x03fffff1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827731c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827736c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 0x38;
    r0 = ext_0827731c(r0, 2, a2, a3);
    uint32_t r2 = 0x03fffff2;
    uint32_t r3 = 0x03fffff1;
    if (r0 == r2)
        r0 = r3;
    else
        r0 = 0;
    return r0;
}
