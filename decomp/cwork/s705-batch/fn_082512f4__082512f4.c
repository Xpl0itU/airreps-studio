/*
 * fn_082512f4 — S705 CM4 image, flash 0x082512f4, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 * cmp r1, #0xc
 * bne .L8251300_082512f4
 * cmp r2, #1
 * itt eq
 * ldreq r3, [pc, #4]
 * strbeq r0, [r3]
 * .L8251300_082512f4:
 * bx lr
 * .word 0x1423ab72  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082512f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == 0xc && a2 == 1) {
        uint32_t r3 = 0x1423ab72;
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
    }
    return a0;
}
