/*
 * fn_0827f1a2 — S705 CM4 image, flash 0x0827f1a2, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0x10
 *   bl ext_0827fa80
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fa80(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827f1a2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0827fa80(a0, a1, 0x10, a3);
    uint32_t c = 0;
    for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
        c++;
    }
    return c >> 5;
}
