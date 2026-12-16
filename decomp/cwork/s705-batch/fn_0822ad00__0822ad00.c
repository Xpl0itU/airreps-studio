/*
 * fn_0822ad00 — S705 CM4 image, flash 0x0822ad00, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r0, [pc, #0x10]
 *   ldrb r3, [r3]
 *   cmp r3, #0
 *   it ne
 *   movne r0, #0
 *   bx lr
 *   .word 0x1423569f  @ pool +0x10
 *   .word 0x00017700  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0822ad00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t r3 = *(uint8_t *)(uintptr_t)0x1423569fu;
    uint32_t r0 = 0x00017700u;
    if (r3 != 0)
        r0 = 0;
    return r0;
}
