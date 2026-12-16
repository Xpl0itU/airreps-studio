/*
 * fn_0828a998 — S705 CM4 image, flash 0x0828a998, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   mov r3, r0
 *   cmp r3, #0x40
 *   mov r0, r1
 *   mov r1, r2
 *   bne .L828a9a6_0828a998
 *   b.w ext_0828a830
 * .L828a9a6_0828a998:
 *   cmp r3, #0x20
 *   bne .L828a9ae_0828a998
 *   b.w ext_0828a88c
 * .L828a9ae_0828a998:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0828a830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828a88c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828a998(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r0 = a1;
    uint32_t r1 = a2;
    if (r3 == 0x40)
        return ext_0828a830(r0, r1, a2, r3);
    if (r3 == 0x20)
        return ext_0828a88c(r0, r1, a2, r3);
    return 0;
}
