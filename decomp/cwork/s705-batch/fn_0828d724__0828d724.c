/*
 * fn_0828d724 — S705 CM4 image, flash 0x0828d724, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated for the decomp C-conversion programme from the
 * original disassembly. UNVERIFIED — proof decides; this file converts
 * nothing until the proof ladder records C-byte or C-semantic for it.
 *
 * Original disassembly:
 *   cbnz r1, .L828d72c_0828d724
 *   movs r1, #0x17
 * .L828d728_0828d724:
 *   b.w ext_082766b8
 * .L828d72c_0828d724:
 *   movs r1, #0x1b
 *   b .L828d728_0828d724
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082766b8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828d724(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1;
    if (r1 != 0) {
        goto L828d72c_0828d724;
    }
    r1 = 0x17;
L828d728_0828d724:
    return ext_082766b8(a0, r1, a2, a3);
L828d72c_0828d724:
    r1 = 0x1b;
    goto L828d728_0828d724;
}
