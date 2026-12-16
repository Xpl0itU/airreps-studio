/*
 * fn_0822b704 — S705 CM4 image, flash 0x0822b704, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb.w r0, [r3, #0x28]
 *   subs r0, #0
 *   it ne
 *   movne r0, #1
 *   bx lr
 *   .word 0x14235744  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0822b704(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint32_t *)(uintptr_t)0x14235744;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x28);
    r0 = r0 - 0;
    if (r0 != 0)
        r0 = 1;
    return r0;
}
