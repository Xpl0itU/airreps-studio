/*
 * fn_0827f1b4 — S705 CM4 image, flash 0x0827f1b4, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   movs r2, #0xc
 *   bl ext_0827fa80
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 *   .word 0x0832504c  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fa80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f1b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0832504cu;
    uint32_t v = ext_0827fa80(a0, r1, 0xc, a3);
    uint32_t c = 0;
    for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
        c++;
    }
    return c >> 5;
}
