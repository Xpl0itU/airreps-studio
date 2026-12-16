/*
 * fn_0835cfc4 — S705 CM4 image, flash 0x0835cfc4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   movs r3, #1
 *   lsl.w r0, r3, r0
 *   ldr r3, [pc, #0x10]
 *   ldr.w r3, [r3, #0x2b8]
 *   tst r0, r3
 *   ite ne
 *   movne r0, #1
 *   moveq r0, #0
 *   bx lr
 *   .word 0x04025b98  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835cfc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 1u << a0;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)0x04025b98 + 0x2b8);
    if ((r0 & r3) != 0) {
        r0 = 1;
    } else {
        r0 = 0;
    }
    return r0;
}
