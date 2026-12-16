/*
 * fn_0833daec — S705 CM4 image, flash 0x0833daec, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_0833d4f8
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0833d4f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0833daec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_0833d4f8(a0, a1, a2, a3);
    uint32_t n = 0;
    if (v == 0) {
        n = 32;
    } else {
        while ((v & 0x80000000u) == 0) {
            v <<= 1;
            n++;
        }
    }
    return n >> 5;
}
