/*
 * fn_0825ee0c — S705 CM4 image, flash 0x0825ee0c, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrh r0, [r3]
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   bx lr
 *   .word 0x1423ffde  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0825ee0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ffdeu;
    uint32_t v = (uint32_t)*(uint16_t *)(uintptr_t)r3;
    uint32_t c = 0;
    for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
        c++;
    }
    return c >> 5;
}
