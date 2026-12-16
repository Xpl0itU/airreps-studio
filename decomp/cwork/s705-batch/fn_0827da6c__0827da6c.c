/*
 * fn_0827da6c — S705 CM4 image, flash 0x0827da6c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr.w r3, [r3, #0x164]
 *   cmp r3, r0
 *   bne .L827da7a_0827da6c
 *   b.w ext_0827d9e4
 * .L827da7a_0827da6c:
 *   bx lr
 *   .word 0x14241034  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827d9e4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827da6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241034;
    r3 = *(uint32_t *)(uintptr_t)(r3 + 0x164);
    if (r3 == a0) {
        return ext_0827d9e4(a0, a1, a2, a3);
    }
    return a0;
}
