/*
 * fn_0825eb9c — S705 CM4 image, flash 0x0825EB9C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r3, [r3]
 *   cmp r3, #0
 *   ite ne
 *   movne r0, #3
 *   moveq r0, #0
 *   bx lr
 *   .word 0x1423ffcc  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825eb9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)(uintptr_t)0x1423ffcc;
    if (r3 != 0) {
        return 3;
    }
    return 0;
}
