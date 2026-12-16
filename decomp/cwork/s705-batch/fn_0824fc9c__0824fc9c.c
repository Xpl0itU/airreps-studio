/*
 * fn_0824fc9c — S705 CM4 image, flash 0x0824fc9c, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_08221b64
 *   cmp r0, #0x40
 *   bne .L824fcb6_0824fc9c
 *   pop.w {r4, lr}
 *   ldr r2, [pc, #0xc]
 *   movs r3, #8
 *   movs r1, #0x48
 *   movs r0, #1
 *   b.w ext_08252188
 * .L824fcb6_0824fc9c:
 *   pop {r4, pc}
 *   .word 0x1423ab54  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221b64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08252188(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824fc9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08221b64(a0, a1, a2, a3);
    if (r0 == 0x40) {
        return ext_08252188(1, 0x48, 0x1423ab54, 8);
    }
    return r0;
}
