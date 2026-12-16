/*
 * fn_082b21ac — S705 CM4 image, flash 0x082b21ac, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldrb.w r4, [sp, #8]
 *   muls r2, r4, r2
 *   movw.w r4, #0x4e2
 *   muls r2, r4, r2
 *   cbnz r3, .L82b21c2_082b21ac
 *   subs r0, r1, r0
 * .L82b21be_082b21ac:
 *   add r0, r2
 *   pop {r4, pc}
 * .L82b21c2_082b21ac:
 *   add r0, r1
 *   b .L82b21be_082b21ac
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082b21ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp_8 = 0;
    uint32_t r4 = (uint8_t)sp_8;
    a2 = r4 * a2;
    r4 = 0x4e2;
    a2 = r4 * a2;
    if (a3 == 0) {
        a0 = a1 - a0;
    } else {
        a0 = a0 + a1;
    }
    a0 = a0 + a2;
    return a0;
}
