/*
 * fn_081cc23c — S705 CM4 image, flash 0x081cc23c, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldr r2, [pc, #0x10]
 *   cmp r1, #0
 *   ite ne
 *   movne r1, r3
 *   moveq r1, r2
 *   str r1, [r0, #0x14]
 *   bx lr
 *   .word 0x00010801  @ pool +0x10
 *   .word 0x01000801  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cc23c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2;
    (void)a3;
    uint32_t r3 = 0x00010801u;
    uint32_t r2 = 0x01000801u;
    uint32_t r1;
    if (a1 != 0u) {
        r1 = r3;
    } else {
        r1 = r2;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x14) = r1;
    return a0;
}
