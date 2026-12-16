/*
 * fn_08353ffa — S705 CM4 image, flash 0x08353ffa, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   adds r2, r1, r0
 *   movs r3, #0
 * .L8354000_08353ffa:
 *   cmp r1, r2
 *   bne .L835400c_08353ffa
 *   sdiv.w r0, r3, r0
 *   sxtb r0, r0
 *   pop {r4, pc}
 * .L835400c_08353ffa:
 *   ldrsb.w r4, [r1], #1
 *   add r3, r4
 *   b .L8354000_08353ffa
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08353ffa(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t r4 = 0;
    a2 = a1 + a0;
    a3 = 0;
L8354000_08353ffa:
    if (a1 == a2) {
        a0 = (uint32_t)((int32_t)a3 / (int32_t)a0);
        a0 = (uint32_t)(int32_t)(int8_t)a0;
        return a0;
    }
    r4 = *(int8_t *)(uintptr_t)a1;
    a1 = a1 + 1;
    a3 = a3 + (uint32_t)r4;
    goto L8354000_08353ffa;
}
