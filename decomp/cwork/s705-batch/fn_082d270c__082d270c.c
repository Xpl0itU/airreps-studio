/*
 * fn_082d270c — S705 CM4 image, flash 0x082d270c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0xc]
 *   bl ext_08301e48
 *   cmp r0, #0
 *   it lo
 *   movlo r0, #0
 *   pop {r3, pc}
 *   .word 0x04026de8  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301e48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d270c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x04026de8;
    r0 = ext_08301e48(r0, a1, a2, a3);
    if ((uint32_t)r0 < 0) {
        r0 = 0;
    }
    return r0;
}
