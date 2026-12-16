/*
 * fn_0823ec30 — S705 CM4 image, flash 0x0823ec30, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r0, #6
 *   ittte ls
 *   ldrls r3, [pc, #8]
 *   strbls r0, [r3]
 *   movls r0, #0
 *   mvnhi.w r0, #1
 *   bx lr
 *   .word 0x0428fd28  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0823ec30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a0 <= 6u) {
        *(uint8_t *)(uintptr_t)0x0428fd28u = (uint8_t)a0;
        return 0;
    }
    return ~1u;
}
