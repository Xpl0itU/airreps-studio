/*
 * fn_0823fa48 — S705 CM4 image, flash 0x0823fa48, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   subs r0, #4
 *   uxtb r0, r0
 *   cmp r0, #0xa
 *   itte ls
 *   ldrls r3, [pc, #8]
 *   ldrls.w r0, [r3, r0, lsl #2]
 *   movhi r0, #0
 *   bx lr
 *   .word 0x0830e964  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823fa48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = (uint8_t)(a0 - 4);
    if (r0 <= 0xau) {
        uint32_t r3 = 0x0830e964u;
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + r0 * 4);
        return r0;
    }
    return 0;
}
