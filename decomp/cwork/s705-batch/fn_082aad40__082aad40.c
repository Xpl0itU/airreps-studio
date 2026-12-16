/*
 * fn_082aad40 — S705 CM4 image, flash 0x082aad40, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldrsb.w r2, [r0]
 *   ldrsb.w r3, [r1]
 *   cmp r2, r3
 *   bgt .L82aad56_082aad40
 *   ite lt
 *   movlt.w r0, #-1
 *   movge r0, #0
 *   bx lr
 * .L82aad56_082aad40:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082aad40(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r2 = *(int8_t *)(uintptr_t)a0;
    int32_t r3 = *(int8_t *)(uintptr_t)a1;
    if (r2 > r3) {
        return 1;
    }
    if (r2 < r3) {
        return (uint32_t)-1;
    }
    return 0;
}
