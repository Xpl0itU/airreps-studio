/*
 * fn_0824e2e8 — S705 CM4 image, flash 0x0824e2e8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cmp r1, #6
 *   push {r3, lr}
 *   mov r0, r2
 *   bne .L824e2f6_0824e2e8
 *   mov r1, r3
 *   bl ext_0824e258
 * .L824e2f6_0824e2e8:
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0824e258(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824e2e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a1 == 6) {
        (void)ext_0824e258(a2, a3, a2, a3);
    }
    return 0;
}
