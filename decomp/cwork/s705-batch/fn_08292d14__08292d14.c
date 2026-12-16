/*
 * fn_08292d14 — S705 CM4 image, flash 0x08292d14, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   ittte ls
 *   ldrls r3, [pc, #8]
 *   strbls r0, [r3]
 *   movls r0, #0
 *   movhi r0, #1
 *   bx lr
 *   .word 0x14208b3e  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08292d14(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 3) {
        uint32_t r3 = 0x14208b3e;
        *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
        return 0;
    } else {
        return 1;
    }
}
