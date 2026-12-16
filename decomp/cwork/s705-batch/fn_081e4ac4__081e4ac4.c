/*
 * fn_081e4ac4 — S705 CM4 image, flash 0x081e4ac4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   uxtb r0, r0
 *   bl ext_081e2b8c
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e4ac4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_081e2b8c(a0 & 0xffu, a1, a2, a3);
    uint32_t r0 = 0;
    if (v == 0) {
        r0 = 32;
    } else {
        while ((v & 0x80000000u) == 0) {
            r0++;
            v <<= 1;
        }
    }
    return r0 >> 5;
}
