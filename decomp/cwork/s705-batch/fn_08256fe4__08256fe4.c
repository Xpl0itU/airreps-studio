/*
 * fn_08256fe4 — S705 CM4 image, flash 0x08256fe4, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08221b64
 *   cmp r0, #0x40
 *   bne .L8256ffc_08256fe4
 *   pop.w {r3, lr}
 *   ldr r1, [pc, #0xc]
 *   movs r2, #0x36
 *   movs r0, #3
 *   b.w ext_08256e5c
 *   .L8256ffc_08256fe4:
 *   pop {r3, pc}
 *   .word 0x1423ada6  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08221b64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08256e5c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08256fe4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    r0 = ext_08221b64(r0, r1, r2, r3);
    if (r0 != 0x40) {
        return r0;
    }
    r1 = 0x1423ada6;
    r2 = 0x36;
    r0 = 3;
    return ext_08256e5c(r0, r1, r2, r3);
}
