/*
 * fn_0829eff8 — S705 CM4 image, flash 0x0829eff8, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r0
 *   movs r0, #0
 *   bl ext_082bf1c8
 *   ands.w r4, r0, #0xfd
 *   bne .L829f012_0829eff8
 *   mov r0, r5
 *   bl ext_08301ba8
 *   mov r0, r4
 *   .L829f010_0829eff8:
 *   pop {r3, r4, r5, pc}
 *   .L829f012_0829eff8:
 *   movs r0, #1
 *   b .L829f010_0829eff8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082bf1c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0829eff8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a0;
    uint32_t r0 = 0;
    r0 = ext_082bf1c8(r0, a1, a2, a3);
    uint32_t r4 = r0 & 0xfd;
    if (r4 != 0) {
        r0 = 1;
    } else {
        r0 = ext_08301ba8(r5, a1, a2, a3);
        r0 = r4;
    }
    return r0;
}
